"""Instrument: maps each byte that a later release of the game changes in its executables to the
routine of the version's source it falls in, with that routine's BUG: and LATENT BUG: notes; read
by agents marking where later releases fix the source's bugs.

    fixes_dos.py LATER [--patches ZIP|DIR] [--version DIR] [--base DIR] [--bugs] [--json FILE]
    fixes_dos.py LATER --routine NAME [--exe EXE] [--version DIR] [--base DIR]

LATER is the later release's game folder, BASE the version's own (the toolchain's game folder by
default); each executable of project.json found in both is compared.

--patches gives a set of patch files, as the Community Patch ships them (Patches/Patches.zip, or
the folder it unpacks to): text files, each a title in `;` comment lines and then the changes as
lines of three hex numbers, a file offset in the version's executable, the byte there before and
the byte after. A file's name says its executable (W for WIZARDS.EXE, M for MAGIC.EXE; one with
neither goes to the executable whose bytes its old bytes match best) and its kind (the letters
after its number: FIX, AI, DIPL, FEAT, REV and others). A file in a folder named OBSOLETE, or
whose comment says it is obsolete, is `obsolete`; one in a folder named Optional is `optional`;
the rest are `live`. Each patch file is listed with its title, the routines its offsets fall in
and how many of its changes LATER holds: `in` (LATER has the new byte), `out` (LATER has the old
byte) and the rest, overwritten since. Patches change one another's bytes, so the old byte of a
change need not be the version's.

Then the bytes LATER changes that no live patch file names, run by run (bytes a few apart join
one run), each with its routine: the release's own changes. Where an overlaid segment's body has
another length in LATER, that body (to the next body, or the file's end) is aligned with the
version's by difflib, and inserted bytes count at the version's offset they follow; elsewhere
offsets are the same in both files.

A byte's place is the routine it falls in (from its address in symbols.json to the next routine
or its segment's end), else the global at or before it in DGROUP, the MZ header, an overlay
stub, or a segment's bytes outside its routines; --json gives the file offsets in each. --bugs prints only the patches and runs whose
routines have notes, and prints the notes under them. --json writes everything, notes included.

--routine prints one routine's instructions in the version and in LATER where they differ, as a
diff of the two listings (each decoded straight through from the routine's start, so the bytes of
a jump table decode as instructions), with offsets from the routine's start and the routine's
notes; --exe picks the executable when several hold it.
"""
import argparse
import difflib
import io
import json
import os
import re
import sys
import zipfile
from bisect import bisect_right

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from match_dos import Exe, setting  # noqa: E402
from overview_dos import gather  # noqa: E402
from version_dos import EXES, VERSION, Symbols  # noqa: E402

GAP = 4                                      # changed bytes at most this far apart are one run
KIND = re.compile(r'^[A-Z]*\d+([A-Z]+)$')


class Places:
    """Where each file offset of one executable of the version lies."""

    def __init__(self, path, exe, syms):
        self.x = x = Exe(path)
        code = sorted((a[1], n) for n, w in syms.names.items() if exe in w
                      for a in [syms.address(n, exe)] if a[0] == 'code')
        data = sorted((a[1], n) for n, w in syms.names.items() if exe in w
                      for a in [syms.address(n, exe)] if a[0] == 'ds')
        self.code, self.code_at = [n for _, n in code], [a for a, _ in code]
        self.data, self.data_at = [n for _, n in data], [a for a, _ in data]
        self.stubs = [(x.ov.stub_file(k), x.ov.stub_file(k) + 0x20 + 5 * len(x.ov.thunks(k)))
                      for k in range(getattr(x.ov, 'segnum', 0)) if x.ov.is_overlaid(k)]
        self.extent = {}                     # routine: (start, end)
        for k, (a, n) in enumerate(code):
            seg = self.segment(a)
            end = code[k + 1][0] if k + 1 < len(code) else a + 1
            if seg:
                end = min(end, seg[3]) if end > a else seg[3]
            self.extent[n] = (a, end)

    def segment(self, at):
        for s in self.x.segs:
            if s[2] <= at < s[3]:
                return s
        return None

    def place(self, at):
        """The routine at file offset at, else a description of where it lies."""
        x = self.x
        if at < x.ov.hdr:
            return '(MZ header)'
        seg = self.segment(at)
        if seg:
            k = bisect_right(self.code_at, at) - 1
            if k >= 0:
                n = self.code[k]
                if self.extent[n][0] <= at < self.extent[n][1]:
                    return n
            return f'(segment {seg[0]} at 0x{seg[2]:X}, outside its routines)'
        if any(s <= at < e for s, e in self.stubs):
            return '(overlay stub)'
        if x.ds <= at < x.ov.load_end:
            off = at - x.ds
            k = bisect_right(self.data_at, off) - 1
            return f'(data at or after {self.data[k]})' if k >= 0 else f'(data ds:0x{off:04X})'
        return '(elsewhere)'


def read_patches(src):
    """[(folder, name, status, text)] of the patch files of a zip or folder."""
    out = []
    if os.path.isdir(src):
        for root, _dirs, files in os.walk(src):
            for f in files:
                if f.upper().endswith('.TXT'):
                    rel = os.path.relpath(os.path.join(root, f), src).replace('\\', '/')
                    out.append((rel, open(os.path.join(root, f), 'rb').read()))
    else:
        z = zipfile.ZipFile(src)
        out = [(n, z.read(n)) for n in z.namelist() if n.upper().endswith('.TXT')]
    patches = []
    for rel, raw in sorted(out):
        parts = rel.split('/')
        text = raw.decode('latin1')
        status = 'obsolete' if any(p.upper() == 'OBSOLETE' for p in parts[:-1]) or \
            re.search(r'^;.*\bpatch is now obsolete', text, re.I | re.M) else \
            'optional' if any(p.upper() == 'OPTIONAL' for p in parts[:-1]) else 'live'
        patches.append(('/'.join(parts[:-1]), os.path.splitext(parts[-1])[0].upper(), status, text))
    return patches


def parse(text):
    """(title, [(offset, old, new)]) of a patch file's text."""
    title, nums = '', []
    for ln in text.splitlines():
        s = ln.strip()
        if s.startswith(';'):
            t = s.lstrip(';').strip()
            if not title and t and not set(t) <= set('-=*_ '):
                title = t
            continue
        s = s.split(';')[0].strip()
        if re.fullmatch(r'[0-9A-Fa-f]+', s):
            nums.append(int(s, 16))
    return title, [tuple(nums[i:i + 3]) for i in range(0, len(nums) - 2, 3)]


def exe_of(name, changes, base):
    """The executable a patch file changes: by its name, else by its old bytes."""
    stem = re.sub(r'\d.*', '', name)
    for letter, exe in (('W', 'WIZARDS.EXE'), ('M', 'MAGIC.EXE')):
        if letter in stem and exe in base:
            return exe
    score = {e: sum(1 for a, o, _n in changes if a < len(b) and b[a] == o) for e, b in base.items()}
    return max(score, key=score.get) if score and max(score.values()) else None


def alignment(old, new, xo, xn):
    """[(old start, old end, new start, new end)] of matching spans: whole regions where their
    lengths agree, difflib's blocks inside each overlaid body whose length differs."""
    ov_o, ov_n = xo.ov, xn.ov
    cuts_o, cuts_n = [0], [0]
    if getattr(ov_o, 'segnum', 0) and getattr(ov_n, 'segnum', 0) == ov_o.segnum:
        for k in range(ov_o.segnum):
            if ov_o.is_overlaid(k):
                cuts_o.append(ov_o.body(k)[0])
                cuts_n.append(ov_n.body(k)[0])
    cuts_o = sorted(set(cuts_o)) + [len(old)]
    cuts_n = sorted(set(cuts_n)) + [len(new)]
    if len(cuts_o) != len(cuts_n):
        cuts_o, cuts_n = [0, len(old)], [0, len(new)]
    spans = []
    for (a, b), (c, d) in zip(zip(cuts_o, cuts_o[1:]), zip(cuts_n, cuts_n[1:])):
        if b - a == d - c:
            spans.append((a, b, c, d))
        else:
            sm = difflib.SequenceMatcher(None, old[a:b], new[c:d], autojunk=False)
            for i, j, n in sm.get_matching_blocks():
                if n:
                    spans.append((a + i, a + i + n, c + j, c + j + n))
    return spans


def changes(old, new, spans):
    """{old offset: new bytes} of what new changes: inside spans byte by byte, between them the
    old bytes replaced (or, for an insertion, the old offset it follows)."""
    out = {}
    prev_o, prev_n = 0, 0
    for a, b, c, d in spans + [(len(old), len(old), len(new), len(new))]:
        if a > prev_o or c > prev_n:            # old[prev_o:a] became new[prev_n:c]
            if a > prev_o:
                for i in range(prev_o, a):
                    out[i] = b''
                out[prev_o] = new[prev_n:c]
            else:
                at = max(prev_o - 1, 0)
                out[at] = out.get(at, b'') + new[prev_n:c]
        if old[a:b] != new[c:d]:
            for i in range(b - a):
                if old[a + i] != new[c + i]:
                    out[a + i] = new[c + i:c + i + 1]
        prev_o, prev_n = b, d
    return out


def mapper(spans):
    """A function from an old offset to the new one, or None where the old byte is gone."""
    starts = [s[0] for s in spans]

    def f(at):
        k = bisect_right(starts, at) - 1
        if k >= 0 and spans[k][0] <= at < spans[k][1]:
            return spans[k][2] + at - spans[k][0]
        return None
    return f


def listing(code):
    """[(offset, text)] of code decoded straight through."""
    from capstone import CS_ARCH_X86, CS_MODE_16, Cs
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    out, at = [], 0
    while at < len(code):
        ins = next(md.disasm(code[at:at + 16], at), None)
        if ins is None:
            out.append((at, f'db 0x{code[at]:02x}'))
            at += 1
            continue
        out.append((at, f'{ins.mnemonic} {ins.op_str}'.strip()))
        at += ins.size
    return out


def show_routine(name, e, places, old, new, to_new, notes, context=3):
    a, b = places.extent[name]
    na = to_new(a)
    nb = to_new(b - 1)
    if na is None:
        na = a
    nb = na + (b - a) if nb is None else nb + 1
    lo, ln = listing(old[a:b]), listing(new[na:nb])
    print(f'{name} ({e}): 0x{a:X}..0x{b:X} in the version, 0x{na:X}..0x{nb:X} in LATER')
    for kind, t in notes.get(name, []):
        print(f'  {kind}: {t}')
    sm = difflib.SequenceMatcher(None, [t for _, t in lo], [t for _, t in ln], autojunk=False)
    for group in sm.get_grouped_opcodes(context):
        print('@@')
        for op, i1, i2, j1, j2 in group:
            if op == 'equal':
                for o, t in lo[i1:i2]:
                    print(f'  {o:04X}        {t}')
                continue
            for o, t in lo[i1:i2]:
                print(f'- {o:04X}        {t}')
            for o, t in ln[j1:j2]:
                print(f'+       {o:04X}  {t}')


def runs(offsets):
    out = []
    for a in sorted(offsets):
        if out and a - out[-1][1] <= GAP:
            out[-1][1] = a + 1
        else:
            out.append([a, a + 1])
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('later')
    ap.add_argument('--patches')
    ap.add_argument('--version', default=VERSION)
    ap.add_argument('--base')
    ap.add_argument('--bugs', action='store_true')
    ap.add_argument('--json')
    ap.add_argument('--routine')
    ap.add_argument('--exe')
    args = ap.parse_args()
    base_dir = args.base or setting('game')
    syms = Symbols(os.path.join(args.version, 'symbols.json'))
    files, homes, routines, info, heads, marks, _ = gather(args.version)
    notes = {}                              # routine: [(latent, text)]
    for f, ms in marks.items():
        for r, latent, text in ms:
            if r:
                notes.setdefault(r, []).append(('LATENT BUG' if latent else 'BUG', text))
    exes = [e for e in EXES if os.path.exists(os.path.join(base_dir, e))
            and os.path.exists(os.path.join(args.later, e))]
    base = {e: open(os.path.join(base_dir, e), 'rb').read() for e in exes}
    later = {e: open(os.path.join(args.later, e), 'rb').read() for e in exes}
    places = {e: Places(os.path.join(base_dir, e), e, syms) for e in exes}
    xl = {e: Exe(os.path.join(args.later, e)) for e in exes}
    spans = {e: alignment(base[e], later[e], places[e].x, xl[e]) for e in exes}
    to_later = {e: mapper(spans[e]) for e in exes}

    if args.routine:
        held = [e for e in exes if args.routine in places[e].extent and e == (args.exe or e).upper()]
        if not held:
            raise SystemExit(f'{args.routine}: in none of the executables compared')
        e = held[0]
        show_routine(args.routine, e, places[e], base[e], later[e], to_later[e], notes)
        return

    def where(e, offs):
        """{place: [the file offsets of offs there]}"""
        out = {}
        for a in sorted(set(offs)):
            out.setdefault(places[e].place(a), []).append(a)
        return out

    out = {'patches': [], 'own': {}}
    covered = {e: set() for e in exes}
    for folder, name, status, text in read_patches(args.patches) if args.patches else []:
        title, ch = parse(text)
        e = exe_of(name, ch, base)
        if not ch or e is None:
            continue
        held = {'in': 0, 'out': 0, 'other': 0}
        for a, o, n in ch:
            t = to_later[e](a)
            v = later[e][t] if t is not None else None
            held['in' if v == n else 'out' if v == o else 'other'] += 1
        if status == 'live':
            covered[e] |= {a for a, _o, _n in ch}
        m = KIND.match(name)
        out['patches'].append({'exe': e, 'folder': folder, 'name': name, 'status': status,
                               'kind': m.group(1) if m else '', 'title': title, 'held': held,
                               'places': where(e, (a for a, _o, _n in ch))})
    for e in exes:
        diff = changes(base[e], later[e], spans[e])
        own = []
        for a, b in runs(set(diff) - covered[e]):
            ps = where(e, range(a, b))
            own.append({'start': a, 'end': b, 'places': ps,
                        'new': b''.join(diff.get(i, b'') for i in range(a, b)).hex()})
        out['own'][e] = own
    out['notes'] = {r: notes[r] for r in sorted(notes)}

    def show_places(ps):
        for p, k in sorted(((p, len(v)) for p, v in ps.items()), key=lambda kv: -kv[1]):
            if args.bugs and p not in notes:
                continue
            print(f'    {p} ({homes[p][0]})  {k} bytes' if p in homes else f'    {p}  {k} bytes')
            if args.bugs:
                for kind, t in notes[p]:
                    print(f'      {kind}: {t}')

    for p in out['patches']:
        if args.bugs and not any(q in notes for q in p['places']):
            continue
        h = p['held']
        print(f"{p['exe']} {p['folder']}/{p['name']} [{p['status']}] in {h['in']} out {h['out']} "
              f"other {h['other']}: {p['title']}")
        show_places(p['places'])
    for e in exes:
        for r in out['own'][e]:
            if args.bugs and not any(q in notes for q in r['places']):
                continue
            print(f"{e} own 0x{r['start']:X}..0x{r['end']:X} ({r['end'] - r['start']} bytes)")
            show_places(r['places'])
    if args.json:
        with open(args.json, 'w', encoding='utf-8') as f:
            json.dump(out, f, indent=1)


if __name__ == '__main__':
    sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding='utf-8', errors='replace')
    main()
