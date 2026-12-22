"""Writes a version's routine overview (project.json's `overview`, in the version's directory):
every routine of every source file, in the files' order, with its declaration, what it does (the
first sentence of the comment just above its definition, or after its prototype line in an
assembly file), its address in each executable, the routines it calls and those that call it,
and each file's opening comment. Beside it, the bug list (project.json's `bugs`): every comment
in the source that begins `BUG:` or `LATENT BUG:`, with its routine. Both are made from the source
alone; nothing in them is written by hand.

    overview_dos.py [--version DIR] [--check]

--check writes nothing and exits 1 when either file on disk is not the one the source gives.
"""
import argparse
import os
import re
import sys

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from version_dos import EXES, PREFIX, PROJECT, VERSION, Manifest, Symbols, version_path  # noqa: E402

NAME = PROJECT.get('overview', 'ROUTINES.md')
BUGS = PROJECT.get('bugs', 'BUGS.md')
MARK = re.compile(r'\b(LATENT )?BUG:\s*')
MAX_LINKS = 12                  # callers or callees listed before "and N more"


def read(path):
    return open(path, encoding='latin1').read().replace('\r\n', '\n')


def first_sentence(text, name):
    """The first sentence of a comment's text, without a leading `NAME:` and the one- to
    three-word category the matching phase's comments put after it (`FUN_0F19E: palette.`)."""
    text = re.sub(r'\s+', ' ', text).strip()
    m = re.match(r'(?:_?' + re.escape(name) + r'|FUN_\w+):\s*', text)
    if m:
        text = text[m.end():]
        c = re.match(r'([^.]{1,40})\.\s+', text)
        if c and len(c.group(1).split()) <= 3:
            text = text[c.end():]
    m = re.match(r'(.+?[.!?])(?=\s+[A-Z(`"]|\s*$)', text)
    return (m.group(1) if m else text)[:400]


def c_comment_above(lines, i):
    """The text of the C comment ending just above line i (#pragma lines between skipped)."""
    j = i - 1
    while j >= 0 and lines[j].startswith('#pragma'):
        j -= 1
    if j < 0 or not lines[j].rstrip().endswith('*/'):
        return ''
    k = j
    while k >= 0 and '/*' not in lines[k]:
        k -= 1
    if k < 0:
        return ''
    body = '\n'.join(lines[k:j + 1])
    body = re.sub(r'/\*|\*/', '', body)
    return '\n'.join(re.sub(r'^\s*\*?', '', ln) for ln in body.split('\n'))


def asm_comment_above(lines, i, name):
    """The prototype and the description of the assembly routine name defined at line i: from the
    `;` comment holding its prototype (`... name(...)`, perhaps over several lines), searched for
    upward as far as the routine before; the description is the comment's first paragraph without
    the prototype. A routine with no such comment (a LABEL) takes its line's own comment."""
    j = i - 1
    while j >= 0 and not re.search(r'\b' + re.escape(name) + r'\s*\(', lines[j]) \
            and not re.search(r'\bENDP\b', lines[j], re.I):
        j -= 1
    if j < 0 or not lines[j].lstrip().startswith(';') or re.search(r'\bENDP\b', lines[j], re.I):
        own = lines[i].split(';', 1)
        return '', own[1].strip() if len(own) > 1 else ''
    k = j
    while k > 0 and lines[k - 1].lstrip().startswith(';'):
        k -= 1
    e = j
    while e + 1 < len(lines) and lines[e + 1].lstrip().startswith(';'):
        e += 1
    block = [ln.lstrip()[1:].strip() for ln in lines[k:e + 1]]
    p0 = j - k
    p1 = p0
    while p1 < len(block) - 1 and ')' not in block[p1]:
        p1 += 1
    proto = ' '.join(block[p0:p1 + 1])
    rest = block[:p0] + block[p1 + 1:]
    paras, cur = [], []
    for ln in rest + ['']:
        if ln:
            cur.append(ln)
        elif cur:
            paras.append(' '.join(cur))
            cur = []
    return proto, (paras[0] if paras else '')


def opening_comment(text, asm, routines):
    """A file's opening comment, without the paragraphs that list its routines."""
    lines = text.split('\n')
    if asm:
        block = []
        for ln in lines:
            if not ln.startswith(';'):
                break
            block.append(ln[1:].strip())
    else:
        if not text.startswith('/*'):
            return ''
        end = next((k for k, ln in enumerate(lines) if '*/' in ln), 0)
        block = [re.sub(r'^\s*\*?\s?', '', ln) for ln in
                 re.sub(r'/\*|\*/', '', '\n'.join(lines[:end + 1])).split('\n')]
    paras, cur = [], []
    for ln in block + ['']:
        if ln.strip():
            cur.append(ln.strip())
        elif cur:
            paras.append(cur)
            cur = []
    entry = re.compile(r'(\w+):')
    keep = [p for p in paras if not any((m := entry.match(ln)) and (m.group(1) in routines
                                         or m.group(1).startswith('FUN_')) for ln in p)]
    return '\n\n'.join(' '.join(p) for p in keep)


def scan(path, names):
    """{routine: (declaration, description, body)} for the routines of names that the file at path
    defines, and the file's opening comment."""
    text = read(path)
    lines = text.split('\n')
    asm = path.upper().endswith('.ASM')
    starts = []
    for i, ln in enumerate(lines):
        if asm:
            m = re.match(r'_?(\w+)\s+(?:PROC|LABEL)\b', ln, re.I)
        else:
            code = re.sub(r'/\*.*?(?:\*/|$)', '', ln)
            m = re.match(r'[A-Za-z_][^;(]*?\b(\w+)\s*\([^;]*$', code)
        if m and m.group(1) in names and all(m.group(1) != n for _, n in starts):
            starts.append((i, m.group(1)))
    out = {'': bugs(lines, asm, starts)}
    for k, (i, n) in enumerate(starts):
        end = starts[k + 1][0] if k + 1 < len(starts) else len(lines)
        if asm:
            proto, desc = asm_comment_above(lines, i, n)
            body = '\n'.join(re.sub(r';.*', '', ln) for ln in lines[i:end])
        else:
            proto = lines[i].strip()
            desc = c_comment_above(lines, i)
            body = re.sub(r'/\*.*?\*/', '', '\n'.join(lines[i:end]), flags=re.S)
            body = re.sub(r'"(?:\\.|[^"\\])*"', '', body)
        out[n] = (proto, first_sentence(desc, n) if desc.strip() else '', body)
    return out, opening_comment(text, asm, names)


def bugs(lines, asm, starts):
    """[(routine or '', latent, text)] of the BUG: and LATENT BUG: comments of a file's lines,
    starts its routines' (line, name). A comment just above a routine is that routine's."""
    out = []
    for i, ln in enumerate(lines):
        m = MARK.search(ln)
        if not m or (';' if asm else '/*') not in ln[:m.start()] and not ln.lstrip().startswith(('*', ';')):
            continue
        if asm:
            text = [ln[m.end():]]
            col = ln.index(';')                 # a note goes on in the lines whose ; lines up with it
            j = i + 1
            while j < len(lines) and lines[j].lstrip().startswith(';') and lines[j].lstrip()[1:].strip() \
                    and not MARK.search(lines[j]) and lines[j].index(';') == col:
                text.append(lines[j].lstrip()[1:].strip())
                j += 1
            end = j - 1
        else:
            rest = ln[m.end():]
            text, j = [], i
            while '*/' not in rest and j + 1 < len(lines):
                text.append(rest)
                j += 1
                rest = re.sub(r'^\s*\*(?!/)\s?', '', lines[j])
            text.append(rest.split('*/')[0])
            end = j
        text = re.sub(r'\s+', ' ', ' '.join(text)).strip()
        after = next(((s, n) for s, n in starts if s > end), None)
        between = lines[end + 1:after[0]] if after else ['x']
        if after and all(not b.strip() or b.startswith('#pragma') or b.lstrip().startswith((';', '/*', '*'))
                         for b in between):
            routine = after[1]
        else:                                   # inside the routine before it, else at file scope
            s, routine = next(((s, n) for s, n in reversed(starts) if s <= i), (0, ''))
            close = re.compile(r'\w+\s+ENDP\b', re.I) if asm else re.compile(r'}')
            if routine and any(close.match(b) for b in lines[s:i]):
                routine = ''
        out.append((routine, bool(m.group(1)), text))
    return out


def file_order(f):
    """Files in executable order (the main one's first), then by name, which is the segment's
    file offset."""
    return next((k for k, e in enumerate(EXES) if PREFIX[e] and f.startswith(PREFIX[e])), 0), f


def gather(d):
    """What both files are made from: the files and their routines, each routine's home files,
    the routines, their (declaration, description, body), the files' opening comments, their bug
    comments, and the symbols."""
    man, syms = Manifest(d), Symbols(os.path.join(d, 'symbols.json'))
    files = {}                                  # file: its routines, in any executable
    for exe in EXES:
        for f in man.files(exe):
            files.setdefault(f, [])
            for n in man.names(exe, f):
                if n not in files[f]:
                    files[f].append(n)
    homes = {}                                  # routine: the files that define it, home first
    for f in sorted(files, key=file_order):
        for n in files[f]:
            homes.setdefault(n, []).append(f)
    routines = set(homes)
    info, heads, marks = {}, {}, {}
    for f in sorted(files, key=file_order):
        found, heads[f] = scan(version_path(d, f), set(files[f]))
        marks[f] = found.pop('')
        for n, v in found.items():
            if homes[n][0] == f:
                info[n] = v
    return files, homes, routines, info, heads, marks, syms


def build_bugs(d, parts=None):
    """The bug list's text."""
    files, homes, routines, info, heads, marks, syms = parts or gather(d)
    found = {False: [], True: []}
    for f in sorted(files, key=file_order):
        for routine, latent, text in marks[f]:
            if routine and homes.get(routine, [f])[0] != f:
                continue                        # a copy's note: listed at its home
            where = f'[`{routine}`]({NAME}#{routine.lower()}) in `{f}`' if routine else f'`{f}`'
            found[latent].append(f'- {where}: {text}')
    out = [f'# Bugs of {PROJECT["game"]} ({os.path.basename(os.path.normpath(d))})', '',
           f'Made by `tools/matching/overview_dos.py` from the comments in the source that begin '
           f'`BUG:` or `LATENT BUG:`: change those, not this file. A bug shows in the game; a latent '
           f'bug is wrong code that nothing the game does sets off.', '',
           f'## Bugs ({len(found[False])})', ''] + (found[False] or ['None marked yet.']) + \
          ['', f'## Latent bugs ({len(found[True])})', ''] + (found[True] or ['None marked yet.'])
    return '\n'.join(out) + '\n'


def call_graph(parts):
    """{routine: the other routines its body names}, from gather()'s parts."""
    files, homes, routines, info, heads, marks, syms = parts
    word = re.compile(r'\b_?(\w+)\b')
    return {n: {m.group(1) for m in word.finditer(v[2]) if m.group(1) in routines and m.group(1) != n}
            for n, v in info.items()}


def build(d, parts=None):
    """The routine overview's text."""
    parts = parts or gather(d)
    files, homes, routines, info, heads, marks, syms = parts
    calls = {n: sorted(cs, key=str.lower) for n, cs in call_graph(parts).items()}
    callers = {n: [] for n in routines}
    for n, cs in calls.items():
        for c in cs:
            callers[c].append(n)

    def links(ns):
        ns = sorted(ns, key=str.lower)
        out = ', '.join(f'[`{x}`](#{x.lower()})' for x in ns[:MAX_LINKS])
        return out + (f' and {len(ns) - MAX_LINKS} more' if len(ns) > MAX_LINKS else '')

    named = sum(1 for n in routines if not n.startswith('FUN_'))
    described = sum(1 for v in info.values() if v[1])
    out = [f'# Routines of {PROJECT["game"]} ({os.path.basename(os.path.normpath(d))})', '',
           f'Made by `tools/matching/overview_dos.py` from the source: change the comments in the '
           f'source, not this file. {named} of {len(routines)} routines are named, {described} '
           f'described.', '', '## Files', '']
    for f in sorted(files, key=file_order):
        n_named = sum(1 for n in files[f] if not n.startswith('FUN_'))
        out.append(f'- [`{f}`](#{f.lower().replace(".", "")}): {len(files[f])} routines, '
                   f'{n_named} named')
    for f in sorted(files, key=file_order):
        out += ['', f'## {f}', '']
        if heads[f]:
            out += [heads[f], '']
        for n in files[f]:
            if homes[n][0] != f:
                out.append(f'- [`{n}`](#{n.lower()}): compiled here too, from the same code as in '
                           f'`{homes[n][0]}`.')
                continue
            proto, desc, _ = info.get(n, ('', '', ''))
            where = ', '.join(f'{e} 0x{syms.address(n, e)[1]:X}' for e in EXES
                              if syms.address(n, e) and syms.address(n, e)[0] == 'code')
            also = [g for g in homes[n][1:]]
            item = [f'- <a id="{n.lower()}"></a>**`{n}`**: {desc or "(no description yet)"}',
                    f'  `{proto}`' if proto else '  (no declaration found)',
                    f'  {where}' + (f'; also in {", ".join(f"`{g}`" for g in also)}' if also else '')]
            if calls.get(n):
                item.append(f'  Calls {links(calls[n])}.')
            if callers.get(n):
                item.append(f'  Called by {links(callers[n])}.')
            out.append('  \n'.join(item))      # a line break within the item
    return '\n'.join(out) + '\n'


def outputs(d):
    """{file name in the version's directory: its text}"""
    parts = gather(d)
    return {NAME: build(d, parts), BUGS: build_bugs(d, parts)}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--version', default=VERSION, help='the version directory')
    ap.add_argument('--check', action='store_true', help='exit 1 if a file is out of date')
    a = ap.parse_args()
    stale = 0
    for name, text in outputs(a.version).items():
        path = os.path.join(a.version, name)
        if a.check:
            old = read(path) if os.path.exists(path) else ''
            stale += old != text
            print(f'{name} is ' + ('out of date: run overview_dos.py' if old != text else 'up to date'))
            continue
        open(path, 'w', encoding='latin1', newline='\n').write(text)
        print(f'wrote {path}')
    return 1 if stale else 0


if __name__ == '__main__':
    sys.exit(main())
