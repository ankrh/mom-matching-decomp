"""Relinks a version's executables from its source with Borland C++ 3.1's TLINK, as its MAKEFILE
does, and compares each with the game's, byte for byte: --exe's, else every one that a link
response file builds.

    link.py [DIR] [--exe EXE] [--out PATH]

Every .C and .ASM file of DIR is built as `match.py verify` builds it, and TLINK links the
executable with the MAKEFILE's LFLAGS and its link response file (src/WIZARDS.LNK), on the DOS
date the MAKEFILE sets for it. The result is written to --out, which takes --exe (default:
build/<EXE> in a scratch directory, kept only with --out, with TLINK's map beside it), and its
differences with the game's are listed by region: the MZ header, the relocation table, the load
module's segments and the overlays.
"""
import argparse
import os
import shutil
import struct
import subprocess
import sys

_here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, _here)
from version import VERSION, Manifest, source_files  # noqa: E402
from match import (DOSBOX_CPU, Exe, compile_candidate, game_exe, scratch,  # noqa: E402
                       setting)

def build(version, root, cfg):
    """Build the version's objects in root/build; returns their directory."""
    src = os.path.join(root, 'src')
    os.makedirs(src)
    for path in source_files(version).values():
        shutil.copy(path, src)
    built, err = compile_candidate(cfg, root)
    if err:
        raise SystemExit('the source does not build:\n' + err[:2000])
    return os.path.join(root, 'build')


def link(objdir, name, rsp, opts, cfg, date):
    """Run TLINK with options opts and the link response file rsp to write name, on DOS date
    (month, day, year) if given; returns (path of the EXE or None, TLINK's messages). TLINK runs
    in the src folder beside objdir, as MAKE does, so that rsp finds the objects in ..\\build."""
    root = os.path.dirname(objdir)
    here = os.path.join(root, 'src')
    shutil.copy(rsp, os.path.join(here, 'LINK.RSP'))
    day = f'DATE {date[0]:02}/{date[1]:02}/{date[2]}\n' if date else ''
    open(os.path.join(here, 'LINK.BAT'), 'w', newline='\r\n').write(
        f'@echo off\n{day}C:\\BIN\\TLINK {opts} @LINK.RSP > LINK.OUT\n')
    for f in (os.path.join(objdir, name), os.path.join(here, 'LINK.OUT')):
        if os.path.exists(f):
            os.remove(f)
    cmd = [setting('dosbox', cfg), '-silent', '-fastlaunch', '-nogui', '-nomenu', '-defaultconf',
           '-set', 'dosbox memsize=16', '-set', 'sdl output=surface', *DOSBOX_CPU,
           '-c', f'mount c "{setting("borland", cfg)}"', '-c', f'mount d "{root}"',
           '-c', 'd:', '-c', 'cd src', '-c', 'call LINK.BAT', '-c', 'exit']
    subprocess.run(cmd, cwd=objdir, capture_output=True, timeout=600)
    out = os.path.join(here, 'LINK.OUT')
    msgs = open(out, encoding='latin1').read() if os.path.exists(out) else ''
    exe = os.path.join(objdir, name)
    return (exe if os.path.exists(exe) else None), msgs


MZ = ['signature', 'last page bytes', 'pages', 'relocations', 'header paragraphs',
      'min alloc', 'max alloc', 'ss', 'sp', 'checksum', 'ip', 'cs', 'relocation table',
      'overlay number']


def regions(game):
    """[(start, end, name)] of the game's file: header, relocations, load-module segments in
    order, the overlays' bodies, and the FBOV trailer."""
    d, ov = game.d, game.ov
    n, tab = struct.unpack_from('<HH', d, 0x06)[0], struct.unpack_from('<H', d, 0x18)[0]
    out = [(0, 0x1C, 'MZ header'), (0x1C, tab, 'header extra'),
           (tab, tab + 4 * n, 'relocation table'), (tab + 4 * n, ov.hdr, 'header pad')]
    if not ov.segnum:                       # no overlays: segments from the far calls' frames
        starts = sorted({s[1] for s in ov.segments(game.relocs)} | {game.ds}) + [len(d)]
        return out + [(a, b, f'load module seg at 0x{a:05X}') for a, b in zip(starts, starts[1:])
                      if b > a]
    starts = sorted({ov.stub_file(k) for k in range(ov.segnum)} | {game.ds})
    starts = [s for s in starts if s < ov.load_end] + [ov.load_end]
    out += [(a, b, f'load module seg at 0x{a:05X}') for a, b in zip(starts, starts[1:]) if b > a]
    bodies = sorted(ov.body(k) for k in range(ov.segnum) if ov.is_overlaid(k))
    out.append((ov.fbov, ov.area, 'FBOV'))
    prev = ov.area
    for b, sz in bodies:
        if b > prev:
            out.append((prev, b, 'overlay gap'))
        out.append((b, b + sz, f'overlay body 0x{b:05X}'))
        prev = b + sz
    if len(d) > prev:
        out.append((prev, len(d), 'overlay tail'))
    return out


def compare(game, path, limit):
    new = open(path, 'rb').read()
    d = game.d
    if new == d:
        print(f'{path}: identical to the game\'s {game.name} ({len(d)} bytes)')
        return 0
    print(f'{path}: {len(new)} bytes, the game\'s {len(d)}')
    a, b = struct.unpack_from('<14H', d, 0), struct.unpack_from('<14H', new, 0)
    for name, x, y in zip(MZ, a, b):
        if x != y:
            print(f'  MZ {name}: game 0x{x:X}, relinked 0x{y:X}')
    shown = 0
    for lo, hi, name in regions(game):
        diff = [o for o in range(lo, min(hi, len(new))) if new[o] != d[o]]
        if hi > len(new):
            diff.append(len(new))
        if diff and shown < limit:
            shown += 1
            print(f'  {name} 0x{lo:05X}..0x{hi:05X}: {len(diff)} bytes differ, first at '
                  f'0x{diff[0]:05X}: game {d[diff[0]:diff[0] + 12].hex(" ")} | relinked '
                  f'{new[diff[0]:diff[0] + 12].hex(" ")}')
    return 1


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('version', nargs='?', default=VERSION)
    ap.add_argument('--exe')
    ap.add_argument('--out')
    ap.add_argument('--all-messages', action='store_true')
    ap.add_argument('--regions', type=int, default=40, help='most differing regions to list')
    a = ap.parse_args()
    if a.out and not a.exe:
        ap.error('--out takes --exe')
    exes = [a.exe] if a.exe else Manifest(a.version).exes()
    return max(link_one(a, e) for e in exes)


def link_one(a, exe):
    """Relink exe and compare it with the game's: 0 when they are the same."""
    game = Exe(game_exe(exe))
    man = Manifest(a.version)
    cfg = {'bcc': man.bcc, 'tasm': man.tasm}
    with scratch('_link') as tmp:
        objdir = build(a.version, tmp, cfg)
        path, msgs = link(objdir, game.name, man.link_file(exe), man.macro('LFLAGS', BC='C:'), cfg,
                          man.dates.get(exe))
        msgs = '\n'.join(ln for ln in msgs.splitlines() if ln.strip() and 'Turbo Link' not in ln)
        if msgs:
            print(msgs if a.all_messages else msgs[:3000])
        if not path:
            print('TLINK wrote no executable')
            return 1
        if a.out:
            shutil.copy(path, a.out)
            if os.path.exists(path[:-4] + '.MAP'):
                shutil.copy(path[:-4] + '.MAP', os.path.splitext(a.out)[0] + '.MAP')
        return compare(game, path, a.regions)


if __name__ == '__main__':
    sys.exit(main())
