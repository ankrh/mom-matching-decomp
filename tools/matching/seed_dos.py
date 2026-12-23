"""Seed a segment file's placeholders with their routines' string literals, from the executable
--exe (default FILES: the C files matches.json lists for it and no other, and those named for its
segments that it lists for none).

    seed_dos.py [--version DIR] --exe EXE [FILES...]

BCC stores a file's string literals one after another in order of first use (after its
initialized data), once each, and with -d a literal that is the tail of an earlier one inside
that one. A placeholder keeps its routine's literals as statements (`"text";`, no code) so that
the literals of the routines matched later land where the executable has them.

The literals are recovered by following them through the executable: each routine of the segment,
in address order, names its new literals by immediate operands, so starting at the file's first
literal, a value counts as the next literal only when it is exactly where the previous one ended
(a value inside an accepted literal is a tail; anything else is a number). Only a file whose
matched routines place its data (verify's DATA MATCH line: N bytes at ds:X) is seeded: its anchors
are the values its matched routines name in [X, X + N), and its start, at most WINDOW bytes before
X, is the one whose chain covers the most anchors, then the longest. Existing literal statements
in placeholders are replaced. Initialized data other than literals is not seeded;
`match_dos.py verify` checks the result.
"""
import argparse
import os
import re
import sys

MATCHING = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [MATCHING, os.path.dirname(MATCHING)]
from match_dos import Exe, game_exe  # noqa: E402
from layout_dos import FILL, definitions  # noqa: E402
from version_dos import (PREFIX, VERSION, Manifest, Symbols, fun_name,  # noqa: E402
                         source_files, version_path)

WINDOW = 0x400                  # how far before its data's place now a file's first literal may be
LITERAL = re.compile(r'^\s*"(?:[^"\\]|\\.)*";\s*$')
IMMEDIATE = re.compile(r'(?:^|, )0x([0-9a-f]+)$')


def immediates(exe, md, start, end):
    """The 16-bit immediate operands of mov and push in [start, end), in code order."""
    out = []
    for ins in md.disasm(exe.d[start:end], 0):
        if ins.mnemonic in ('mov', 'push'):
            m = IMMEDIATE.search(ins.op_str)
            if m and '[' not in ins.op_str.split(',')[-1]:
                v = int(m.group(1), 16)
                if v < 0x10000:
                    out.append(v)
    return out


def literal(exe, at):
    """The bytes of the NUL-terminated string at ds:at, NUL excluded, or None past the data."""
    base = exe.ds + at
    end = exe.d.find(b'\0', base)
    return None if end < 0 or end - base > 0x400 else exe.d[base:end]


def chain(exe, refs, start):
    """[(ds offset, bytes, routine)] of the literals from start: refs is [(routine, [values])]
    in address order."""
    pos, out, seen = start, [], []
    for routine, values in refs:
        fresh = sorted({v for v in values if v >= pos})
        for v in fresh:
            if v != pos:
                continue
            s = literal(exe, v)
            if s is None:
                break
            out.append((v, s, routine))
            seen.append((v, v + len(s) + 1))
            pos = v + len(s) + 1
    return out


def covers(lits, v):
    return any(a <= v < a + len(s) + 1 for a, s, _r in lits)


def c_string(s):
    out, prev = [], ''
    for b in s:
        c = chr(b)
        if c == '"' or c == '\\':
            out.append('\\' + c)
        elif c == '?' and prev == '?':
            out.append('\\?')
        elif 32 <= b < 127:
            out.append(c)
        else:
            out.append(f'\\{b:03o}')
        prev = c
    return '"' + ''.join(out) + '"'


def data_places(verify_out):
    """{segment file: (ds offset, size)} of the files whose matched routines place their data, from
    the output of `match_dos.py verify`."""
    return {m.group(1) + '.C': (int(m.group(3), 16), int(m.group(2)))
            for m in re.finditer(r'^DATA MATCH ([A-Z0-9_]{1,8})\.OBJ: (\d+) bytes at ds:0x([0-9A-F]+)',
                                 verify_out, re.M)}


def seed_file(version, sf, exe, inv, places):
    """Seed version's sf, named for its segment in exe; (its literals, how many placeholders hold,
    whether the file changed)."""
    rows = [r for r in Manifest(version).routines(exe.name, Symbols(os.path.join(version, 'symbols.json')))
            if r['file'] == sf]
    names = {r['routine'].lstrip('_') for r in rows}
    matched = {int(r['target'], 0) for r in rows}
    lits = plan(exe, inv, sf, matched, places[sf]) if sf in places else []
    path = version_path(version, sf, exe.name)
    raw = open(path, encoding='latin1', newline='').read()
    new = seed_text(raw.replace('\r\n', '\n'), lits, names, exe.name)
    if '\r\n' in raw:
        new = new.replace('\n', '\r\n')
    if new != raw:
        open(path, 'w', encoding='latin1', newline='').write(new)
    return lits, sum(1 for _a, _s, r in lits if r not in matched), new != raw


def plan(exe, inv, sf, matched, place):
    """The literals of segment file sf, whose data its matched routines place at place, (ds
    offset, size): [(ds offset, bytes, routine)], or [] when no chain covers them."""
    from capstone import CS_ARCH_X86, CS_MODE_16, Cs
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    base = int(sf[1:6], 16)
    seg = next(s for s in inv.segs if s[1] == base)
    routines = sorted(a for a in inv.routines if seg[2] <= a < seg[3])
    refs = [(r, immediates(exe, md, r, inv.routines[r]['end'])) for r in routines]
    at, size = place
    anchors = {v for r, vs in refs if r in matched for v in vs if at <= v < at + max(size, 1)}
    if not anchors:
        return []
    starts = {v for _r, vs in refs for v in vs if at - WINDOW <= v <= max(anchors)}
    best, key = [], None
    for s in sorted(starts):
        if literal(exe, s) is None:
            continue
        lits = chain(exe, refs, s)
        k = (sum(1 for a in anchors if covers(lits, a)), len(lits))
        if key is None or k > key:
            best, key = lits, k
    return best if key and key[0] else []


def seed_text(text, lits, matched_names, exe):
    """text with each placeholder's literal statements replaced by those of lits; exe: the
    executable's name."""
    lines = [ln for ln in text.split('\n')]
    by = {}
    for _a, s, r in lits:
        by.setdefault(fun_name(exe, r), []).append(c_string(s))
    for name, _at, i, j in reversed(definitions(lines, {})):     # placeholders: FUN_ names
        if name in matched_names:
            continue
        body = [ln for ln in lines[i + 2:j] if not LITERAL.match(ln)]
        if any(not FILL.match(ln) for ln in body):
            continue                        # not a placeholder
        lines[i + 2:j] = [f'    {s};' for s in by.get(name, [])] + body
    return '\n'.join(lines)


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    p.add_argument('--version', default=VERSION)
    p.add_argument('--exe', required=True)
    p.add_argument('files', nargs='*')
    a = p.parse_args()
    import subprocess
    from inventory_dos import Inventory
    exe_path = game_exe(a.exe)
    exe, inv = Exe(exe_path), Inventory(exe_path)
    inv.run()
    places = data_places(subprocess.run([sys.executable, os.path.join(MATCHING, 'match_dos.py'), 'verify',
                                         a.version, exe_path], capture_output=True, text=True).stdout)
    lead = PREFIX[exe.name]
    man = Manifest(a.version)
    alone = {f for f in man.files(exe.name) if f.upper().endswith('.C') and
             not any(f in man.files(e) for e in man.exes() if e != exe.name)}
    files = a.files or sorted(alone | {f for f in source_files(a.version) if re.fullmatch(lead + r'[0-9A-F]{5}\.C', f)
                                       and not any(f in man.files(e) for e in man.exes())})
    for sf in files:
        lits, held, changed = seed_file(a.version, sf, exe, inv, places)
        print(f'{sf}: ' + (f'{len(lits)} literals at ds:0x{lits[0][0]:04X}-0x{lits[-1][0] + len(lits[-1][1]):04X}, '
                           f'{held} held by placeholders' + ('' if changed else ', unchanged')
                           if lits else 'not seeded: ' + ('no chain covers its matched routines\' literals'
                                                          if sf in places else 'no matched routine places its data')))
    return 0


if __name__ == '__main__':
    sys.exit(main())
