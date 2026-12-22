"""Renames routines, globals, record types and fields of a version everywhere at once (symbols.json,
matches.json, every source file and ASSEMBLY.md), and writes the result only when the renamed
version still verifies (match_dos.py verify, every executable).

    rename_dos.py OLD NEW [OLD NEW ...]        a routine, a global or a record type (struct tag)
    rename_dos.py TYPE.FIELD NEW [...]         a field of record type TYPE
    rename_dos.py --from FILE                  the pairs in FILE, one `OLD NEW` per line
                                               (a `#` starts a comment)

A field's name is not unique (every record has an f_02), so a field is renamed in its struct in
the types header and then at each use the compiler finds wrong: Borland C++ 3.1 compiled with -j0
reports every use of a member its struct lacks. Where one line uses the name for several records,
the smallest set of its uses whose renaming compiles is taken; every larger one that compiles
contains it.

Options: --version DIR (default: project.json's), --link (also relink every executable), --check
(verify the renamed version and write nothing).
"""
import argparse
import itertools
import os
import re
import shutil
import subprocess
import sys
import tempfile

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from match_dos import compile_candidate, toolchain  # noqa: E402
from version_dos import TYPES, VERSION, Manifest, source_files, version_path  # noqa: E402

TEXT = ('.C', '.H', '.ASM', '.INC', '.MD')        # the version's files a name is renamed in
KEYWORDS = set('''auto break case char const continue default do double else enum extern float for
goto if int long register return short signed sizeof static struct switch typedef union unsigned
void volatile while asm cdecl far huge interrupt near pascal _cs _ds _es _ss _export _loadds
_saveregs _seg'''.split())
IDENT = re.compile(r'[A-Za-z_][A-Za-z0-9_]{0,31}')     # BCC keeps 32 characters of a name
ERROR = re.compile(r'^Error (\S+) (\d+): (.*)$', re.M)


def word(name, asm=False):
    """A regex for name as a whole identifier; in assembly also with C's leading underscore."""
    return re.compile(r'(?<![\w$@?])' + ('(_?)' if asm else '()') + re.escape(name) + r'(?![\w$@?])')


def files(version):
    """The version's files a name is renamed in, by name (version_path gives their paths)."""
    return sorted(set(source_files(version)) |
                  {f for f in os.listdir(version) if f.upper().endswith(TEXT) and
                   os.path.isfile(os.path.join(version, f))})


def read(path):
    return open(path, encoding='latin1', newline='').read()


def struct_block(text, tag):
    """(start, end) of struct tag's definition { ... } in text, else None."""
    m = re.search(r'\bstruct\s+' + re.escape(tag) + r'\s*\{', text)
    if not m:
        return None
    depth, i = 0, m.end() - 1
    for i in range(m.end() - 1, len(text)):
        depth += text[i] == '{'
        depth -= text[i] == '}'
        if not depth:
            return m.start(), i + 1
    return None


def check_new(texts, new, symbols_text, field_of=None):
    """Why new cannot be a name, else None. A field's name need only be new in its own struct."""
    if not IDENT.fullmatch(new) or new in KEYWORDS:
        return f'{new}: not a C name BCC keeps whole (32 characters at most) or a keyword'
    if field_of is not None:
        return f'{new}: already a field of that struct' if word(new).search(field_of) else None
    if f'"{new}"' in symbols_text:
        return f'{new}: symbols.json already has it'
    used = [f for f, t in texts.items() if word(new, f.upper().endswith(('.ASM', '.INC'))).search(t)]
    return f'{new}: already in {", ".join(used)}' if used else None


def rename_name(texts, old, new):
    """texts with the identifier old renamed new, and the number of uses renamed."""
    n = 0
    for f, t in texts.items():
        pat = word(old, f.upper().endswith(('.ASM', '.INC')))
        t, k = pat.subn(lambda m: m.group(1) + new, t)
        texts[f], n = t, n + k
    return n


def compile_errors(texts, units, cfg):
    """{(file, line): [messages]} of compiling units (.C files) with the version's headers."""
    with tempfile.TemporaryDirectory() as tmp:
        src = os.path.join(tmp, 'src')
        os.makedirs(src)
        for f, t in texts.items():
            if f in units or f.upper().endswith(('.H', '.INC')):
                open(os.path.join(src, f), 'w', encoding='latin1', newline='').write(t)
        _built, err = compile_candidate(cfg, tmp)
    out = {}
    for m in ERROR.finditer(err or ''):
        out.setdefault((m.group(1).upper(), int(m.group(2))), []).append(m.group(3))
    if err and not out:
        raise SystemExit('the compiler failed without an error line:\n' + err)
    return out


def rename_field(texts, tag, old, new, cfg):
    """texts with tag's field old renamed new in its struct and at each of its uses."""
    block = struct_block(texts[TYPES], tag)
    if not block:
        raise SystemExit(f'{tag}: no such struct in {TYPES}')
    a, b = block
    body, k = word(old).subn(new, texts[TYPES][a:b])
    if k != 1:
        raise SystemExit(f'{tag}.{old}: {k} declarations of it in the struct, not one')
    why = check_new(texts, new, '', texts[TYPES][a:b])
    if why:
        raise SystemExit(why)
    texts[TYPES] = texts[TYPES][:a] + body + texts[TYPES][b:]
    use = re.compile(r'(?:\.|->)\s*(' + re.escape(old) + r')(?!\w)')
    units = [f for f, t in texts.items() if f.upper().endswith('.C') and use.search(t)]
    lines = {f: texts[f].split('\n') for f in units}
    sites = {}                                 # (file, line number): [column of each use]
    for f in units:
        for i, ln in enumerate(lines[f], 1):
            cols = [m.start(1) for m in use.finditer(ln)]
            if cols:
                sites[(f.upper(), i)] = cols
    tries = {}                                 # (file, line): the subsets of its uses left to try
    chosen = {}                                # (file, line): the uses renamed there
    def apply():
        for f in units:
            out = list(lines[f])
            for (g, i), cols in chosen.items():
                if g == f.upper():
                    ln = out[i - 1]
                    for c in sorted(cols, reverse=True):
                        ln = ln[:c] + new + ln[c + len(old):]
                    out[i - 1] = ln
            texts[f] = '\n'.join(out)
    for _round in range(64):
        apply()
        errors = compile_errors(texts, units, cfg)
        if not errors:
            return sum(len(c) for c in chosen.values())
        for at, msgs in errors.items():
            if at not in sites:
                raise SystemExit(f'{at[0]} {at[1]}: ' + '; '.join(msgs))
            if at not in tries:
                cols = sites[at]
                tries[at] = [list(s) for r in range(1, len(cols) + 1)
                             for s in itertools.combinations(cols, r)]
            if not tries[at]:
                raise SystemExit(f'{at[0]} {at[1]}: no renaming of its uses of {old} compiles: '
                                 + '; '.join(msgs))
            chosen[at] = tries[at].pop(0)
    raise SystemExit(f'{tag}.{old}: unresolved after 64 rounds')


def verify(texts, version, link):
    """Write texts into a copy of the version and check it: (ok, report)."""
    with tempfile.TemporaryDirectory() as tmp:
        copy = os.path.join(tmp, os.path.basename(version))
        shutil.copytree(version, copy)
        for f, t in texts.items():
            open(version_path(copy, f), 'w', encoding='latin1', newline='').write(t)
        runs = [[sys.executable, os.path.join(_here, 'match_dos.py'), 'verify', copy]]
        if link:
            runs += [[sys.executable, os.path.join(_here, 'link_dos.py'), copy, '--exe', e]
                     for e in Manifest(version).exes()]
        report, ok = [], True
        for cmd in runs:
            r = subprocess.run(cmd, capture_output=True, text=True, encoding='latin1')
            lines = [ln for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]
            summary = [ln for ln in lines if re.search(r' of \d+ match$|identical to', ln)]
            ok &= r.returncode == 0
            report += summary if r.returncode == 0 else [
                ln for ln in lines if not re.match(r'==|(?:DATA )?MATCH\b|\s', ln)][-40:]
        return ok, '\n'.join(report)


def pairs(args):
    if args.source:
        words = ' '.join(ln.split('#')[0] for ln in open(args.source, encoding='utf-8')).split()
    else:
        words = args.names
    if len(words) % 2:
        raise SystemExit('names come in pairs: OLD NEW')
    found = list(zip(words[::2], words[1::2]))      # fields first: they name a record by its old tag
    return [p for p in found if '.' in p[0]] + [p for p in found if '.' not in p[0]]


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('names', nargs='*')
    ap.add_argument('--from', dest='source')
    ap.add_argument('--version', default=VERSION)
    ap.add_argument('--link', action='store_true')
    ap.add_argument('--check', action='store_true')
    args = ap.parse_args()
    version = args.version
    texts = {f: read(version_path(version, f)) for f in files(version)}
    meta = {f: read(version_path(version, f)) for f in ('symbols.json', 'matches.json')}
    cfg = {'bcc': Manifest(version).bcc + ' -j0', **toolchain()}
    for old, new in pairs(args):
        if '.' in old:
            tag, field = old.split('.', 1)
            n = rename_field(texts, tag, field, new, cfg)
            print(f'{old} -> {tag}.{new}: {n} uses')
            continue
        why = check_new(texts, new, meta['symbols.json'])
        if why:
            raise SystemExit(why)
        n = rename_name(texts, old, new)
        for f in meta:
            meta[f] = meta[f].replace(f'"{old}"', f'"{new}"')
        if not n and f'"{new}"' not in meta['symbols.json']:
            raise SystemExit(f'{old}: no such name')
        print(f'{old} -> {new}: {n} uses')
    before = {f: read(version_path(version, f)) for f in texts}
    changed = {f: t for f, t in {**texts, **meta}.items()
               if t != (before.get(f) if f in before else read(version_path(version, f)))}
    ok, report = verify(changed, version, args.link)
    print(report)
    if not ok:
        raise SystemExit('the renamed version does not verify: nothing written')
    if args.check:
        print('verifies: nothing written (--check)')
        return
    for f, t in changed.items():
        open(version_path(version, f), 'w', encoding='latin1', newline='').write(t)
    print(f'written: {", ".join(sorted(changed))}')


if __name__ == '__main__':
    main()
