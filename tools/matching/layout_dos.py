"""Lays out a version's segment files so that every routine compiles at its address: each file
defines every routine of its segment in address order, and a placeholder (a routine not yet
matched) is padded with zero bytes (`__emit__` of MOM.H's PAD16 and PAD256) to its routine's
exact length. Word alignment (-a) pads a switch table by where it falls, so a routine can match
only at its own address.

    layout_dos.py EXE [--version DIR] [FILE...]

Each FILE (default: every S*.C of the version) is laid out in place; a matched routine whose
compiled length is not its length in the executable is reported, and the routines after it are
left where they fall. An inventory entry inside a matched routine's compiled extent is taken to be
part of it and gets no placeholder, as does one shorter than the shortest routine BCC compiles,
which is left to the routine before it; a routine the file defines counts even where the
inventory does not list it. A routine defined as a label inside another (`asm _FUN_x label far`,
a second entry point) is matched when the routine holding it is.
"""
import argparse
import json
import os
import re
import sys
import tempfile

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from match_dos import Obj, compile_candidate  # noqa: E402

DEF = re.compile(r'^[A-Za-z_][^;(]*\b(FUN_([0-9A-F]{5}))\s*\(')
LABEL = re.compile(r'^\s*asm\s+_?(FUN_[0-9A-F]{5})\s+label\b')
FILL = re.compile(r'^\s*__emit__\((?:PAD256|PAD16|0)(?:, (?:PAD16|0))*\);\s*$')
LEADING = re.compile(r'^\s*(/\*|\*|#pragma)|\*/\s*$')
MIN_PLACEHOLDER = 5      # push bp; mov bp, sp; pop bp; retf: the shortest routine BCC compiles


def spans(inv):
    """{frame base: (start, end, routine entries)} of the inventory's code segments."""
    out = {}
    for _k, base, start, end, _ovl in inv.segs:
        out[base] = (start, end, sorted(a for a in inv.routines if start <= a < end))
    return out


def definitions(lines):
    """[(name, address, first line, line of the closing brace)] in file order."""
    out = []
    for i, l in enumerate(lines):
        m = DEF.match(l)
        if m and not l.rstrip().endswith(';'):
            j = i
            while lines[j].rstrip() != '}':
                j += 1
            out.append((m.group(1), int(m.group(2), 16), i, j))
    return out


def fill_lines(n):
    """Statements that emit n zero bytes, at most 256 a statement (BCC runs out of memory on
    much more)."""
    out = ['    __emit__(PAD256);'] * (n // 256)
    n %= 256
    if n:
        parts = ['PAD16'] * (n // 16) + ['0'] * (n % 16)
        out.append('    __emit__(' + ', '.join(parts) + ');')
    return out


def split_params(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch == ',' and depth == 0:
            out.append(cur.strip())
            cur = ''
            continue
        depth += ch in '(['
        depth -= ch in ')]'
        cur += ch
    if cur.strip():
        out.append(cur.strip())
    return out


def signature(name, mom_h):
    """The placeholder's definition line, from its prototype in MOM.H if it has one."""
    m = re.search(r'^([^\n;]*?)\b' + name + r'\s*\(([^;]*)\)\s*;', mom_h, re.M)
    if not m:
        return f'void far {name}(void)'
    params = []
    for k, p in enumerate(split_params(m.group(2)), 1):
        if p in ('void', '...'):
            params.append(p)
        elif '(*)' in p or '*)' in p:
            params.append(p.replace('*)', f'*p{k})', 1))
        else:
            params.append(f'{p} p{k}')
    return f'{m.group(1)}{name}({", ".join(params)})'


def types(definition):
    """A definition or prototype line without its parameter names, spaces normalized."""
    m = re.match(r'([^(]*\w)\s*\((.*)\)\s*;?\s*$', definition.strip())
    if not m:
        return definition.strip()
    params = []
    for p in split_params(m.group(2)):
        if re.search(r'\(\s*(far\s+|near\s+)?\*', p):
            p = re.sub(r'\(\s*(far\s+|near\s+)?\*\s*\w*\s*\)', r'(\1*)', p)
        elif p not in ('void', '...') and re.search(r'[\w\]]\s+\**\s*\w+(\[[^\]]*\])*$', p):
            p = re.sub(r'\s*\b\w+((\[[^\]]*\])*)$', r'\1', p)
        params.append(re.sub(r'\s+', ' ', p).strip())
    return re.sub(r'\s+', ' ', m.group(1)) + '(' + ','.join(params) + ')'


class LayoutError(Exception):
    """A segment file that does not compile."""


def build(text, mom_h, name, bcc):
    """Compile one segment file; {public: (offset, length)} of its code, in offset order."""
    with tempfile.TemporaryDirectory() as tmp:
        os.makedirs(os.path.join(tmp, 'src'))
        open(os.path.join(tmp, 'src', name), 'w', encoding='latin1', newline='\n').write(text)
        open(os.path.join(tmp, 'src', 'MOM.H'), 'w', encoding='latin1', newline='\n').write(mom_h)
        built, err = compile_candidate({'bcc': bcc}, tmp)
        if err:
            raise LayoutError(f'{name}: {err}')
        obj = Obj(built[0][0])
    code = {k for k, s in enumerate(obj.segs) if s and s['class'] == 'CODE'}
    assert len(code) == 1, name
    size = len(obj.segs[next(iter(code))]['data'])
    pubs = sorted((o, n.lstrip('_')) for n, s, o, _l in obj.pubs if s in code)
    out = {}
    for k, (o, n) in enumerate(pubs):
        out[n] = (o, (pubs[k + 1][0] if k + 1 < len(pubs) else size) - o)
    return out


def lay_out(text, mom_h, name, start, end, entries, matched, bcc):
    """`text` (LF line ends) laid out; also the problems found, as lines."""
    lines = [l for l in text.split('\n') if not FILL.match(l)]
    matched = set(matched) | {n for n, _at, i, j in definitions(lines)     # holds a matched label
                              if any((m := LABEL.match(l)) and m.group(1) in matched for l in lines[i:j])}
    for n, _at, i, j in definitions(lines):     # a placeholder is defined as MOM.H declares it
        if n not in matched and [l.strip() for l in lines[i + 1:j + 1]] == ['{', '}'] \
                and types(lines[i]) != types(signature(n, mom_h)):
            lines[i] = signature(n, mom_h)
    have = definitions(lines)
    sizes = build('\n'.join(lines), mom_h, name, bcc)
    problems = []
    inside = set()                      # inventory entries within a matched routine
    for n, at, _i, _j in have:
        if n in matched:
            inside |= {e for e in entries if at < e < at + sizes[n][1]}
    defined = {at for _n, at, _i, _j in have} | {int(m.group(1)[4:], 16) for l in lines if (m := LABEL.match(l))}
    entries = sorted((set(entries) - inside) | defined)     # the file may know a routine more
    ends = entries[1:] + [end]
    entries = [e for e, nxt in zip(entries, ends) if e in defined or nxt - e >= MIN_PLACEHOLDER]
    for at in sorted(set(entries) - defined, reverse=True):     # insert the missing routines
        n = f'FUN_{at:05X}'
        later = [d for d in definitions(lines) if d[1] > at]
        if later:
            i = later[0][2]
            while i > 0 and LEADING.search(lines[i - 1]):
                i -= 1
        else:
            i = len(lines)
            while i > 0 and not lines[i - 1].strip():
                i -= 1
        lines[i:i] = [signature(n, mom_h), '{', '}', '']
    order = [d[1] for d in definitions(lines)]
    if order != sorted(order):
        problems.append('routines are not in address order')
        return '\n'.join(lines), problems
    for _ in range(6):                  # pad each placeholder; jumps may grow, so repeat
        sizes = build('\n'.join(lines), mom_h, name, bcc)
        defs = definitions(lines)
        changed = False
        for n, at, i, j in reversed(defs):
            nxt = next((e for e in entries if e > at), end)
            want = nxt - at
            if n in matched or at not in entries:
                continue
            have_fill = sum(fill_size(l) for l in lines[i:j] if FILL.match(l))
            need = want - sizes[n][1] + have_fill
            if need < 0:
                problems.append(f'{n}: its placeholder is {sizes[n][1] - have_fill} bytes, '
                                f'longer than the routine ({want})')
                need = 0
            if need != have_fill:
                body = [l for l in lines[i:j] if not FILL.match(l)]
                lines[i:j] = body + fill_lines(need)
                changed = True
        if not changed:
            break
    sizes = build('\n'.join(lines), mom_h, name, bcc)
    for n, at, _i, _j in definitions(lines):
        if sizes[n][0] != at - start:
            problems.append(f'{n} compiles at +0x{sizes[n][0]:X}, the executable has it at '
                            f'+0x{at - start:X}')
            break
    for n, at, _i, _j in definitions(lines):
        if n in matched:
            nxt = next((e for e in entries if e > at), end)
            if sizes[n][1] != nxt - at:
                problems.append(f'{n} (matched) compiles to {sizes[n][1]} bytes; the executable '
                                f'gives it {nxt - at}')
    return '\n'.join(lines), problems


def fill_size(line):
    inner = line[line.index('(') + 1:line.rindex(')')]
    return sum({'PAD256': 256, 'PAD16': 16, '0': 1}[p.strip()] for p in inner.split(','))




_spans = {}


def segment_spans(exe):
    """spans() of the executable's inventory, built once per executable."""
    if exe not in _spans:
        from match_dos import derived

        def compute():
            from inventory_dos import Inventory
            inv = Inventory(exe)
            inv.run()
            return {str(b): v for b, v in spans(inv).items()}
        deps = [os.path.join(os.path.dirname(_here), 'inventory_dos.py'), os.path.abspath(__file__)]
        _spans[exe] = {int(b): (s, e, entries) for b, (s, e, entries) in
                       derived('spans', exe, deps, compute).items()}
    return _spans[exe]


def lay_out_file(name, text, version, exe):
    """lay_out() for segment file `name` of `version`, with `text` as its source (LF line ends)
    and the version's MOM.H and matches.json."""
    man = json.load(open(os.path.join(version, 'matches.json'), encoding='utf-8'))
    mom_h = open(os.path.join(version, 'MOM.H'), encoding='latin1').read().replace('\r\n', '\n')
    start, end, entries = segment_spans(exe)[int(name[1:-2], 16)]
    matched = {r['routine'].lstrip('_') for r in man['routines'] if r['file'] == name}
    return lay_out(text, mom_h, name, start, end, entries, matched, man['bcc'])


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    p.add_argument('exe')
    p.add_argument('--version', default=os.path.join(os.path.dirname(os.path.dirname(_here)),
                                                     'mom131'))
    p.add_argument('files', nargs='*')
    a = p.parse_args()
    files = a.files or sorted(f for f in os.listdir(a.version) if re.match(r'S[0-9A-F]+\.C$', f))
    bad = 0
    for f in files:
        path = os.path.join(a.version, f)
        raw = open(path, encoding='latin1', newline='').read()
        try:
            text, problems = lay_out_file(f, raw.replace('\r\n', '\n'), a.version, a.exe)
        except LayoutError as e:
            text, problems = raw, [str(e)]
        if '\r\n' in raw:
            text = text.replace('\n', '\r\n')
        if text != raw:
            open(path, 'w', encoding='latin1', newline='').write(text)
        print(f'{f}: ' + ('laid out' if not problems else '; '.join(problems)))
        bad += bool(problems)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
