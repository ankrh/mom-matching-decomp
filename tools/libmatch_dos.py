"""Instrument: finds the modules of Borland C++ 3.1's libraries that a DOS WIZARDS.EXE build links
in, and which of the routine inventory's routines they are; read by the user and by agents that
count or choose routines to reconstruct.

    libmatch_dos.py EXE [--borland DIR] [--json FILE] [--data]

Each module of C0M.OBJ and the medium-model libraries (CM.LIB, MATHM.LIB, EMU.LIB, FP87.LIB,
OVERLAY.LIB, GRAPHICS.LIB) is split out of its library, and each of its code segments is looked
for in the executable byte for byte, except the fields its fixups leave to the linker (and the
opcode of a far call, which TLINK may turn into `nop; push cs; call near`). A segment is found
when its bytes occur at exactly one place and no other module's are found there, unless
those are the same bytes (TOUPPER and FTOUPPER): library code either way, named by the first. A segment
with fewer than MIN_ANCHOR bytes free of fixups in a row is too short to place by its bytes
alone; it is found where it starts right after a found library segment and is the only short
segment whose bytes fit there, since the linker puts a library's modules next to each other.
An inventory routine is a library routine when it starts inside a found segment. --json writes, for each library routine, its
library, module and public name, if it has one.

library_data() places the linked modules' data in DGROUP. A segment of a module whose code was
found is where the executable's code, at that code's fixups into the segment, says it is. A module
whose public data the found code names is placed by that public's address, and taken as linked
when its bytes, fixup fields aside, are there. The rest (the startup's _INIT_ and _EXIT_ entries
and their kind) are looked for between their neighbouring segments, and not before the first
library module that the code places in the same segment, since the libraries link after the
program's own objects; bytes that fit at several places go to the first free one, in the
modules' link order. --data prints the placements.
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
    """A segment's bytes and the mask of the bytes the linker may change (False)."""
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
    found, report, short = [], {}, []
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
                    short.append((lib, name, obj, s, data, free))
                elif len(at) > 1:
                    r['ambiguous'] += 1
                elif at:
                    hit = True
                    r['bytes'] += len(data)
                    pubs = {o: n for n, s2, o, _l in obj.pubs if s2 == s}
                    found.append({'lib': lib, 'module': name, 'seg': s, 'start': at[0],
                                  'end': at[0] + len(data), 'publics': pubs, 'bytes': data})
            r['found'] += hit
    starts = {f['start'] for f in found}
    for at in sorted({f['end'] for f in found} - starts):      # short segments after found ones
        fits = [x for x in short if at + len(x[4]) <= len(exe) and
                all(not fr or exe[at + i] == b for i, (b, fr) in enumerate(zip(x[4], x[5])))]
        if len(fits) == 1:
            lib, name, obj, s, data, _free = fits[0]
            r = report[lib]
            r['short'] -= 1
            r['found'] += 1
            r['bytes'] += len(data)
            pubs = {o: n for n, s2, o, _l in obj.pubs if s2 == s}
            found.append({'lib': lib, 'module': name, 'seg': s, 'start': at,
                          'end': at + len(data), 'publics': pubs})
    for at in sorted({f['start'] for f in found}):    # modules of the same bytes: library either way
        same = [f for f in found if f['start'] == at]
        if len(same) > 1 and all(f.get('bytes') is not None and f['bytes'] == same[0]['bytes']
                                 for f in same):
            same[0]['also'] = [f['module'] for f in same[1:]]
            for f in same[1:]:
                found.remove(f)
                report[f['lib']]['found'] -= 1
                report[f['lib']]['bytes'] -= f['end'] - f['start']
    for f in found:
        f.pop('bytes', None)
    starts = [f['start'] for f in found]
    for f in [f for f in found if starts.count(f['start']) > 1]:
        found.remove(f)                         # no two modules link to one place
        r = report[f['lib']]
        r['found'] -= 1
        r['ambiguous'] += 1
        r['bytes'] -= f['end'] - f['start']
    return found, report


DGROUP_ORDER = ['_DATA', '_CONST', '_CVTSEG', '_SCNSEG', '_INIT_', '_INITEND_', '_EXIT_',
                '_EXITEND_', '_BSS', '_BSSEND', '_STACK']     # C0M.OBJ's order of DGROUP's segments
EMPTY = ('BSS', 'BSSEND', 'STACK')                            # classes with no bytes in the file
ALIGN = {1: 1, 2: 2, 3: 16, 4: 256}                           # SEGDEF alignment -> bytes


def library_objects(borland=None):
    """{(library, module): Obj} of every module the libraries hold."""
    borland = borland or setting('borland')
    out = {}
    for lib in LIBS:
        for name, raw in modules(os.path.join(borland, 'LIB', lib)):
            try:
                out[(lib, name)] = Obj(name, raw)
            except ValueError:
                pass
    return out


def segment(o, name):
    """The index of an object's segment by name."""
    return next(k for k, sg in enumerate(o.segs) if sg and sg['name'] == name)


def library_data(exe, ds, found, objs, segment_base):
    """The DGROUP segments of the linked library modules, a list of {lib, module, seg (its name),
    start, end (DGROUP offsets), how}, and the problems met (strings). exe: the executable's bytes;
    ds: the file offset of DGROUP; found: run()'s code segments; objs: library_objects();
    segment_base: Exe.segment_base, to check a pointer to the module's own code. Bytes past the
    file's end are zeros: TLINK leaves an image's trailing zeros out (ITEMMAKE.EXE's last two)."""
    exe = exe + bytes(0x10000)
    def word(at):
        return exe[at] | exe[at + 1] << 8

    votes, addr = {}, {}
    linked = {(f['lib'], f['module']) for f in found}
    for f in found:                                     # the code's fixups into DGROUP
        o = objs[(f['lib'], f['module'])]
        have = o.segs[f['seg']]['data']
        for fx in o.fixups:
            if fx['seg'] != f['seg'] or fx['loc'] not in (1, 5) or fx['self_rel'] or \
                    o.frame_name(fx) not in ('grp:DGROUP', 'target'):
                continue
            v = (word(f['start'] + fx['off']) - (have[fx['off']] | have[fx['off'] + 1] << 8)
                 - fx['disp']) & 0xFFFF
            kind, idx = fx['target']
            if kind == 0 and o.segs[idx]['name'] in DGROUP_ORDER:
                c = votes.setdefault((f['lib'], f['module'], o.segs[idx]['name']), {})
                c[v] = c.get(v, 0) + 1
            elif kind == 2:
                c = addr.setdefault(o.exts[idx], {})
                c[v] = c.get(v, 0) + 1
    defs = {}                                           # public data -> its definers
    for key, o in objs.items():
        for n, s, off, _l in o.pubs:
            if s and o.segs[s]['name'] in DGROUP_ORDER:
                defs.setdefault(n, []).append((key, o.segs[s]['name'], off))
    for n, c in addr.items():
        if len(defs.get(n, [])) == 1:
            (lib, mod), sname, off = defs[n][0]
            cc = votes.setdefault((lib, mod, sname), {})
            for v, k in c.items():
                cc[(v - off) & 0xFFFF] = cc.get((v - off) & 0xFFFF, 0) + k

    code = {}                                           # (module, code segment) -> its offset
    for f in found:
        base = segment_base(f['start'])
        if base is not None:
            code[(f['lib'], f['module'], f['seg'])] = f['start'] - base

    def fits(key, o, sname, at):
        s = segment(o, sname)
        if o.segs[s]['class'] in EMPTY:
            return True
        data, free = pattern(o, s)
        if not all(not fr or exe[ds + at + i] == b for i, (b, fr) in enumerate(zip(data, free))):
            return False
        for fx in o.fixups:                             # pointers to the module's own code
            kind, idx = fx['target']
            if fx['seg'] != s or kind != 0 or fx['loc'] not in (1, 3, 5) or \
                    (key[0], key[1], idx) not in code:
                continue
            want = (code[(key[0], key[1], idx)] + (data[fx['off']] | data[fx['off'] + 1] << 8)
                    + fx['disp']) & 0xFFFF
            if word(ds + at + fx['off']) != want:
                return False
        return True

    out, problems = [], []
    for (lib, mod, sname), c in sorted(votes.items()):
        o = objs[(lib, mod)]
        v = max(c, key=c.get)
        if len(c) > 1:
            problems.append(f'{lib} {mod} {sname}: its code places it at '
                            + ', '.join(f'ds:0x{x:04X}' for x in sorted(c)))
        if not fits((lib, mod), o, sname, v):
            if (lib, mod) in linked:
                problems.append(f'{lib} {mod} {sname} at ds:0x{v:04X}: its bytes differ')
            continue                                    # a public the program defines itself
        linked.add((lib, mod))
        out.append({'lib': lib, 'module': mod, 'seg': sname, 'start': v,
                    'end': v + len(o.segs[segment(o, sname)]['data']), 'how': 'fixups'})
    rank = {}                                           # link order, as the data shows it
    for p in sorted(out, key=lambda p: p['start']):
        rank.setdefault((p['lib'], p['module']), len(rank))
    done = {(p['lib'], p['module'], p['seg']) for p in out}
    todo = sorted({(key, sg['name']) for key in linked for sg in objs[key].segs[1:]
                   if sg and sg['name'] in DGROUP_ORDER and sg['data'] and sg['class'] not in EMPTY
                   and (key[0], key[1], sg['name']) not in done},
                  key=lambda t: (DGROUP_ORDER.index(t[1]), rank.get(t[0], len(rank)), t[0]))
    for key, sname in todo:                             # the startup's small segments
        o = objs[key]
        sg = o.segs[segment(o, sname)]
        i, n, align = DGROUP_ORDER.index(sname), len(sg['data']), ALIGN.get(sg['align'], 1)
        lo = max([p['end'] for p in out if DGROUP_ORDER.index(p['seg']) < i] + [0]
                 + [min([p['start'] for p in out if p['seg'] == sname and p['how'] == 'fixups'
                         and p['lib'].endswith('.LIB')] or [0])])
        hi = min([p['start'] for p in out if DGROUP_ORDER.index(p['seg']) > i] + [0x10000])
        taken = [(p['start'], p['end']) for p in out]
        hits = [a for a in range(lo + -lo % align, hi - n + 1, align)
                if not any(s < a + n and a < e for s, e in taken) and fits(key, o, sname, a)]
        if not hits:
            problems.append(f'{key[0]} {key[1]} {sname}: {n} bytes, found nowhere in '
                            f'ds:0x{lo:04X}..0x{hi:04X}')
            continue
        out.append({'lib': key[0], 'module': key[1], 'seg': sname, 'start': hits[0],
                    'end': hits[0] + n, 'how': 'bytes' if len(hits) == 1 else 'bytes, link order'})
    out.sort(key=lambda p: (p['start'], DGROUP_ORDER.index(p['seg'])))
    return out, problems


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
    ap.add_argument('--data', action='store_true', help="print the library modules' DGROUP data")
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
    if a.data:
        from match_dos import Exe
        exe = Exe(a.exe)
        places, problems = library_data(inv.d, exe.ds, found, library_objects(a.borland),
                                        exe.segment_base)
        for p in places:
            print(f"{p['seg']:10} ds:0x{p['start']:04X}..0x{p['end']:04X}  {p['lib']:12} "
                  f"{p['module']:12} {p['how']}")
        for p in problems:
            print('PROBLEM ' + p)
    return 0


if __name__ == '__main__':
    sys.exit(main())
