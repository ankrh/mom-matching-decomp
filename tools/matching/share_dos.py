"""Finds the source files of a version that another executable builds whole, and lists them for it
(AGENTS.md: Source layout); read by the user and by agents matching MAGIC.EXE and ITEMMAKE.EXE.

    share_dos.py EXE [--version DIR] [--from EXE] [--apply]

The files looked at are those --from (default WIZARDS.EXE) builds from that matches.json does not
yet list for EXE. A file is shared when its object's code occurs in EXE byte for byte outside the
fields the object leaves to the linker (match_dos.compare), in a segment of EXE whose frame or
body starts at most 15 bytes before it, and its initialized data matches EXE's where its routines
place it (match_dos.data_problems). Each field binds the name there to its value in EXE, as a
matching run's do; a name must bind one value in every shared file, and two names may not bind
one value. A name symbols.json already places in EXE must bind that place.

It prints each shared file with its place, then the files with a segment of about their length
that differ (the first problem). --apply lists the shared files for EXE in matches.json, each
with --from's routines of it, writes to symbols.json their publics' addresses in EXE and every
name their fields bind (and its --from address to a FUN_ or g_ name of --from's that symbols.json
lacks there), and moves them to the folder of files built into several executables
(version_dos); `match_dos.py verify` then checks them as any file.
"""
import argparse
import os
import re
import sys

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from match_dos import (TASM_OPTS, Exe, Obj, compare, compile_candidate, data_problems,  # noqa: E402
                       game_exe, scratch)
from version_dos import MAIN_EXE, PREFIX, VERSION, Manifest, Symbols, place  # noqa: E402

SLACK = 16          # a segment starts within the paragraph of its frame


def build(version, man):
    """{object name: Obj} of the whole version."""
    cfg = {'bcc': man.bcc, 'tasm': man.tasm or TASM_OPTS, 'src': os.path.abspath(version)}
    with scratch() as tmp:
        cfg['build'] = os.path.join(tmp, 'build')
        built, err = compile_candidate(cfg, tmp)
        if err:
            sys.exit('COMPILE ERROR\n' + err)
        return {os.path.basename(p).upper(): Obj(p) for p in built[0]}


def code_seg(obj):
    segs = [k for k, s in enumerate(obj.segs) if s and s['class'] == 'CODE']
    return segs[0] if len(segs) == 1 else None


def find(exe, obj, symbols):
    """(start, bindings, ds) where obj's code occurs whole in exe, else (None, problems of the
    closest place, None)."""
    seg = code_seg(obj)
    if seg is None:
        return None, [(0, 'not one code segment')], None
    n = len(obj.segs[seg]['data'])
    best = None
    for _k, base, start, end, ovl in exe.segs:
        if not end - SLACK - (0 if ovl else SLACK) <= base + n <= end + SLACK:
            continue
        for x in ([start - base] if ovl else range(SLACK)):
            at = base + x
            problems, bind, _f = compare(exe, obj, seg, 0, n, at, {}, routine=False, names=False)
            ds = bind.get(('seg:_DATA', 'ds'), (None, None))[1]
            if not problems and ds is not None:
                problems = [(o, 'data: ' + m) for o, m in data_problems(exe, obj, ds, symbols)]
            if not problems:
                return at, bind, ds
            if best is None or len(problems) < len(best[1]):
                best = (at, problems)
    return None, (best[1] if best else []), None


def names_of(obj, seg, at, ds, bind):
    """{name: (kind, address)}: obj's publics at their places and every C name its fields bind."""
    out = {}
    for name, s, o, _local in obj.pubs:
        if s == seg:
            out[name.lstrip('_')] = ('code', at + o)
        elif obj.segs[s] and obj.segs[s]['name'] == '_DATA' and ds is not None:
            out[name.lstrip('_')] = ('ds', ds + o)
    for (name, _kind), (kind, value) in bind.items():
        if name.startswith('_') and kind in ('code', 'ds'):
            out.setdefault(name[1:], (kind, value))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('exe')
    ap.add_argument('--version', default=VERSION)
    ap.add_argument('--from', dest='src', default=MAIN_EXE)
    ap.add_argument('--apply', action='store_true')
    a = ap.parse_args()
    exe, src = Exe(game_exe(a.exe)), Exe(game_exe(a.src))
    man, syms = Manifest(a.version), Symbols(os.path.join(a.version, 'symbols.json'))
    have = syms.of(exe.name)
    objs = build(a.version, man)
    shared, names, differ = {}, {}, []
    for f in sorted(set(man.files(src.name)) - set(man.files(exe.name))):
        obj = objs[os.path.splitext(f)[0].upper() + '.OBJ']
        at, bind, ds = find(exe, obj, have)
        if at is None:
            if bind:
                differ.append((f, bind[0]))
            continue
        mine = names_of(obj, code_seg(obj), at, ds, bind)
        clash = [n for n, v in mine.items()
                 if names.get(n, v) != v or (have.get(v) not in (None, n))
                 or syms.address(n, exe.name) not in (None, v)]
        taken = {v: n for n, v in names.items()}
        clash += [n for n, v in mine.items() if taken.get(v, n) != n]
        if clash:
            differ.append((f, (0, f'its names clash with other files\': {", ".join(sorted(clash)[:5])}')))
            continue
        names.update(mine)
        shared[f] = at
        print(f'{f}: at 0x{at:05X}' + (f', data at ds:0x{ds:04X}' if ds is not None else ''))
    for f, (o, m) in differ:
        print(f'{f} differs: +0x{o:X}: {m}')
    print(f'{len(shared)} files shared, {len(differ)} with a place that differs, '
          f'{len(names)} names bound')
    if a.apply and shared:
        for n, (kind, v) in names.items():
            if syms.address(n, exe.name) is None:
                syms.set(n, exe.name, kind, v)
            own = re.fullmatch(rf'(FUN|g)_{PREFIX[src.name]}([0-9A-F]+)', n)
            if own and syms.address(n, src.name) is None:     # a placeholder name of --from's
                syms.set(n, src.name, 'code' if own.group(1) == 'FUN' else 'ds', int(own.group(2), 16))
        syms.save()
        for f in shared:
            man.data[exe.name][f] = []
            for n in man.names(src.name, f):
                man.add(exe.name, f, n, syms)
        man.save()
        print('written to matches.json and symbols.json')
        for path, want in place(a.version):
            print(f'moved {os.path.relpath(path, a.version)} to {os.path.relpath(want, a.version)}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
