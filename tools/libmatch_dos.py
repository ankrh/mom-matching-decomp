"""Instrument: finds the modules of Borland C++ 3.1's libraries that a DOS WIZARDS.EXE build links
in, and which of the routine inventory's routines they are; read by the user and by agents that
count or choose routines to reconstruct.

    libmatch_dos.py EXE [--borland DIR] [--json FILE]

Each module of C0M.OBJ and the medium-model libraries (CM.LIB, MATHM.LIB, EMU.LIB, FP87.LIB,
OVERLAY.LIB, GRAPHICS.LIB) is split out of its library, and each of its code segments is looked
for in the executable byte for byte, except the fields its fixups leave to the linker (and the
opcode of a far call, which TLINK may turn into `nop; push cs; call near`). A segment is found
when its bytes occur at exactly one place; segments with fewer than MIN_ANCHOR bytes free of
fixups in a row are too short to place and are not looked for. An inventory routine is a library
routine when it starts inside a found segment. --json writes, for each library routine, its
library, module and public name, if it has one.
"""
import argparse
import json
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), 'matching'))
from match_dos import FIELD_SIZE, LIBRARY_FILES, Obj, file_problems, setting  # noqa: E402

LIBS = ['C0M.OBJ', 'CM.LIB', 'MATHM.LIB', 'EMU.LIB', 'FP87.LIB', 'OVERLAY.LIB', 'GRAPHICS.LIB']
MIN_ANCHOR = 8


def modules(path):
    """(module name, bytes) of each object module in an OMF library or object file."""
    d = open(path, 'rb').read()
    if d[0] != 0xF0:                            # a plain object file
        return [(os.path.basename(path), d)]
    page = int.from_bytes(d[1:3], 'little') + 3
    out, p = [], page
    while p < len(d) and d[p] != 0xF1:
        start, name = p, None
        while True:
            typ, ln = d[p], int.from_bytes(d[p + 1:p + 3], 'little')
            if typ == 0x80:
                name = d[p + 4:p + 4 + d[p + 3]].decode('latin1')
            p += 3 + ln
            if typ in (0x8A, 0x8B):
                break
        out.append((name, d[start:p]))
        p = (p + page - 1) // page * page
    return out


def pattern(obj, s):
    """A code segment's bytes and the mask of the bytes the linker may change."""
    data = bytes(obj.segs[s]['data'])
    free = [True] * len(data)
    for fx in obj.fixups:
        if fx['seg'] != s:
            continue
        o = fx['off']
        for i in range(o, min(o + FIELD_SIZE.get(fx['loc'], 2), len(data))):
            free[i] = False
        if fx['loc'] == 3 and o > 0 and data[o - 1] == 0x9A:
            free[o - 1] = False                 # TLINK may rewrite the far call's opcode
    return data, free


def anchor(free):
    """Start and length of the longest run of bytes free of fixups."""
    best, run_start = (0, 0), None
    for i, f in enumerate(free + [False]):
        if f and run_start is None:
            run_start = i
        elif not f and run_start is not None:
            if i - run_start > best[1]:
                best = (run_start, i - run_start)
            run_start = None
    return best


def find(exe, data, free):
    """The file offsets where a segment's bytes occur, fixup fields aside."""
    a, n = anchor(free)
    if n < MIN_ANCHOR:
        return None
    key, hits, q = data[a:a + n], [], 0
    while True:
        q = exe.find(key, q)
        if q < 0:
            return hits
        at = q - a
        if at >= 0 and at + len(data) <= len(exe) and \
                all(not f or exe[at + i] == b for i, (b, f) in enumerate(zip(data, free))):
            hits.append(at)
        q += 1


def run(exe, borland=None):
    """The library code segments found in the executable's bytes, and a report per library. With
    no `borland` directory, the toolchain's, whose libraries must be the expected ones."""
    if borland is None:
        borland = setting('borland')
        bad = file_problems(borland, LIBRARY_FILES)
        if bad:
            raise SystemExit('Borland C++ 3.1 is not the expected install:\n' + '\n'.join(bad))
    found, report = [], {}
    for lib in LIBS:
        path = os.path.join(borland, 'LIB', lib)
        r = report.setdefault(lib, {'modules': 0, 'found': 0, 'ambiguous': 0, 'short': 0,
                                    'bytes': 0})
        for name, raw in modules(path):
            r['modules'] += 1
            try:
                obj = Obj(name, raw)
            except ValueError:
                r['short'] += 1                 # records the reader does not handle
                continue
            hit = False
            for s in range(1, len(obj.segs)):
                seg = obj.segs[s]
                if seg['class'] != 'CODE' or not seg['data']:
                    continue
                data, free = pattern(obj, s)
                at = find(exe, data, free)
                if at is None:
                    r['short'] += 1
                elif len(at) > 1:
                    r['ambiguous'] += 1
                elif at:
                    hit = True
                    r['bytes'] += len(data)
                    pubs = {o: n for n, s2, o, _l in obj.pubs if s2 == s}
                    found.append({'lib': lib, 'module': name, 'start': at[0],
                                  'end': at[0] + len(data), 'publics': pubs})
            r['found'] += hit
    return found, report


def library_routines(found, entries):
    """{entry: {lib, module, public}} for the routine entries inside found library code;
    modules with the same bytes share a routine and their names are joined with '/'."""
    out = {}
    for f in found:
        for at in entries:
            if f['start'] <= at < f['end']:
                r = out.setdefault(at, {'lib': f['lib'], 'module': [], 'public': []})
                r['module'].append(f['module'])
                if f['publics'].get(at - f['start']):
                    r['public'].append(f['publics'][at - f['start']])
    for r in out.values():
        r['module'] = '/'.join(r['module'])
        r['public'] = '/'.join(r['public']) or None
    return out


def main():
    from inventory_dos import Inventory
    ap = argparse.ArgumentParser()
    ap.add_argument('exe')
    ap.add_argument('--borland', help="a BORLANDC directory (default: the toolchain's)")
    ap.add_argument('--json')
    a = ap.parse_args()
    inv = Inventory(a.exe, a.borland)
    inv.run()
    found, report = inv.library_found, inv.library_report
    routines = {at: r['library'] for at, r in inv.routines.items() if r['library']}
    size = {at: r['end'] - at for at, r in inv.routines.items()}
    print('library       modules  linked  ambiguous  not placed  code bytes')
    for lib, r in report.items():
        print(f"{lib:12} {r['modules']:8} {r['found']:7} {r['ambiguous']:10} {r['short']:11}"
              f" {r['bytes']:11}")
    print(f'{len(found)} library code segments found, {sum(f["end"] - f["start"] for f in found)}'
          f' bytes; {len(routines)} of {len(inv.routines)} inventory routines are library code'
          f' ({sum(size[a] for a in routines)} of {sum(size.values())} bytes)')
    segs = sorted({inv.seg_of(a)[1] for a in routines})
    print('in segments ' + ', '.join(f'S{b:05X}' for b in segs))
    if a.json:
        json.dump({f'0x{at:X}': v for at, v in sorted(routines.items())},
                  open(a.json, 'w'), indent=1)
    return 0


if __name__ == '__main__':
    sys.exit(main())
