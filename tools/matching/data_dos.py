"""Instrument: maps a version's data segment (DGROUP) against an executable's (default WIZARDS.EXE),
read by the user and by agents working on the data.

    data_dos.py DIR [EXE] [--gaps N]

Builds and checks the version as `match_dos.py verify` does, then accounts for every byte of
DGROUP. Its bounds are C0M.OBJ's: initialized data from ds:0 to its _BSS, uninitialized data from
there to its _BSSEND. The Borland library's part is placed by libmatch_dos.library_data(). A
source file's _DATA and _BSS are placed where its routines bind them, else by the publics it
defines that symbols.json places, and its _DATA else where its bytes (pointer fields aside) occur
at exactly one free place. It reports what contradicts the executable (a file's data in two places,
contributions that overlap, bytes or pointers that differ, a public away from its name's
address), how many bytes are accounted for, the runs that are not with the globals named in
them (the N largest, default 20), the named uninitialized globals no file defines, the link
order of the files that the places imply, the publics of placed files that symbols.json gives no
address in the executable, and the names symbols.json gives a public's address (aliases).
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from match_dos import check_tree, data_problems, game_exe  # noqa: E402
from libmatch_dos import (ALIGN, DGROUP_ORDER, library_data, library_objects,  # noqa: E402
                          pattern, run as library_code)


def seg_index(obj, name):
    return next((k for k, s in enumerate(obj.segs) if s and s['name'] == name), None)


def account(exe, objs, places, symbols):
    """DGROUP accounted for: a dict of contrib (sorted (start, end, who, segment name); who is
    an object's name, or the library and module), problems, how (files placed by each way),
    unplaced, init_end, bss_end, named (sorted (ds offset, name)) and runs(lo, hi), the runs of
    [lo, hi) no contribution covers, alignment pads aside."""
    found, _ = library_code(exe.d)
    lib, problems = library_data(exe.d, exe.ds, found, library_objects(), exe.segment_base)
    c0m = {p['seg']: p['start'] for p in lib if p['module'] == 'C0M.OBJ'}
    init_end, bss_end = c0m['_BSS'], c0m['_BSSEND']
    contrib = [(p['start'], p['end'], f"{p['lib']} {p['module']}", p['seg']) for p in lib]
    named = sorted((v[1], n) for v, n in symbols.items() if v[0] == 'ds')
    at = {n: o for o, n in named}

    def free_at(a, n):
        return not any(s < a + n and a < e for s, e, _w, _s in contrib)

    how, unplaced = {'routines': 0, 'publics': 0, 'bytes': 0}, []
    searched = []
    for name, obj in sorted(objs.items()):
        for k, sg in enumerate(obj.segs):
            if not sg or sg['name'] not in DGROUP_ORDER or not sg['data']:
                continue
            if sg['name'] not in ('_DATA', '_BSS'):
                problems.append(f"{name}: {len(sg['data'])} bytes in {sg['name']}, not mapped")
                continue
            pubs = {at[n[1:]] - off for n, s, off, _l in obj.pubs
                    if s == k and n[1:] in at}
            bases = set(places.get((name, sg['name']), ()))
            way = 'routines' if bases else 'publics'
            bases |= pubs
            if len(bases) > 1:
                problems.append(f"{name}: its {sg['name']} is placed at "
                                + ', '.join(f'ds:0x{b:04X}' for b in sorted(bases))
                                + ' by its routines and publics')
                continue
            if not bases:
                if sg['name'] == '_DATA':
                    searched.append((name, obj, k))
                else:
                    unplaced.append(f"{name} {sg['name']} ({len(sg['data'])} bytes)")
                continue
            how[way] += 1
            contrib.append((min(bases), min(bases) + len(sg['data']), name, sg['name']))
    for name, obj, k in searched:                       # the rest of the _DATA, by its bytes
        data, mask = pattern(obj, k)
        step = ALIGN.get(obj.segs[k]['align'], 1)
        hits = [a for a in range(0, init_end - len(data) + 1, step)
                if exe.d[exe.ds + a] == data[0] or not mask[0]]
        hits = [a for a in hits if free_at(a, len(data)) and
                all(not m or exe.d[exe.ds + a + i] == b
                    for i, (b, m) in enumerate(zip(data, mask)))]
        if len(hits) == 1:
            how['bytes'] += 1
            contrib.append((hits[0], hits[0] + len(data), name, '_DATA'))
        else:
            unplaced.append(f'{name} _DATA ({len(data)} bytes, '
                            + (f'fits {len(hits)} places)' if hits else 'found nowhere)'))
    for s, e, name, sname in contrib:                   # the source files' bytes and publics
        if name.endswith('.OBJ') and ' ' not in name:
            obj = objs[name]
            if sname == '_DATA':
                for o, msg in data_problems(exe, obj, s, symbols)[:3]:
                    problems.append(f'{name} _DATA at ds:0x{s:04X}, +0x{o:X}: {msg}')
            if not (sname == '_DATA' and s < init_end
                    or sname == '_BSS' and init_end <= s < bss_end):
                problems.append(f'{name} {sname} at ds:0x{s:04X} lies outside its part of DGROUP')
    contrib.sort()
    for (s1, e1, n1, g1), (s2, e2, n2, g2) in zip(contrib, contrib[1:]):
        if s2 < e1:
            problems.append(f'{n1} {g1} ds:0x{s1:04X}..0x{e1:04X} overlaps {n2} {g2} '
                            f'from ds:0x{s2:04X}')

    def runs(lo, hi):
        """The runs of [lo, hi) no contribution covers, alignment pads aside."""
        out, at = [], lo
        for s, e, _n, _g in contrib + [(hi, hi, '', '')]:
            if e < lo or s > hi:
                continue
            s, e = max(s, lo), min(e, hi)
            pad = exe.d[exe.ds + at] if exe.ds + at < len(exe.d) else 0     # past the file: 0
            if s > at and not (s - at == 1 and s % 2 == 0 and pad == 0):
                out.append((at, s))
            at = max(at, e)
        return out

    return {'contrib': contrib, 'problems': problems, 'how': how, 'unplaced': unplaced,
            'init_end': init_end, 'bss_end': bss_end, 'named': named, 'runs': runs}


def publics(acc, objs):
    """{name: ds offset} of the publics in the _DATA and _BSS of the source files account()
    placed."""
    out = {}
    for s, _e, name, sname in acc['contrib']:
        obj = objs.get(name) if ' ' not in name else None
        if obj:
            k = next(i for i, sg in enumerate(obj.segs) if sg and sg['name'] == sname)
            out.update((n[1:], s + off) for n, sg, off, _l in obj.pubs if sg == k)
    return out


def report(exe, objs, places, symbols, gaps=20):
    a = account(exe, objs, places, symbols)
    contrib, problems, how, unplaced = a['contrib'], a['problems'], a['how'], a['unplaced']
    init_end, bss_end, named, runs = a['init_end'], a['bss_end'], a['named'], a['runs']
    covered = {'library': 0, 'game': 0}
    for s, e, n, g in contrib:
        if s < init_end:
            covered['library' if ' ' in n else 'game'] += min(e, init_end) - s
    holes = runs(0, init_end)
    print(f'\nDGROUP: initialized ds:0x0000..0x{init_end:04X} ({init_end} bytes), uninitialized '
          f'..0x{bss_end:04X} ({bss_end - init_end} bytes)')
    print(f"initialized bytes accounted for: {covered['library'] + covered['game']} of {init_end} "
          f"(library {covered['library']}, source files {covered['game']}); "
          f"{sum(e - s for s, e in holes)} in {len(holes)} runs are not")
    print(f"source files placed: {sum(how.values())} (by their routines {how['routines']}, by "
          f"their publics {how['publics']}, by their bytes {how['bytes']}); not placed: "
          f"{len(unplaced)}" + (': ' + ', '.join(unplaced) if unplaced else ''))
    for s, e in sorted(holes, key=lambda h: h[0] - h[1])[:gaps]:
        inside = [n for o, n in named if s <= o < e]
        print(f'  ds:0x{s:04X}..0x{e:04X} {e - s:5} bytes, {len(inside)} named'
              + (': ' + ' '.join(inside[:6]) + (' ...' if len(inside) > 6 else '')
                 if inside else ''))
    bss = [(o, n) for o, n in named if init_end <= o < bss_end]
    lonely = [(o, n) for o, n in bss if not any(s <= o < e for s, e, _n, _g in contrib)]
    print(f'uninitialized globals named: {len(bss)}, of which no file defines {len(lonely)}; '
          f'unaccounted uninitialized bytes: {sum(e - s for s, e in runs(init_end, bss_end))}')
    order = [n[:-4] for s, e, n, g in contrib if g == '_DATA' and ' ' not in n]
    print('link order the _DATA places imply: ' + ' '.join(order))
    at = {n: v for (k, v), n in symbols.items() if k == 'ds'}
    pubs = publics(a, objs)
    missing = sorted(n for n in pubs if n not in at)
    print(f'publics of placed files with no address here: {len(missing)}'
          + (': ' + ' '.join(missing[:12]) + (' ...' if len(missing) > 12 else '') if missing else ''))
    for n, o in sorted(pubs.items(), key=lambda x: x[1]):
        if n in at and at[n] != o:
            print(f'PROBLEM {n} is at ds:0x{o:04X}, symbols.json gives ds:0x{at[n]:04X}')
        other = symbols.get(('ds', o))
        if other and other != n:
            print(f'ALIAS {other} names ds:0x{o:04X}, which {n} is')
    for p in problems:
        print('PROBLEM ' + p)


def main():
    from layout_dos import segment_spans
    ap = argparse.ArgumentParser()
    ap.add_argument('dir')
    ap.add_argument('exe', nargs='?')
    ap.add_argument('--gaps', type=int, default=20, help='how many unaccounted runs to list')
    a = ap.parse_args()
    exe = game_exe(a.exe)
    check_tree(a.dir, exe, segment_spans(exe), {},
               after=lambda e, o, p, s: report(e, o, p, s, a.gaps))
    return 0


if __name__ == '__main__':
    sys.exit(main())
