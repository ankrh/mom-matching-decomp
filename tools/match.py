"""Instrument: compiles a candidate C reconstruction with Borland C++ 3.1 (run in DOSBox-X) and
compares one routine's code with a DOS executable's (WIZARDS.EXE, MAGIC.EXE or ITEMMAKE.EXE); read
by agents doing matching reconstruction of the DOS builds.

    match.py [--config match.json] [--show NAME]
                                                 build src/ and check (the default in a task dir)
    match.py [--config match.json] --data OFFSET [LENGTH]
                                                 print the executable's data at ds:OFFSET
    match.py listing EXE OFFSET [--length N] [--symbols FILE] [--out FILE]
                                                 print the routine at a file offset, symbolized
    match.py obj FILE.OBJ                    dump an object's segments, publics, externs, fixups
    match.py init DIR EXE OFFSET ROUTINE [--symbols FILE] [--bcc OPTS]
                                                 make a task directory
    match.py verify [DIR [EXE]]              re-check every routine of DIR (default: the
                                                 version), its place in its segment, and each
                                                 file's initialized data and code length, in
                                                 every executable a link file builds (or in EXE
                                                 alone), and each file's folder (version)

An executable is given as a path, or as a name in the toolchain's game folder (game_exe). A
verified directory holds its source (a version's tree, or flat) with its MAKEFILE and link files,
and symbols.json (version): for each executable, the files its link file names, and in each the
routines it defines that symbols.json gives an address there. Only those files are checked
against that executable. A task
directory whose src/ is such a directory is checked the same way (check_tree), its target
routine first and in full; --show NAME shows one matched routine in full.

Builds are incremental: an object is kept in the object cache (<env_prefix>_OBJCACHE,
else <env_prefix>-objcache in the temporary directory) by the SHA-256 of its source, the headers and the
options, and what depends only on the executable (segment spans, routine extents) is kept there
too. Files not in the cache build in parallel DOSBox-X instances running at full speed.

The executable has no symbol table, so names come from the candidate: a routine matches when its
code in the candidate object and the executable's bytes from OFFSET agree byte for byte, except in
the fields the object leaves to the linker (its fixups) and in near calls and jumps that leave the
routine. Each such field binds what the candidate names there (an extern, a segment or group, or a
routine of the object, plus the fixup's addend) to what the executable holds there: a far or near
call's target as a file offset, a data offset, a segment word. A name must bind to one value
throughout and two names may not bind one value. Where the symbols file names a value, the
candidate must use that name, and a name the symbols file gives a value must bind that value;
a C name bound to an address the symbols do not name must be FUN_<file offset> or g_<ds offset>,
and no name may bind an address inside another global that GLOBALS.H declares (its extent is BCC's
sizeof of it, one element of an array declared with []): such an address is that global's field.
The version check also reports each global GLOBALS.H declares inside another (INSIDE), and compares
the bytes of each .ASM segment outside its matched routines, its data and labels (GAP MISMATCH).
The compared length is the candidate routine's (it runs to the next public in its segment, or the
segment's end, so a jump table after the code is compared too), and must cover the executable
routine's reachable code.

A routine that uses its file's initialized data (_DATA) binds where that data starts; the data
then matches when its bytes agree with the executable's from there (ds:0 is the DGROUP paragraph
the startup code loads), except pointers in it, which must point where the executable's do when
they point into that data or at a named global (pointers to code are not checked), and when each
public g_XXXX in it lies at ds:XXXX. verify also requires the routines of one file to agree on
where its data starts.

verify also checks each file against its code segment, the one its matched routines lie in, or
that its name gives where it is named for one (S07240.C: the segment at file offset 0x7240), as
the inventory finds it: each listed routine must lie as
far into the file's code as its target into the segment, and the file's code must be as long as
the segment. With every routine of a file matched, that compares the whole segment.

TLINK rewrites a far call into its own segment as `nop; push cs; call near`; a candidate far call
there is compared with the target of that near call.

match.json keys: exe (WIZARDS.EXE), target (file offset of the routine's entry, "0x..."), routine
(the candidate's public name, e.g. _FUN_0FFA8), file (in a whole version, the source file that
defines it; without it, every object defining it), src (directory of .C and .H files, 8.3 names), build
(output directory), bcc (BCC options, e.g. "-mm -O"), symbols (optional JSON file: {"0xFFA8":
"FUN_0FFA8", "ds:0x7846": "g_7846"}, code by file offset and data by DS offset; a C name's leading
underscore is not part of it), borland (the BORLANDC directory) and dosbox (dosbox-x.exe), which
default to the toolchain's (setting()).
"""
import argparse
import bisect
import contextlib
import functools
import difflib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time

_here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, _here)
from overlays import Overlays, Resident  # noqa: E402
from version import (symbols_path, ENV, EXE_OF, VERSION, HEADER, NAME_PREFIX, PREFIX, Manifest, Symbols,  # noqa: E402
                         exe_name, make_problems, misplaced, source_files, version_path)

NAME83 = re.compile(r'^[A-Za-z0-9_$~!#%&\-{}@^]{1,8}\.(c|h|asm|inc|mac|C|H|ASM|INC|MAC)$')
TASM_OPTS = '/ml'                   # case-sensitive names, as BCC's publics are

# The toolchain, which tools/setup_toolchain.py sets up: each path comes from a task's match.json,
# else the environment variable PATHS names, else the repository's untracked toolchain.json.
PATHS = {k: f'{ENV}_{k.upper()}' for k in ('borland', 'dosbox', 'game')}
SETTINGS = os.path.join(_here, 'toolchain.json')    # beside this file: tools/'s, or a task directory's
# SHA-256 of the Borland C++ 3.1 files the tools use, by path in its BORLANDC directory: those a
# build runs or includes, checked before a build, and the libraries libmatch.py reads.
BUILD_FILES = {
    'BIN/BCC.EXE': '87c6dfbad817eeca31c069043f08063f7122663e51932ad089e6d1c563450d3b',
    'BIN/DPMI16BI.OVL': 'ab194635a1b7dce76a5da94322dee0e4764e44c2695e95b8f78dd5add8871de2',
    'BIN/DPMILOAD.EXE': '3532fa13f0bfae5b7942d4e969e009986993fcf694721ddc7efc320bf8c81fe6',
    'BIN/DPMIMEM.DLL': '49cb706f2207f546e6f9c0a1a83885476b265edc5d64fbc3599e2997cec4c4d3',
    'BIN/TASM.EXE': '80534cd6a1e2c2b4376ae3f21954c6dbfa77a6998d5e0bf8b8bee6153f3174ea',
    'INCLUDE/DOS.H': '62da21330e10b095897056e85c13d7d026da4006488e282752f018556ea5ed86',
    'INCLUDE/_DEFS.H': '650a4264602e05373f4a89be0b0e3385ee029cd54c39090ab1d3a34b71735db9',
}
LIBRARY_FILES = {
    'LIB/C0M.OBJ': '54e9630201745b88a0f2d22c3ba18743b54f351974b7bd67f2a0902ed1f7b480',
    'LIB/CM.LIB': '8b658567c42c70e09543bd181ce4fff698d59d024b13e9e593c7003e08508e80',
    'LIB/MATHM.LIB': 'beb50a63ff976cb95f7f5482cceb6b3ba5827d909327a176d9c305462f1a32e5',
    'LIB/EMU.LIB': 'd5c8b31685c30fb351d23da2d3b22f6c7036e97889858bf86df9433385104ecc',
    'LIB/FP87.LIB': 'b370a39f7b30fe5a19cb8c188ff76312f64473c01c3d09ea9a8fc5ebe2f58cb3',
    'LIB/OVERLAY.LIB': '3504bd256c5564c52d73ea3b4b08ddbe113a016d7fcfbf2f186dcd83f7fc9b24',
    'LIB/GRAPHICS.LIB': 'bbef799192dda112532ba5297d6132fd581488cff33c1f4a3eb0b4f2296aa685',
}
_checked = set()


def setting(key, cfg=None):
    """The toolchain path `key` (a key of PATHS) names."""
    if cfg and cfg.get(key):
        return cfg[key]
    if os.environ.get(PATHS[key]):
        return os.environ[PATHS[key]]
    for path in (SETTINGS,):
        if os.path.exists(path):
            value = json.load(open(path, encoding='utf-8')).get(key)
            if value:
                return value
    raise SystemExit(f'No {key} path: set {PATHS[key]}, or run python tools/setup_toolchain.py setup')


def game_exe(name):
    """An executable's path: name as it is when it has a folder, else that file of the game's
    folder."""
    if not name:
        raise SystemExit(f'which executable? ({", ".join(PREFIX)})')
    return name if os.path.dirname(name) else os.path.join(setting('game'), name)


def toolchain():
    """The build paths for a task directory's match.json, which is outside the repository."""
    return {'borland': setting('borland'), 'dosbox': setting('dosbox')}


def sha256(path):
    import hashlib
    with open(path, 'rb') as f:
        return hashlib.sha256(f.read()).hexdigest()


def file_problems(root, files):
    """The files of {path under root: SHA-256} that are missing or differ, as lines."""
    out = []
    for rel, want in files.items():
        path = os.path.join(root, *rel.split('/'))
        if not os.path.exists(path):
            out.append(f'{path}: missing')
        elif sha256(path) != want:
            out.append(f'{path}: not the expected file (its SHA-256 differs)')
    return out


# ---------------------------------------------------------------------------------------------
# OMF object files (16-bit records, as BCC 3.1 writes them)

class Obj:
    """One OMF object: segments with their bytes, publics, externs and fixups."""

    def __init__(self, path, data=None):
        self.lnames, self.segs, self.grps, self.exts, self.pubs, self.fixups = [None], [None], [None], [None], [], []
        d = data if data is not None else open(path, 'rb').read()
        p, last = 0, None          # last: (seg index, offset) of the latest LEDATA
        threads = {False: {}, True: {}}   # frame?, number -> (method, index)
        while p < len(d):
            typ, ln = d[p], struct.unpack_from('<H', d, p + 1)[0]
            body, p = d[p + 3:p + 2 + ln], p + 3 + ln     # body excludes the checksum
            if typ in (0x91, 0x99, 0x9D, 0xA1, 0xA3, 0xB5, 0xB7):
                raise ValueError(f'{path}: 32-bit OMF record 0x{typ:02X} not handled')
            if typ == 0x96:                                # LNAMES
                q = 0
                while q < len(body):
                    n = body[q]
                    self.lnames.append(body[q + 1:q + 1 + n].decode('latin1'))
                    q += 1 + n
            elif typ == 0x98:                              # SEGDEF
                acbp, q = body[0], 1
                if acbp >> 5 == 0:
                    q += 3
                length = struct.unpack_from('<H', body, q)[0]
                if acbp & 2:
                    length = 0x10000
                name, q = self._index(body, q + 2)
                cls, q = self._index(body, q)
                self.segs.append({'name': self.lnames[name], 'class': self.lnames[cls],
                                  'data': bytearray(length), 'align': acbp >> 5})
            elif typ == 0x9A:                              # GRPDEF
                name, q = self._index(body, 0)
                members = []
                while q < len(body):
                    s, q = self._index(body, q + 1)
                    members.append(s)
                self.grps.append({'name': self.lnames[name], 'segs': members})
            elif typ in (0x8C, 0xB4):                      # EXTDEF, LEXTDEF
                q = 0
                while q < len(body):
                    n = body[q]
                    self.exts.append(body[q + 1:q + 1 + n].decode('latin1'))
                    _t, q = self._index(body, q + 1 + n)
            elif typ == 0xB0:                              # COMDEF
                q = 0
                while q < len(body):
                    n = body[q]
                    self.exts.append(body[q + 1:q + 1 + n].decode('latin1'))
                    _t, q = self._index(body, q + 1 + n)
                    kind, q = body[q], q + 1
                    for _ in range(2 if kind == 0x61 else 1):
                        q += self._comlen(body, q)
            elif typ in (0x90, 0xB6):                      # PUBDEF, LPUBDEF
                _g, q = self._index(body, 0)
                s, q = self._index(body, q)
                if s == 0:
                    q += 2
                while q < len(body):
                    n = body[q]
                    name = body[q + 1:q + 1 + n].decode('latin1')
                    off = struct.unpack_from('<H', body, q + 1 + n)[0]
                    _t, q = self._index(body, q + 3 + n)
                    self.pubs.append((name, s, off, typ == 0xB6))
            elif typ == 0xA0:                              # LEDATA
                s, q = self._index(body, 0)
                off = struct.unpack_from('<H', body, q)[0]
                chunk = body[q + 2:]
                self.segs[s]['data'][off:off + len(chunk)] = chunk
                last = (s, off)
            elif typ == 0xA2:                              # LIDATA
                s, q = self._index(body, 0)
                off = struct.unpack_from('<H', body, q)[0]
                chunk = bytearray()
                q += 2
                while q < len(body):
                    part, q = self._iterated(body, q)
                    chunk += part
                self.segs[s]['data'][off:off + len(chunk)] = chunk
                last = (s, off)
            elif typ == 0x9C:                              # FIXUPP
                q = 0
                while q < len(body):
                    b = body[q]
                    if not b & 0x80:                       # THREAD
                        frame, method, num = bool(b & 0x40), (b >> 2) & 7, b & 3
                        q += 1
                        idx = 0
                        if method < 3:
                            idx, q = self._index(body, q)
                        threads[frame][num] = (method, idx)
                        continue
                    locat = (b << 8) | body[q + 1]
                    m, loc, drec = bool(locat & 0x4000), (locat >> 10) & 0xF, locat & 0x3FF
                    fixdat, q = body[q + 2], q + 3
                    if fixdat & 0x80:
                        fmeth, fidx = threads[True][(fixdat >> 4) & 3]
                    else:
                        fmeth, fidx = (fixdat >> 4) & 7, 0
                        if fmeth < 3:
                            fidx, q = self._index(body, q)
                    if fixdat & 0x08:
                        tmeth, tidx = threads[False][fixdat & 3]
                        tmeth = (tmeth & 3) | (fixdat & 4)
                    else:
                        tmeth = fixdat & 7
                        tidx, q = self._index(body, q)
                    disp = 0
                    if not tmeth & 4:
                        disp, q = struct.unpack_from('<H', body, q)[0], q + 2
                    if last is None:
                        raise ValueError(f'{path}: FIXUPP before any LEDATA')
                    self.fixups.append({'seg': last[0], 'off': last[1] + drec, 'self_rel': not m,
                                        'loc': loc, 'frame': (fmeth, fidx),
                                        'target': (tmeth & 3, tidx), 'disp': disp})

    @staticmethod
    def _index(b, q):
        if b[q] & 0x80:
            return ((b[q] & 0x7F) << 8) | b[q + 1], q + 2
        return b[q], q + 1

    @classmethod
    def _iterated(cls, b, q):
        """One LIDATA data block, expanded, and the position after it."""
        repeat, blocks = struct.unpack_from('<HH', b, q)
        q += 4
        if blocks == 0:
            n = b[q]
            part, q = bytes(b[q + 1:q + 1 + n]), q + 1 + n
        else:
            part = bytearray()
            for _ in range(blocks):
                sub, q = cls._iterated(b, q)
                part += sub
        return bytes(part) * repeat, q

    @staticmethod
    def _comlen(b, q):
        return {0x81: 3, 0x84: 4, 0x88: 5}.get(b[q], 1)

    def ref_name(self, kind, idx):
        """What a fixup's target or frame names: an extern, a segment or a group."""
        if kind == 0:
            return 'seg:' + self.segs[idx]['name']
        if kind == 1:
            return 'grp:' + self.grps[idx]['name']
        if kind == 2:
            return self.exts[idx]
        return f'frame:{idx}'

    def frame_name(self, fx):
        meth, idx = fx['frame']
        if meth in (0, 1, 2):
            return self.ref_name(meth, idx)
        return {4: 'location', 5: 'target'}.get(meth, f'frame{meth}')

    def routine(self, name):
        """(segment index, start, end) of a public, up to the next public in its segment."""
        hits = [(s, o) for n, s, o, _l in self.pubs if n == name]
        if len(hits) != 1:
            return None
        s, start = hits[0]
        later = [o for _n, s2, o, _l in self.pubs if s2 == s and o > start]
        return s, start, min(later) if later else len(self.segs[s]['data'])

    def code_name(self, seg, off):
        """The public at a code offset, else segment+offset."""
        for n, s, o, _l in self.pubs:
            if s == seg and o == off:
                return n
        return f"seg:{self.segs[seg]['name']}+0x{off:X}"


FIELD_SIZE = {0: 1, 1: 2, 2: 2, 3: 4, 4: 1, 5: 2}


# ---------------------------------------------------------------------------------------------
# The executable

class Exe:
    def __init__(self, path):
        self.path = path
        self.name = exe_name(path)
        self._extents = self._stubs = None
        try:
            self.ov = Overlays(path)
        except ValueError:                  # no FBOV: an executable without overlays
            self.ov = Resident(path)
        self.d = self.ov.data
        d, hdr = self.d, self.ov.hdr
        n, tab = struct.unpack_from('<H', d, 0x06)[0], struct.unpack_from('<H', d, 0x18)[0]
        self.relocs = set()                 # file offsets of MZ-relocated segment words
        for k in range(n):
            o, s = struct.unpack_from('<HH', d, tab + 4 * k)
            self.relocs.add(hdr + s * 16 + o)
        ip, cs = struct.unpack_from('<HH', d, 0x14)    # C0M starts `mov dx, DGROUP`
        entry = hdr + cs * 16 + ip
        assert d[entry] == 0xBA and entry + 1 in self.relocs, 'no mov dx, DGROUP at the entry'
        self.ds = hdr + struct.unpack_from('<H', d, entry + 1)[0] * 16   # file offset of ds:0
        self.segs = self.ov.segments(self.relocs)  # (index, frame base, start, end, overlaid)
        self._starts = [s[2] for s in self.segs]

    def resident(self, at):
        return at < self.ov.load_end

    def near_target(self, routine, after, disp):
        """The file offset a near call or jump reaches: `after`, the file offset just past it,
        plus disp, wrapping within the 64K code segment of `routine`, as the CPU does."""
        base = self.segment_base(routine)
        return after + disp if base is None else base + ((after - base + disp) & 0xFFFF)

    def segment_base(self, at):
        """File offset of offset 0 of the code segment holding `at` (segments()), or of the
        segment whose frame `at` lies at or past before its body starts; else None."""
        k = bisect.bisect_right(self._starts, at) - 1
        if k >= 0 and at < self.segs[k][3]:
            return self.segs[k][1]
        if k + 1 < len(self.segs) and self.segs[k + 1][1] <= at:
            return self.segs[k + 1][1]
        return None

    def stub_target(self, t):
        """The overlaid routine that a resident far call or pointer to file offset t reaches,
        if t is a thunk of an overlay stub (TLINK points a resident reference to an overlaid
        routine there); else t."""
        if self._stubs is None:
            ov, self._stubs = self.ov, {}
            for k in range(ov.segnum):
                if ov.is_overlaid(k):
                    for o, _w in ov.thunks(k):
                        self._stubs[ov.stub_file(k) + o] = ov.resolve(k * 8, o)['target']
        return self._stubs.get(t, t)

    def own_routine(self, at, word):
        """The routine that `word`, an offset into the segment of code at `at`, names: in an
        overlay TLINK makes it the offset of the routine's thunk in the overlay's stub."""
        if self.resident(at):
            base = self.segment_base(at)
            return None if base is None else base + word
        ov = self.ov
        for k in range(ov.segnum):
            if ov.is_overlaid(k) and ov.body(k)[0] <= at < sum(ov.body(k)):
                return self.stub_target(ov.stub_file(k) + word)
        return None

    def far_target(self, at, field):
        """File offset a far pointer at `field` (off:seg) in code at `at` points to, or None."""
        off, seg = struct.unpack_from('<HH', self.d, field)
        if self.resident(at):
            if field + 2 not in self.relocs:
                return None
            return self.stub_target(self.ov.hdr + seg * 16 + off)
        r = self.ov.resolve(seg, off)
        return r.get('target')

    def extent(self, start, limit=0x8000):
        """End of the code reachable from `start`, following branches and jump tables."""
        if limit == 0x8000:
            if self._extents is None:
                self._extents = {}
            if start not in self._extents:
                self._extents[start] = self._extent(start, limit)
                self._extents_new = True
            return self._extents[start]
        return self._extent(start, limit)

    def keep_extents(self, starts):
        """The extents of the routines at starts (file offsets), from the object cache where an
        earlier run computed them; the cache gains the others."""
        path = derived('extents', self.path, [os.path.abspath(__file__), sys.modules[Overlays.__module__].__file__],
                       lambda: None, path_only=True)
        known = {}
        if os.path.exists(path):
            try:
                known = {int(k): v for k, v in json.load(open(path, encoding='utf-8')).items()}
            except ValueError:
                pass
        new = {a: self._extent(a, 0x8000) for a in set(starts) - set(known)}
        self._extents = {**known, **new, **(self._extents or {})}
        if new:
            path = os.path.join(object_cache({}), os.path.basename(path))
            tmp = f'{path}.{os.getpid()}.tmp'
            json.dump({str(k): v for k, v in self._extents.items()}, open(tmp, 'w', encoding='utf-8'))
            os.replace(tmp, path)

    def _extent(self, start, limit):
        from capstone import CS_ARCH_X86, CS_MODE_16, Cs
        md = Cs(CS_ARCH_X86, CS_MODE_16)
        decoded, todo, end = {}, [start], start
        segbase = self.segment_base(start)
        while todo:
            pc = todo.pop()
            while start <= pc < start + limit and pc not in decoded:
                ins = next(md.disasm(self.d[pc:pc + 16], 0), None)
                if ins is None:
                    break
                decoded[pc] = ins
                end = max(end, pc + ins.size)
                mn, b = ins.mnemonic, bytes(ins.bytes)
                if mn in ('ret', 'retf', 'iret'):
                    break
                if mn == 'jmp' and b[:2] == b'\x2E\xFF' and segbase is not None:
                    # the bound is a `cmp reg, imm` among the instructions just before, which an
                    # earlier pass may have decoded when a branch jumps straight to this one
                    recent = [decoded[a] for a in sorted(a for a in decoded if pc - 20 <= a < pc)]
                    n = next((int(r.op_str.split(',')[1], 0) for r in reversed(recent[-5:])
                              if r.mnemonic == 'cmp' and ',' in r.op_str
                              and re.fullmatch(r'\s*(0x[0-9a-f]+|\d+)', r.op_str.split(',')[1])), None)
                    disp = struct.unpack_from('<H', b, ins.size - 2)[0]
                    if n is not None and n < 256:
                        tab = segbase + disp
                        for k in range(n + 1):
                            todo.append(segbase + struct.unpack_from('<H', self.d, tab + 2 * k)[0])
                        if start <= tab < start + limit:
                            end = max(end, tab + 2 * (n + 1))
                    break
                t = branch_target(ins)
                if t is not None and mn != 'call':
                    todo.append(pc + t)
                if mn == 'jmp':
                    break
                pc += ins.size
        return end


def branch_target(ins):
    """A relative branch's or near call's target as an offset from the instruction's start."""
    b = bytes(ins.bytes)
    k = 0
    while k < len(b) - 1 and b[k] in (0x26, 0x2E, 0x36, 0x3E, 0x66, 0x67, 0xF2, 0xF3):
        k += 1
    op = b[k]
    if 0x70 <= op <= 0x7F or 0xE0 <= op <= 0xE3 or op == 0xEB:
        return len(b) + struct.unpack_from('<b', b, len(b) - 1)[0]
    if op in (0xE8, 0xE9) or (op == 0x0F and 0x80 <= b[k + 1] <= 0x8F):
        return len(b) + struct.unpack_from('<h', b, len(b) - 2)[0]
    return None


def load_symbols(path, exe):
    """{(kind, address): name} that a symbols.json (version) gives exe, an executable's name."""
    return Symbols(path).of(exe) if path else {}


# ---------------------------------------------------------------------------------------------
# Comparison

def candidate_fields(obj, seg, start, end, code_seg=True):
    """{routine offset: field} for every byte range the comparison binds instead of comparing."""
    from capstone import CS_ARCH_X86, CS_MODE_16, Cs
    code = bytes(obj.segs[seg]['data'][start:end])
    fields = {}
    for fx in obj.fixups:
        if fx['seg'] != seg or not start <= fx['off'] < end:
            continue
        size = FIELD_SIZE.get(fx['loc'])
        if size is None:
            raise ValueError(f"fixup location type {fx['loc']} not handled")
        o = fx['off'] - start
        stored = int.from_bytes(code[o:o + min(size, 2)], 'little') if fx['loc'] != 2 else 0
        tkind, tidx = fx['target']
        name = obj.ref_name(tkind, tidx)
        addend = (fx['disp'] + stored) & 0xFFFF
        if tkind == 0 and tidx == seg and fx['loc'] in (1, 3, 5):
            routine = obj.code_name(seg, addend)    # a routine of this object
            if not routine.startswith('seg:'):
                name, addend = routine, 0
        if fx['self_rel']:
            kind = 'near'
        elif tkind == 0 and tidx == seg and fx['loc'] in (1, 5) and name != obj.ref_name(tkind, tidx):
            kind = 'routine'                        # its offset, as a pointer's
        elif fx['loc'] == 3:
            kind = 'far'
        elif fx['loc'] == 2:
            kind = 'seg'
        else:
            kind = 'ofs/' + obj.frame_name(fx)
        fields[o] = {'size': size, 'kind': kind, 'name': name, 'addend': addend,
                     'text': f'{name}+0x{addend:X}' if addend else name}
    if not code_seg:
        return fields
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    for ins in md.disasm(code, start):
        o = ins.address - start
        if ins.bytes[0] in (0xE8, 0xE9) and ins.size == 3 and o + 1 not in fields:
            t = (ins.address + 3 + struct.unpack_from('<h', bytes(ins.bytes), 1)[0]) & 0xFFFF
            if not start <= t < end:
                name = obj.code_name(seg, t)
                fields[o + 1] = {'size': 2, 'kind': 'near', 'name': name, 'addend': 0, 'text': name}
    return fields


def compare(exe, obj, seg, start, end, target, symbols, tables=(), routine=True, names=True):
    """Problems (list of (routine offset, message)) and the bindings made. tables:
    table_extents(), for the rule that no name binds an address inside another global. With
    routine False the bytes are not a routine's (data in an assembly segment), so where the
    executable's code reaches is not checked. With names False, what a name binds is not checked
    against the symbols or AGENTS.md's names (share binds names an executable lacks)."""
    code = bytes(obj.segs[seg]['data'][start:end])
    n = len(code)
    tcode = exe.d[target:target + n]
    fields = candidate_fields(obj, seg, start, end)
    problems, bind, owner = [], {}, {}
    named = {name: value for value, name in symbols.items()}
    covered = set()
    for o, f in sorted(fields.items()):
        covered.update(range(o, o + f['size']))
        if f['kind'] == 'far':
            covered.add(o - 1)
    reach = exe.extent(target) if routine else target
    if reach - target > n:
        problems.append((n, f'the executable routine reaches +0x{reach - target:X}, past the '
                            f'candidate\'s end +0x{n:X}'))
    for o in range(n):
        if o not in covered and code[o] != tcode[o]:
            problems.append((o, f'byte {tcode[o]:02X} expected, candidate {code[o]:02X}'))
    for o in sorted(set(range(target, target + n)) & exe.relocs):
        if o - target not in covered:
            problems.append((o - target, 'the executable relocates a segment word here; the '
                                         'candidate has no fixup'))
    for o, f in sorted(fields.items()):
        at = target + o
        if f['kind'] == 'far':
            if code[o - 1] == 0x9A and tcode[o - 1] == 0x90 and tcode[o:o + 2] == b'\x0E\xE8':
                val = ('code', exe.near_target(target, at + 4, struct.unpack_from('<h', exe.d, at + 2)[0]))
            elif code[o - 1] == 0x9A and tcode[o - 1] != 0x9A:
                problems.append((o - 1, f'far call to {f["text"]}: the executable has '
                                        f'{tcode[o - 1]:02X} here'))
                continue
            else:
                t = exe.far_target(target, at)
                if t is None:
                    problems.append((o, f'far pointer {f["text"]}: the executable\'s does not resolve'))
                    continue
                val = ('code', t)
        elif f['kind'] == 'near':
            val = ('code', exe.near_target(target, at + 2, struct.unpack_from('<h', exe.d, at)[0]))
        elif f['kind'] == 'routine':
            t = exe.own_routine(target, struct.unpack_from('<H', exe.d, at)[0])
            if t is None:
                problems.append((o, f'offset of {f["text"]}: the executable\'s names no routine'))
                continue
            val = ('code', t)
        elif f['kind'] == 'seg':
            if exe.resident(target) and at not in exe.relocs:
                problems.append((o, f'segment of {f["text"]}: the executable has no relocation here'))
            val = ('seg', struct.unpack_from('<H', exe.d, at)[0])
        elif f['size'] == 1:
            val = ('byte', exe.d[at])
        else:
            word = struct.unpack_from('<H', exe.d, at)[0]
            dgroup = f['kind'] == 'ofs/grp:DGROUP' or f['name'].startswith('seg:_DATA') \
                or f['name'].startswith('seg:_BSS') or f['name'] == 'grp:DGROUP'
            val = ('ds' if dgroup else f['kind'], word)
        base = (val[0], (val[1] - f['addend']) & (0xFFFFF if val[0] == 'code' else 0xFFFF))
        key = (f['name'], f['kind'] if f['kind'] in ('seg',) else val[0])
        if key in bind and bind[key] != base:
            problems.append((o, f'{f["name"]} is bound to {fmt(bind[key])} and here to {fmt(base)}'))
            continue
        if base in owner and owner[base] != key and val[0] != 'byte':
            problems.append((o, f'{f["name"]} and {owner[base][0]} both bind {fmt(base)}'))
            continue
        bind[key], owner[base] = base, key
        if not names:
            continue
        known = symbols.get(base)
        if known is not None and f['name'].startswith('seg:') and \
                ('_' + known) in {pub[0] for pub in obj.pubs}:
            known = None                # its own data, which starts with a global it defines
        elif known is not None and f['name'] not in (known, '_' + known):
            problems.append((o, f'{f["name"]} binds {fmt(base)}, which the symbols name {known}'))
        elif known is None and base[0] in ('code', 'ds') and f['name'].startswith('_'):
            pre = PREFIX[exe.name]
            want = f'FUN_{pre}{base[1]:05X}' if base[0] == 'code' else f'g_{pre}{base[1]:04X}'
            other = re.fullmatch(r'(?:FUN_|g_)(' + NAME_PREFIX + ')[0-9A-F]+', f['name'].removeprefix('_'))
            if f['name'].removeprefix('_') != want and not (    # AGENTS.md: Names; named for an
                    other and other.group(1) not in ('', pre)):  # executable that also holds it
                problems.append((o, f'{f["name"]} binds {fmt(base)}, which is named {want} '
                                    f'(AGENTS.md: Names)'))
        if base[0] == 'ds' and f['name'].startswith('_'):
            t = inside(tables, base[1], f['name'].removeprefix('_'))
            if t:
                problems.append((o, f'{f["name"]} binds {fmt(base)}, which lies 0x{base[1] - t[0]:X} '
                                    f'bytes into {t[2]} (ds:0x{t[0]:04X}, 0x{t[1] - t[0]:X} bytes per '
                                    f'record): name it as a field of {t[2]}'))
        at = named.get(f['name'].removeprefix('_'))
        if at is not None and base[0] in ('ds', 'code') and at != base:
            problems.append((o, f'{f["name"]} binds {fmt(base)}, but the symbols put it at {fmt(at)}'))
    return sorted(problems), bind, fields


def fmt(v):
    kind, x = v
    return f'{kind}:0x{x:X}'


# ---------------------------------------------------------------------------------------------
# Listings

class Word:
    """A jump table entry, decoded as `dw`."""

    def __init__(self, address, b):
        self.address, self.size, self.bytes = address, 2, bytearray(b)
        self.mnemonic, self.op_str = 'dw', f'0x{struct.unpack_from("<H", b)[0]:x}'


def disasm(code, table_of=None):
    """Instructions decoded at routine offsets (16-bit branch targets wrap at 64K), and how many
    bytes they cover. A `jmp cs:[reg+T]` after a `cmp reg, N` makes the N + 1 words of its table
    Words, where table_of(jump's offset, T) gives the table's routine offset (or None)."""
    from capstone import CS_ARCH_X86, CS_MODE_16, Cs
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    out, pos, tables = [], 0, {}
    while pos < len(code):
        if pos in tables:
            for _ in range(tables.pop(pos)):
                if pos + 2 > len(code):
                    break
                out.append(Word(pos, code[pos:pos + 2]))
                pos += 2
            continue
        limit = min([t for t in tables if t > pos] + [len(code)])
        ins = next(md.disasm(code[pos:limit], pos), None)
        if ins is None:
            break
        out.append(ins)
        pos += ins.size
        b = bytes(ins.bytes)
        if table_of and len(b) == 5 and b[:2] == b'\x2E\xFF' and b[2] in (0xA4, 0xA5, 0xA7):
            n = next((int(r.op_str.split(',')[1], 0) for r in reversed(out[-6:-1])
                      if r.mnemonic == 'cmp' and ',' in r.op_str
                      and re.fullmatch(r'\s*(0x[0-9a-f]+|\d+)', r.op_str.split(',')[1])), None)
            t = table_of(ins.address, struct.unpack_from('<H', b, 3)[0])
            if n is not None and n < 256 and t is not None and t >= pos:
                tables[t] = n + 1
    return out, pos


def target_tables(exe, target):
    """table_of for disasm() of the executable's routine at target."""
    segbase = exe.segment_base(target)
    return None if segbase is None else (lambda _o, disp: disp - (target - segbase))


def target_notes(exe, routine, ins, symbols):
    """Annotation of one executable instruction: what its calls and data operands name."""
    at, b = routine + ins.address, bytes(ins.bytes)
    notes = []
    if isinstance(ins, Word):
        segbase = exe.segment_base(routine)
        v = struct.unpack_from('<H', b)[0]
        return f'  ; case -> +0x{v - (routine - segbase):04X}' if segbase is not None else ''
    if b[0] == 0x9A and len(b) == 5:
        t = exe.far_target(routine, at + 1)
        notes.append(f'-> {symbols.get(("code", t), f"fn_{t:05X}") if t is not None else "unresolved"}')
    elif b[0] == 0xE8 and len(b) == 3:
        t = exe.near_target(routine, at + 3, struct.unpack_from('<h', b, 1)[0])
        notes.append(f'-> {symbols.get(("code", t), f"fn_{t:05X}")}')
    for m in re.finditer(r'\[(0x[0-9a-f]+)\]', ins.op_str):
        v = int(m.group(1), 16)
        if ('ds', v) in symbols and not ins.op_str.startswith('cs:'):
            notes.append(f'[{m.group(1)}] = {symbols[("ds", v)]}')
    for k in range(at, at + ins.size):
        if k in exe.relocs:
            notes.append(f'reloc +{k - at}')
    return '  ; ' + ', '.join(notes) if notes else ''


def listing(exe, start, length=None, symbols=None):
    symbols = symbols or {}
    end = start + length if length else exe.extent(start)
    seg = exe.segment_base(start)
    where = 'resident' if exe.resident(start) else 'overlay'
    lines = [f'routine at file offset 0x{start:05X}, {where}, length 0x{end - start:X}'
             + (f', segment offset 0x{start - seg:04X}' if seg is not None else ''), '']
    ins, covered = disasm(exe.d[start:end], target_tables(exe, start))
    for i in ins:
        lines.append(f'{i.address:04X}  {bytes(i.bytes).hex():<14} {i.mnemonic} {i.op_str}'
                     .rstrip() + target_notes(exe, start, i, symbols))
    if covered != end - start:
        lines.append(f'{covered:04X}  {exe.d[start + covered:end].hex()}  (undecodable)')
    return '\n'.join(lines) + '\n'


def obj_dump(obj):
    lines = []
    for k, s in enumerate(obj.segs[1:], 1):
        lines.append(f'seg {k} {s["name"]} class {s["class"]} length 0x{len(s["data"]):X}')
    for k, g in enumerate(obj.grps[1:], 1):
        lines.append(f'grp {k} {g["name"]}: ' + ' '.join(obj.segs[s]['name'] for s in g['segs']))
    for n, s, o, local in obj.pubs:
        lines.append(f'{"local " if local else ""}public {n} = {obj.segs[s]["name"]}:0x{o:04X}')
    for k, e in enumerate(obj.exts[1:], 1):
        lines.append(f'extern {k} {e}')
    for fx in obj.fixups:
        lines.append(f'fixup {obj.segs[fx["seg"]]["name"]}:0x{fx["off"]:04X} loc {fx["loc"]} '
                     f'{"self-rel" if fx["self_rel"] else "seg-rel"} -> {obj.ref_name(*fx["target"])}'
                     f'+0x{fx["disp"]:X} frame {obj.frame_name(fx)}')
    return '\n'.join(lines) + '\n'


# ---------------------------------------------------------------------------------------------
# Building

FAILED = re.compile(r'^(Error|Fatal)( \S+ \d+)?:|^\*\*(Error|Fatal)\*\*', re.M)
# DOSBox-X's default CPU speed throttles the compiler; at full speed it builds the same objects.
DOSBOX_CPU = ['-set', 'cpu cycles=max', '-set', 'cpu core=dynamic']
CHUNK = 12                          # files per DOSBox-X instance when several build at once


def derived(name, exe_path, deps, compute, cfg=None, path_only=False):
    """What compute() returns, a JSON value that depends only on the executable and the code
    of the files deps: computed once, then kept in the object cache. With path_only, the path it
    is kept at."""
    import hashlib
    h = hashlib.sha256(name.encode() + b'\0')
    for path in [exe_path] + list(deps):
        h.update(open(path, 'rb').read() + b'\0')
    path = cached(cfg or {}, f'{name}-{h.hexdigest()[:24]}.json')
    if path_only:
        return path
    if os.path.exists(path):
        try:
            return json.load(open(path, encoding='utf-8'))
        except ValueError:
            pass
    value = compute()
    path = os.path.join(object_cache(cfg or {}), os.path.basename(path))
    tmp = f'{path}.{os.getpid()}.tmp'
    json.dump(value, open(tmp, 'w', encoding='utf-8'))
    os.replace(tmp, path)
    return value


LOCAL = None     # a task directory's own folder, where it may write when nothing else is writable


def object_cache(cfg):
    """The directory the object cache is written to: the shared one, or, where a sandbox forbids
    writing there, the task directory's own .objcache."""
    path = cfg.get('cache') or os.environ.get(f'{ENV}_OBJCACHE') or \
        os.path.join(tempfile.gettempdir(), f'{ENV.lower()}-objcache')
    try:
        os.makedirs(path, exist_ok=True)
        probe = os.path.join(path, f'.probe{os.getpid()}')
        open(probe, 'w').close()
        os.remove(probe)
        return path
    except OSError:
        if LOCAL is None:
            raise
        path = os.path.join(LOCAL, '.objcache')
        os.makedirs(path, exist_ok=True)
        return path


@contextlib.contextmanager
def scratch(name='_scratch'):
    """A directory for one build: a temporary one, or in a task directory its own _scratch, since
    Python's temporary directories carry an access list that a sandboxed agent's processes fail."""
    if LOCAL is None:
        with tempfile.TemporaryDirectory() as tmp:
            yield tmp
        return
    path = os.path.join(LOCAL, name)
    shutil.rmtree(path, ignore_errors=True)
    os.makedirs(path)
    try:
        yield path
    finally:
        shutil.rmtree(path, ignore_errors=True)


EXTERN = re.compile(r'^extern\s([^;]*);', re.M)
DECLARATOR = re.compile(r'^[\s*(]*(?:(?:far|near|huge|const)\b[\s*(]*)*([A-Za-z_]\w*)\s*(\[\s*\])?')


def extern_names(text):
    """[(name, whether it is declared with [])] of text's `extern` declarations, comments aside."""
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    out = []
    for m in EXTERN.finditer(text):
        head = re.match(r'\s*((?:(?:unsigned|signed|const|far|near|struct\s+\w+|char|int|long|short|void)\b\s*)+)', m.group(1))
        if head:
            out += [(d.group(1), bool(d.group(2))) for p in split_params(m.group(1)[head.end():])
                    for d in [DECLARATOR.match(p)] if d]
    return out


def table_extents(header, cfg, symbols):
    """[(start, end, name)]: the ds bytes each global GLOBALS.H, and the headers beside it, declare
    takes in the executable whose symbols ({(kind, address): name}, Symbols.of) are given, as BCC's
    sizeof gives them; a global the executable lacks is left out. An array declared with [] counts
    as one element long."""
    where = {n: v for (k, v), n in symbols.items() if k == 'ds'}
    folder = os.path.dirname(header)
    others = [f for f in os.listdir(folder) if f.upper().endswith('.H') and
              os.path.join(folder, f) != header]
    decls = [(n, where[n], b)
             for h in [header] + [os.path.join(folder, f) for f in others]
             for n, b in extern_names(open(h, encoding='latin1').read()) if n in where]
    if not decls:
        return Extents()
    with scratch('_sizes') as tmp:
        os.makedirs(os.path.join(tmp, 'src'))
        shutil.copy(header, os.path.join(tmp, 'src', HEADER))
        for f in others:
            shutil.copy(os.path.join(folder, f), os.path.join(tmp, 'src', f))
        with open(os.path.join(tmp, 'src', 'SIZES.C'), 'w', encoding='latin1') as f:
            f.write(f'#include "{HEADER}"\nunsigned zz_sizes[] = {{\n' + ',\n'.join(
                f'sizeof({n}[0])' if b else f'sizeof({n})' for n, _a, b in decls) + '\n};\n')
        built, err = compile_candidate({k: v for k, v in cfg.items() if k not in ('src', 'build')}, tmp)
        if err:
            return Extents()                 # GLOBALS.H does not compile: the build says so itself
        obj = Obj(built[0][0])
        data = next(sg['data'] for sg in obj.segs[1:] if sg and sg['name'] == '_DATA')
    return Extents((a, a + int.from_bytes(data[2 * k:2 * k + 2], 'little'), n)
                   for k, (n, a, _b) in enumerate(decls))


class Extents(list):
    """table_extents()' [(start, end, name)], indexed by start for inside()."""
    def __init__(self, items=()):
        super().__init__(items)
        self.by_start = sorted((a, e, n, k) for k, (a, e, n) in enumerate(self))
        self.starts = [t[0] for t in self.by_start]
        self.reach, m = [], -1          # the furthest end of any global starting at or before
        for t in self.by_start:
            m = max(m, t[1])
            self.reach.append(m)


def inside(tables, at, name):
    """The global of tables whose bytes hold ds:at strictly after its start, other than name; the
    first declared, of several."""
    if not isinstance(tables, Extents):
        tables = Extents(tables)
    hits, i = [], bisect.bisect_left(tables.starts, at) - 1
    while i >= 0 and tables.reach[i] > at:
        a, e, n, k = tables.by_start[i]
        if e > at and n != name:
            hits.append((k, (a, e, n)))
        i -= 1
    return min(hits)[1] if hits else None


def cached(cfg, name):
    """The path of a cache entry: in the shared cache or the task's own, wherever it exists,
    else where it is to be written."""
    shared = cfg.get('cache') or os.environ.get(f'{ENV}_OBJCACHE') or \
        os.path.join(tempfile.gettempdir(), f'{ENV.lower()}-objcache')
    for d in [shared] + ([os.path.join(LOCAL, '.objcache')] if LOCAL else []):
        if os.path.exists(os.path.join(d, name)):
            return os.path.join(d, name)
    return os.path.join(object_cache(cfg), name)


def tasm_options(cfg, name):
    """TASM's options for the assembly file name: its own (cfg's tasm_own), then every file's."""
    own = (cfg.get('tasm_own') or {}).get(name.upper())
    return ' '.join(o for o in (own, cfg.get('tasm') or TASM_OPTS) if o)


def build_key(cfg, name, data, headers):
    import hashlib
    h = hashlib.sha256(b'obj2\0')
    is_c = name.lower().endswith('.c')
    h.update((cfg.get('bcc', '-mm') if is_c else tasm_options(cfg, name)).encode() + b'\0')
    h.update(name.upper().encode() + b'\0' + data)
    for hname, hdata in headers:
        if is_c or hname.lower().endswith(('.inc', '.mac')):
            h.update(b'\0' + hname.upper().encode() + b'\0' + hdata)
    return h.hexdigest()


def run_dosbox(cfg, borland, build, names):
    """Build NAMES (.C and .ASM files already in BUILD) in one DOSBox-X; each file's messages go
    to <its name>.OUT."""
    bat = ['@echo off', 'set PATH=C:\\BIN']
    for f in names:
        stem = os.path.splitext(f)[0]
        if f.endswith('.C'):
            # -g0: no limit on warnings, which placeholders give many of; the code is the same
            bat.append(f'BCC -c -g0 {cfg.get("bcc", "-mm")} -IC:\\INCLUDE {f} > {stem}.OUT')
        else:
            bat.append(f'TASM {tasm_options(cfg, f)} {f} > {stem}.OUT')
    open(os.path.join(build, 'RUN.BAT'), 'w', newline='\r\n').write('\n'.join(bat) + '\n')
    cmd = [setting('dosbox', cfg), '-silent', '-fastlaunch', '-nogui', '-nomenu', '-defaultconf',
           '-set', 'dosbox memsize=16', '-set', 'sdl output=surface', *DOSBOX_CPU,
           '-c', f'mount c "{borland}"', '-c', f'mount d "{build}"',
           '-c', 'd:', '-c', 'call RUN.BAT', '-c', 'exit']
    subprocess.run(cmd, cwd=build, capture_output=True, timeout=600)


DEF = re.compile(r'^[A-Za-z_][^;(]*\b(FUN_' + NAME_PREFIX + r'([0-9A-F]{5}))\s*\(')
FILL = re.compile(r'^\s*__emit__\((?:PAD256|PAD16|0)(?:, (?:PAD16|0))*\);\s*$')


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


@functools.lru_cache(maxsize=4)
def called(mom_h):
    """{name: where in mom_h a name is first followed by '('}: where a search for its prototype
    may start."""
    first = {}
    for m in re.finditer(r'\b(\w+)\s*\(', mom_h):
        first.setdefault(m.group(1), m.start())
    return first


def prototype(name, mom_h, pattern, flags=0):
    """re's search of mom_h for pattern (a format with {name}), from the line where name is first
    followed by '(': no match can start before it."""
    at = called(mom_h).get(name)
    if at is None:
        return None
    return re.compile(pattern.format(name=name), flags).search(mom_h, mom_h.rfind('\n', 0, at) + 1)


def signature(name, mom_h):
    """The placeholder's definition line, from its prototype in GLOBALS.H if it has one."""
    m = prototype(name, mom_h, r'^([^\n;]*?)\b{name}\s*\(([^;]*)\)\s*;', re.M)
    if not m:
        return f'void far {name}(void)'
    head, depth, cut = m.group(1), 0, -1     # the declaration may declare several routines:
    for i, ch in enumerate(head):            # `void far FUN_A(void), far FUN_B(void);`
        depth += ch == '('
        depth -= ch == ')'
        if ch == ',' and depth == 0:
            cut = i
    if cut >= 0:                             # its type, then this routine's own modifiers
        first = re.search(r'\w+\s*\(', head)
        base = re.sub(r'(?:\s*(?:\*|\b(?:far|near|huge|pascal|cdecl)\b))+\s*$', '', head[:first.start()])
        head = f'{base.rstrip()} {head[cut + 1:].strip()} '.replace('  ', ' ')
    inner, depth = m.group(2), 0                # its own parameters: up to the matching ')'
    for i, ch in enumerate(inner):
        depth += ch == '('
        depth -= ch == ')'
        if depth < 0:
            inner = inner[:i]
            break
    params = []
    for k, p in enumerate(split_params(inner), 1):
        if p in ('void', '...'):
            params.append(p)
        elif '(*)' in p or '*)' in p:
            params.append(p.replace('*)', f'*p{k})', 1))
        else:
            params.append(f'{p} p{k}')
    return f'{head}{name}({", ".join(params)})'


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


def follow_prototypes(text, mom_h):
    """text with each placeholder (a routine whose body only pads, FILL lines) that GLOBALS.H declares
    defined as GLOBALS.H declares it (signature()), as layout lays it out when a match is merged:
    a run may declare a routine of another file in GLOBALS.H as its code shows it, though that file's
    placeholder, which the run may not edit, still has the old definition line. The padding
    compiles to the same bytes either way."""
    nl = '\r\n' if '\r\n' in text else '\n'
    lines = text.replace('\r\n', '\n').split('\n')
    for i, line in enumerate(lines):
        m = DEF.match(line)
        if not m or line.rstrip().endswith(';') or i + 1 >= len(lines) or lines[i + 1].strip() != '{':
            continue
        k = i + 2
        while k < len(lines) and FILL.match(lines[k]):
            k += 1
        if k >= len(lines) or lines[k].strip() != '}' \
                or not prototype(m.group(1), mom_h, r'\b{name}\s*\([^;]*\)\s*;'):
            continue
        want = signature(m.group(1), mom_h)
        if types(line) != types(want):
            lines[i] = want
    return nl.join(lines)


def compile_candidate(cfg, root, cache=True):
    """Build every .C and .ASM file of the src directory (a version directory or a flat copy of
    its source, version.source_files) into the build directory: ((object paths, warning
    lines), None), or (None, the compiler's messages). Files of other kinds there are ignored. With cache, an object built before from the same file, headers and options is
    taken from the object cache, and the rest build in parallel DOSBox-X instances."""
    import concurrent.futures as cf
    src = os.path.join(root, cfg.get('src', 'src'))
    build = os.path.join(root, cfg.get('build', 'build'))
    paths = source_files(src)
    files = list(paths)
    bad = [f for f in files if not NAME83.match(f)]
    if bad:
        return None, 'source file names must be 8.3 .C, .H, .ASM, .INC or .MAC names: ' + ', '.join(bad)
    units = [f for f in files if f.lower().endswith(('.c', '.asm'))]
    if not units:
        return None, 'no .C or .ASM files in ' + src
    both = {f[:-2].upper() for f in units if f.lower().endswith('.c')} & \
        {f[:-4].upper() for f in units if f.lower().endswith('.asm')}
    if both:
        return None, 'a .C and a .ASM file share a name: ' + ', '.join(sorted(both))
    borland = setting('borland', cfg)
    if borland not in _checked:
        bad = file_problems(borland, BUILD_FILES)
        if bad:
            return None, 'Borland C++ 3.1 is not the expected install:\n' + '\n'.join(bad)
        _checked.add(borland)
    shutil.rmtree(build, ignore_errors=True)
    os.makedirs(build)
    data = {f: open(paths[f], 'rb').read() for f in files}
    mom_h = next((data[f].decode('latin1') for f in files if f.upper() == HEADER), None)
    if mom_h:                           # placeholders built as GLOBALS.H declares them
        for f in units:
            if f.lower().endswith('.c'):
                data[f] = follow_prototypes(data[f].decode('latin1'), mom_h).encode('latin1')
    headers = sorted((f, d) for f, d in data.items() if f.lower().endswith(('.h', '.inc', '.mac')))
    keys = {f: build_key(cfg, f, data[f], headers) for f in units}
    store = object_cache(cfg) if cache else None
    out, todo = {}, []
    for f in units:
        stem = os.path.splitext(f)[0].upper()
        hit = store and cached(cfg, keys[f] + '.OBJ')[:-4]
        if hit and os.path.exists(hit + '.OBJ') and os.path.exists(hit + '.OUT'):
            shutil.copyfile(hit + '.OBJ', os.path.join(build, stem + '.OBJ'))
            out[f] = open(hit + '.OUT', encoding='latin1').read()
        else:
            todo.append(f)
    chunks = [todo[k:k + CHUNK] for k in range(0, len(todo), CHUNK)] if cache else [todo]
    dirs = []
    for k, chunk in enumerate(chunks):
        d = os.path.join(build, f'_{k}') if len(chunks) > 1 else build
        os.makedirs(d, exist_ok=True)
        for f in chunk + [h for h, _d in headers]:
            open(os.path.join(d, f.upper()), 'wb').write(data[f])
        dirs.append((d, [f.upper() for f in chunk]))
    with cf.ThreadPoolExecutor(max(1, min(len(dirs), os.cpu_count() or 1, 6))) as ex:
        list(ex.map(lambda dn: run_dosbox(cfg, borland, *dn), dirs))
    failed = []
    for d, names in dirs:
        for name in names:
            f = next(x for x in todo if x.upper() == name)
            stem = os.path.splitext(name)[0]
            msg = os.path.join(d, stem + '.OUT')
            out[f] = open(msg, encoding='latin1').read() if os.path.exists(msg) else ''
            obj = os.path.join(d, stem + '.OBJ')
            if FAILED.search(out[f]) or not os.path.exists(obj):
                failed.append(f)
                continue
            if d != build:
                shutil.copyfile(obj, os.path.join(build, stem + '.OBJ'))
            if d != build and name.endswith('.ASM') and os.path.exists(os.path.join(d, stem + '.LST')):
                shutil.copyfile(os.path.join(d, stem + '.LST'), os.path.join(build, stem + '.LST'))
            if store:                           # written whole, then renamed: runs share the cache
                for ext, src_path in (('.OBJ', obj), ('.OUT', msg)):
                    tmp = os.path.join(store, f'{keys[f]}.{os.getpid()}.tmp')
                    shutil.copyfile(src_path, tmp)
                    os.replace(tmp, os.path.join(store, keys[f] + ext))
    if failed:
        msgs = [l for f in failed for l in out[f].splitlines()
                if l.strip() and not l.startswith(('Borland C++', 'Turbo Assembler'))
                and not l.strip().startswith(('Available memory', 'Copyright'))]
        return None, '\n'.join(msgs) or 'no object file was written for ' + ', '.join(failed)
    objs = [os.path.join(build, os.path.splitext(f)[0].upper() + '.OBJ') for f in units]
    warnings = [l for f in units for l in out[f].splitlines() if l.startswith(('Warning', '*Warning*'))]
    return (objs, warnings), None


def best_key(c):
    """How close a check came: a match first, then the share of the target's instructions in
    place, then those with other registers or values, then the fewest differing bytes."""
    if c['result'] == 'match':
        return (1, 1.0, 0.0, 0)
    return (0, c['same'] / c['insns'], c['near'] / c['insns'], -c['problems'])


def keep_best(root, src, c):
    """Copy the files a task directory's run has changed (from their _base/ copies) to best/ when
    check c is its closest yet, with c in best/check.json, so the run's best version outlives later
    experiments."""
    base, best = os.path.join(root, '_base'), os.path.join(root, 'best')
    if not os.path.isdir(base):
        return
    try:
        old = json.load(open(os.path.join(best, 'check.json'), encoding='utf-8'))
    except (OSError, ValueError):
        old = None
    if old and best_key(old) >= best_key(c):
        return
    shutil.rmtree(os.path.join(best, 'src'), ignore_errors=True)
    os.makedirs(os.path.join(best, 'src'))
    for f in os.listdir(base):
        mine = os.path.join(root, src, f)
        if os.path.isfile(mine) and open(mine, 'rb').read() != open(os.path.join(base, f), 'rb').read():
            shutil.copy2(mine, os.path.join(best, 'src', f))
    json.dump(c, open(os.path.join(best, 'check.json'), 'w', encoding='utf-8'))


def check(cfg_path, show=None):
    """match.json's check. In a task directory whose src holds a whole version (its MAKEFILE),
    check_tree() of it; otherwise compile src and compare the one target routine."""
    global LOCAL
    root = os.path.dirname(os.path.abspath(cfg_path))
    LOCAL = root
    cfg = json.load(open(cfg_path, encoding='utf-8'))
    log = os.path.join(root, 'attempts.jsonl')
    t0 = time.time()

    def record(result, **kw):
        with open(log, 'a', encoding='utf-8') as f:
            f.write(json.dumps({'time': round(t0, 1), 'result': result, **kw}) + '\n')
        if result == 'match' or result == 'mismatch' and kw.get('insns'):
            keep_best(root, cfg.get('src', 'src'), {'time': round(t0, 1), 'result': result, **kw})

    src = os.path.join(root, cfg.get('src', 'src'))
    if os.path.exists(os.path.join(src, 'MAKEFILE')):
        spans = {int(k): v for k, v in json.load(open(os.path.join(root, cfg['spans']),
                                                      encoding='utf-8')).items()}
        target = int(str(cfg['target']), 0) if cfg.get('target') else None
        return check_tree(src, cfg['exe'], spans, {**cfg, 'build': os.path.join(root, cfg.get(
            'build', 'build'))}, target, cfg.get('routine'), record=None if show else record,
            show=show)
    built, err = compile_candidate(cfg, root)
    if err:
        record('compile_error')
        print('COMPILE ERROR\n' + err)
        return 2
    objs, warnings = built
    found = []
    for path in objs:
        obj = Obj(path)
        r = obj.routine(cfg['routine'])
        if r:
            found.append((obj, r))
    if len(found) != 1:
        record('missing')
        print(f"MISSING: {len(found)} objects define the public {cfg['routine']}; it must be "
              f"defined, not static, in exactly one .C file.")
        return 3
    obj, (seg, start, end) = found[0]
    exe = Exe(cfg['exe'])
    target = int(str(cfg['target']), 0)
    symbols = load_symbols(cfg.get('symbols') and os.path.join(root, cfg['symbols']), exe.name)
    for w in warnings:
        print(w)
    return 0 if check_routine(exe, obj, seg, start, end, target, cfg['routine'], symbols, record)[0] else 1


def check_routine(exe, obj, seg, start, end, target, name, symbols, record=None, tables=()):
    """Compare one routine, code and then its file's data, and print the result: (whether it
    matches, the ds offset its file's _DATA binds or None)."""
    problems, bind, fields = compare(exe, obj, seg, start, end, target, symbols, tables)
    ds = bind[('seg:_DATA', 'ds')][1] if ('seg:_DATA', 'ds') in bind else None
    if problems:
        same, near, total = show_mismatch(exe, obj, seg, start, end, target, problems, fields, symbols)
        if record:
            record('mismatch', bytes=end - start, problems=len(problems), same=same, near=near,
                   insns=total)
        return False, ds
    data = data_problems(exe, obj, ds, symbols) if ds is not None else []
    if data:
        if record:
            record('data_mismatch', bytes=end - start, problems=len(data))
        print(f"DATA MISMATCH  {name} matches, but its file's initialized data, placed at "
              f"ds:0x{ds:04X}, differs from the executable's:")
        show_data(exe, obj, ds, data)
        return False, ds
    if record:
        record('match', bytes=end - start)
    print(f"MATCH  {name}: {end - start} bytes")
    for (n, _k), v in sorted(bind.items()):
        print(f'  {n} = {fmt(v)}')
    return True, ds


def file_bases(exe, files, routines, spans):
    """{object name: file offset of its segment in exe} for each file that builds into exe: the
    segment its name gives when it is named for exe's (S07240.C in WIZARDS.EXE), else the one its
    matched routines lie in; a file with none is left out."""
    out = {}
    for f in files:
        stem = os.path.splitext(f)[0].upper()
        b = re.fullmatch(r'([A-Z])([0-9A-F]{5})', stem)
        if b and PREFIX[exe.name] == b.group(1) and int(b.group(2), 16) in spans:
            out[stem + '.OBJ'] = int(b.group(2), 16)
            continue
        at = min((int(r['target'], 0) for r in routines if r['file'] == f), default=None)
        base = next((s for s, (a, e, _n) in spans.items() if a <= at < e), None) if at else None
        if base is not None:
            out[stem + '.OBJ'] = base
    return out


def file_starts(exe, objs, routines, bases, spans):
    """{object name: file offset of its code's start in exe} for the objects of bases: its
    segment's start where the executable's segment table gives it; in an executable without one
    (Resident), the start its first matched routine gives, at most 15 bytes into its frame
    (place() then reports any routine of it elsewhere), else the frame."""
    out = {}
    for objname, base in bases.items():
        out[objname] = spans[base][0]
        if not isinstance(exe.ov, Resident):
            continue
        for r in sorted(routines, key=lambda r: int(r['target'], 0)):
            found = os.path.splitext(r['file'])[0].upper() + '.OBJ' == objname and \
                objs[objname].routine(r['routine'])
            if found:
                s = int(r['target'], 0) - found[1]
                if base <= s < base + 16:
                    out[objname] = s
                break
    return out


def check_tree(d, exe_path, spans, cfg, target=None, routine=None, verbose=False, record=None,
               show=None, after=None):
    """Build a whole version tree (directory d: its sources, MAKEFILE, link files, symbols.json)
    and check it: every routine of its files, each in its place in its segment; no public
    defined twice; each file's code as long as its segment and its initialized data as the
    executable's. With target, the routine `routine` at that file offset is checked first and in
    full, and only failures of the rest are shown, briefly; verbose shows every routine in
    full; show, a routine's name, shows only that routine in full. spans: segment_spans().
    after(exe, objs, places, symbols), if given, is called once the data is checked (places:
    {(object, '_DATA' or '_BSS'): the ds offsets its routines bind that segment to}). Returns 0 when everything matches."""
    man = Manifest(d)
    exe = Exe(exe_path)
    syms = Symbols(symbols_path(d))
    symbols = syms.of(exe.name)
    routines = man.routines(exe.name, syms)
    bcfg = {**cfg, **man.options(), 'src': os.path.abspath(d)}
    with scratch() as tmp:
        bcfg.setdefault('build', os.path.join(tmp, 'build'))
        built, err = compile_candidate(bcfg, tmp)
        if err:
            if record:
                record('compile_error')
            print('COMPILE ERROR\n' + err)
            return 2
        objs = {os.path.basename(p).upper(): Obj(p) for p in built[0]}
    mine = {os.path.splitext(f)[0].upper() + '.OBJ' for f in man.files(exe.name)}
    if cfg.get('file'):                                 # the task's file, which may be new
        mine.add(os.path.splitext(cfg['file'])[0].upper() + '.OBJ')
    elif target is not None:                            # (match.json naming no file)
        mine |= {f for f, o in objs.items() if o.routine(routine)}
    objs = {f: o for f, o in objs.items() if f in mine}  # the files that build into exe
    bases = file_bases(exe, man.files(exe.name), routines, spans)
    header = version_path(d, HEADER)
    tables = table_extents(header, bcfg, symbols) if os.path.exists(header) else Extents()
    exe.keep_extents([int(r['target'], 0) for r in routines] + ([target] if target else []))
    failed, places = [], {}

    starts = file_starts(exe, objs, routines, bases, spans)

    def place(objname, start, at):
        if objname in bases:
            want = at - starts[objname]
            if start != want:
                return (f'it compiles at +0x{start:X} in {objname[:-4]}, and the executable has '
                        f'it at +0x{want:X} in its segment: a routine before it is not as long as '
                        f'its target')
        return None

    if show:
        r = next((r for r in routines if r['routine'].lstrip('_') == show.lstrip('_')), None)
        if r is None:
            print(f'{show} is not a routine of this version')
            return 1
        objname = os.path.splitext(r['file'])[0].upper() + '.OBJ'
        found = objs[objname].routine(r['routine'])
        if not found:
            print(f"MISSING: {r['file']} does not define the public {r['routine']}")
            return 1
        ok, _ds = check_routine(exe, objs[objname], *found, int(r['target'], 0), r['routine'], symbols,
                                tables=tables)
        where = place(objname, found[1], int(r['target'], 0))
        if where:
            print(f"MISPLACED {r['routine']}: {where}")
        return 0 if ok and not where else 1

    owners, bad_inside = {}, []
    for f, o in objs.items():
        for name, _s, _o, local in o.pubs:
            if not local:
                owners.setdefault(name, []).append(f)
    for name, fs in sorted(owners.items()):             # one routine, one definition
        if len(fs) > 1:
            print(f'DUPLICATE: {name} is defined in {", ".join(sorted(fs))}')
            failed.append(name)
    for a, _e, name in tables:                          # one address, one global
        t = inside(tables, a, name)
        if t:
            print(f'INSIDE: GLOBALS.H declares {name} 0x{a - t[0]:X} bytes into {t[2]} (ds:0x{t[0]:04X}, '
                  f'0x{t[1] - t[0]:X} bytes per record): it is a field of {t[2]}')
            bad_inside.append(name)

    target_ok, target_obj = None, None
    if target is not None:                              # the task's routine, in full
        found = [(f, o, o.routine(routine)) for f, o in sorted(objs.items()) if o.routine(routine)]
        if len(found) != 1:
            if record:
                record('missing')
            print(f'MISSING: {len(found)} objects define the public {routine}; it must be '
                  f'defined, not static, in exactly one .C file.')
            target_ok = False
        else:
            objname, obj, (seg, start, end) = found[0]
            target_obj, stem = objname, objname[:-4].lower()
            for w in built[1]:
                if f' {stem}.' in w.lower():
                    print(w)
            target_ok, ds = check_routine(exe, obj, seg, start, end, target, routine, symbols, record,
                                          tables)
            where = place(objname, start, target)
            if where:
                print(f'MISPLACED {routine}: {where}')
                target_ok = False
            if ds is not None:
                places.setdefault((objname, '_DATA'), set()).add(ds)
        print()

    for r in routines:                                  # the matched routines
        if verbose:
            print(f"== {r['file']} {r['routine']} at {r['target']}")
        objname = os.path.splitext(r['file'])[0].upper() + '.OBJ'
        obj = objs.get(objname)
        found = obj.routine(r['routine']) if obj else None
        if not found:
            print(f"MISSING: {r['file']} does not define the public {r['routine']}")
            failed.append(r['routine'])
            continue
        seg, start, end = found
        at = int(r['target'], 0)
        where = place(objname, start, at)
        if where:
            print(f"MISPLACED {r['routine']}: {where}")
            failed.append(r['routine'])
            continue
        problems, bind, fields = compare(exe, obj, seg, start, end, at, symbols, tables)
        if problems:
            if verbose:
                show_mismatch(exe, obj, seg, start, end, at, problems, fields, symbols)
            else:
                print(f"MISMATCH {r['routine']} ({r['file']}): {len(problems)} problems, the first "
                      f"+{problems[0][0]:04X} {problems[0][1]}")
            failed.append(r['routine'])
            continue
        if verbose:
            print(f"MATCH  {r['routine']}: {end - start} bytes")
            for (name, _k), v in sorted(bind.items()):
                print(f'  {name} = {fmt(v)}')
        for sname in ('_DATA', '_BSS'):
            if ('seg:' + sname, 'ds') in bind:
                places.setdefault((objname, sname), set()).add(bind[('seg:' + sname, 'ds')][1])
    bad_data, bad_length, bad_gap = [], [], []
    asm_files = {f[:-4].upper() for f in source_files(d) if f.upper().endswith('.ASM')}
    for objname, obj in sorted(objs.items()):           # an assembly segment's bytes outside its
        if objname[:-4] not in asm_files or objname not in bases:   # matched routines: its data
            continue                                                # and labels
        code = [k for k, sg in enumerate(obj.segs) if sg and sg['class'] == 'CODE']
        if len(code) != 1:
            continue
        seg, n = code[0], len(obj.segs[code[0]]['data'])
        done = sorted(obj.routine(r['routine'])[1:] for r in routines
                      if r['file'].upper() == objname[:-4] + '.ASM' and obj.routine(r['routine']))
        gaps, at = [], 0
        for a, e in done + [(n, n)]:
            if a > at:
                gaps.append((at, a))
            at = max(at, e)
        for a, e in gaps:
            problems, _b, _f = compare(exe, obj, seg, a, e, starts[objname] + a, symbols,
                                       tables, routine=False)
            if problems:
                print(f'GAP MISMATCH {objname}: its bytes +0x{a:X}..+0x{e:X}, outside its matched '
                      f'routines, differ: {len(problems)} problems, the first '
                      f'+{a + problems[0][0]:04X} {problems[0][1]}')
                bad_gap.append(objname)
                break
    next_start = {bases[o]: s for o, s in starts.items()}   # a segment's frame -> its file's start
    for objname, obj in sorted(objs.items()):           # each object's code length
        if objname not in bases:
            continue
        seg_start, seg_end, _entries = spans[bases[objname]]
        size = sum(len(s['data']) for s in obj.segs[1:] if s and s['class'] == 'CODE')
        if isinstance(exe.ov, Resident):    # no table: the next segment starts at the end padded
            end = starts[objname] + size    # to its alignment (at most a paragraph), in its frame
            nxt = next_start.get(seg_end)
            if not (0 <= nxt - end < 16 if nxt is not None else -16 < end - seg_end < 16):
                print(f'LENGTH {objname}: its code ends at 0x{end:X}, the next segment starts at '
                      + (f'0x{nxt:X}' if nxt is not None else f'its frame 0x{seg_end:X}, or within 15 bytes'))
                bad_length.append(objname)
        elif size != seg_end - seg_start:
            print(f'LENGTH {objname}: its code is {size} bytes, its segment {seg_end - seg_start}')
            bad_length.append(objname)
    for objname, obj in sorted(objs.items()):           # each object's initialized data
        seg = next((k for k, s in enumerate(obj.segs) if s and s['name'] == '_DATA'), None)
        size = len(obj.segs[seg]['data']) if seg is not None else 0
        at = places.get((objname, '_DATA'), set())
        if len(at) > 1:
            print(f'DATA {objname}: {size} bytes, which its routines place at '
                  + ', '.join(f'ds:0x{v:04X}' for v in sorted(at)))
            bad_data.append(objname)
        elif size and not at:
            if verbose:
                print(f'DATA {objname}: {size} bytes, not checked: no matched routine places them')
        elif size:
            ds = next(iter(at))
            problems = data_problems(exe, obj, ds, symbols)
            if problems:
                print(f'DATA MISMATCH {objname}: {size} bytes at ds:0x{ds:04X}, '
                      f'{len(problems)} problems')
                show_data(exe, obj, ds, problems)
                bad_data.append(objname)
            elif verbose or objname == target_obj:     # the judge's place for seed
                print(f'DATA MATCH {objname}: {size} bytes at ds:0x{ds:04X}')
    if after:
        after(exe, objs, places, symbols)
    n = len(routines)
    print(f"{exe.name}: {n - len(failed)} of {n} match" + (': failed ' + ', '.join(failed) if failed else ''))
    if bad_data:
        print('data differs in ' + ', '.join(bad_data))
    if bad_length:
        print('code length differs in ' + ', '.join(bad_length))
    if bad_inside:
        print('globals declared inside other globals: ' + ', '.join(bad_inside))
    if bad_gap:
        print('assembly segments differ outside their routines: ' + ', '.join(bad_gap))
    ok = not failed and not bad_data and not bad_length and not bad_inside and not bad_gap
    if target is not None:
        if not ok and record:
            record('broke_other', failed=failed[:20], data=bad_data, length=bad_length)
        print('RESULT: ' + ('MATCH' if ok and target_ok else
                            'the routine does not match yet' if ok else
                            'the routine matches, but the rest of the version does not'
                            if target_ok else 'neither the routine nor the rest of the version matches'))
        if failed and not show:
            print('(`python match.py --show NAME` shows one matched routine in full)')
        return 0 if ok and target_ok else 1
    return 0 if ok else 1


def pad_only(t, c, cmask):
    """Where t (the target's bytes) and c (the candidate's) differ only by a zero pad byte before a
    switch table, which word alignment places: (offset in the longer, 'target' or 'candidate' as
    the one that has it), else None. cmask: candidate offsets compared by name, not by byte; a
    table jump's displacement (2E FF A4/A5/A7 lo hi) may differ by the shift."""
    def disp(x):
        return {i + k for i in range(len(x) - 4) for k in (3, 4)
                if x[i] == 0x2E and x[i + 1] == 0xFF and x[i + 2] in (0xA4, 0xA5, 0xA7)}
    for x, y, who in ((t, c, 'target'), (c, t, 'candidate')):
        if len(x) != len(y) + 1:
            continue
        xmask, ymask = (cmask, set()) if who == 'candidate' else (set(), cmask)
        loose = disp(x) | disp(y)

        def same(i, j):         # x[i] against y[j]
            return x[i] == y[j] or i in xmask or j in ymask or i in loose or j in loose
        head = 0
        while head < len(y) and same(head, head):
            head += 1
        for p in range(head, -1, -1):           # the pad at p: x[p + 1:] against y[p:]
            if x[p] == 0 and all(same(i + 1, i) for i in range(p, len(y))):
                return p, who
    return None


def show_mismatch(exe, obj, seg, start, end, target, problems, fields, symbols, lines=40):
    code = bytes(obj.segs[seg]['data'][start:end])
    reach = max(exe.extent(target), target + len(code))
    t, _ = disasm(exe.d[target:reach], target_tables(exe, target))
    own = 'seg:' + obj.segs[seg]['name']

    def cand_table(o, disp):
        f = fields.get(o + 3)
        return f['addend'] - start if f and f['name'] == own else None
    c, _ = disasm(code, cand_table)

    def masked(ins, own):
        b = bytearray(ins.bytes)
        for k in range(len(b)):
            o = ins.address + k
            if own and any(f <= o < f + fields[f]['size'] for f in fields):
                b[k] = 0
        if not own and b[0] in (0x9A, 0xE8, 0xE9) and not isinstance(ins, Word):
            b[1:] = bytes(len(b) - 1)
        return bytes(b)

    def key(ins):
        return (ins.mnemonic, re.sub(r'\b(0x[0-9a-f]+|\d+)\b', 'N', ins.op_str))

    sm = difflib.SequenceMatcher(a=[key(i) for i in t], b=[key(i) for i in c], autojunk=False)
    ops = sm.get_opcodes()
    shift = None                                # (target offset, candidate offset) of a first shift
    for op, i1, i2, j1, j2 in ops:
        if op != 'equal' and sum(i.size for i in t[i1:i2]) != sum(i.size for i in c[j1:j2]):
            shift = (t[i1].address if i1 < len(t) else reach - target,
                     c[j1].address if j1 < len(c) else len(code),
                     sum(i.size for i in c[j1:j2]) - sum(i.size for i in t[i1:i2]))
            break
    bad = {o for o, _m in problems}

    def differs(a, b):
        oa, ob = a.address, b.address
        return any(oa <= o < oa + a.size for o in bad) if oa == ob else masked(a, False) != masked(b, True)
    same = near = 0             # target instructions the alignment pairs with an identical one, or
    for op, i1, i2, j1, j2 in ops:      # with one of the same mnemonic (other registers or values)
        if op == 'equal':
            d = sum(differs(a, b) for a, b in zip(t[i1:i2], c[j1:j2]))
            same += i2 - i1 - d
            near += d
        elif op == 'replace' and i2 - i1 == j2 - j1:
            near += sum(a.mnemonic == b.mnemonic for a, b in zip(t[i1:i2], c[j1:j2]))
    print(f'MISMATCH  target 0x{reach - target:X} bytes reachable, candidate 0x{len(code):X} bytes, '
          f"{len(problems)} problems; {same} of the target's {len(t)} instructions in place, "
          f'{near} more with other registers or values.')
    cmask = {o + k for o, f in fields.items() for k in range(f['size'])} | \
        {o - 1 for o, f in fields.items() if f['kind'] == 'far'}
    pad = pad_only(exe.d[target:exe.extent(target)], code, cmask)
    if pad:
        print(f'  PAD ONLY: every instruction matches; only the pad byte before the switch table differs: '
              f'the {pad[1]} has one at +{pad[0]:04X}, the {"candidate" if pad[1] == "target" else "target"} '
              f'not. BCC places that pad before it settles the size of each jump, so a jump is written '
              f'in another form than the original\'s (`if (c) continue;` against `if (!c) {{ ... }}`, '
              f'`break` against `return`, a loop\'s test): try the forms the segment\'s matched '
              f'routines use.')
    elif shift:
        print(f'  The code shifts at target +{shift[0]:04X}, candidate +{shift[1]:04X}: the '
              f'candidate has {abs(shift[2])} bytes {"more" if shift[2] > 0 else "fewer"} there, so '
              f'problems past it are mostly the shift.')
    before = [(o, m) for o, m in problems if not shift or o < shift[1]]
    for o, msg in before[:12]:
        print(f'  +{o:04X}  {msg}')
    if len(problems) > min(12, len(before)):
        print(f'  ... {len(problems) - min(12, len(before))} more' + (' past the shift' if shift else ''))
    print('Diff (- target, + candidate; offsets from routine start):')

    def tline(i):
        return (f' - {i.address:04X}  {bytes(i.bytes).hex():<14} {i.mnemonic} {i.op_str}'
                .rstrip() + target_notes(exe, target, i, symbols))

    def cline(i):
        o = i.address
        notes = [fields[f]['text'] for f in sorted(fields) if o <= f < o + i.size]
        return (f' + {o:04X}  {bytes(i.bytes).hex():<14} {i.mnemonic} {i.op_str}'.rstrip()
                + ('  ; ' + ', '.join(notes) if notes else ''))

    shown = 0
    for op, i1, i2, j1, j2 in ops:
        if shown >= lines:
            print(' ... (more differences)')
            break
        if op == 'equal':
            for a, b in zip(t[i1:i2], c[j1:j2]):
                if differs(a, b) and shown < lines:
                    print(tline(a))
                    print(cline(b))
                    shown += 2
            continue
        for i in t[i1:i2]:
            print(tline(i))
            shown += 1
        for i in c[j1:j2]:
            print(cline(i))
            shown += 1
    return same, near, len(t)


# ---------------------------------------------------------------------------------------------

def init(a):
    os.makedirs(os.path.join(a.dir, 'src'), exist_ok=True)
    for f in ('match.py', 'version.py', 'overlays.py'):
        shutil.copy2(os.path.join(_here, f), a.dir)
    cfg = {'exe': os.path.abspath(a.exe), 'target': a.offset, 'routine': a.routine,
           'src': 'src', 'build': 'build', 'bcc': a.bcc, **toolchain()}
    if a.symbols:
        shutil.copy2(a.symbols, symbols_path(a.dir))
        cfg['symbols'] = 'symbols.json'
    json.dump(cfg, open(os.path.join(a.dir, 'match.json'), 'w', encoding='utf-8'), indent=2)
    exe = Exe(a.exe)
    open(os.path.join(a.dir, 'target.txt'), 'w', encoding='utf-8').write(
        listing(exe, int(a.offset, 0), symbols=load_symbols(a.symbols, exe.name)))


def data_problems(exe, obj, ds, symbols):
    """Problems (list of (offset, message)) of an object's initialized data, _DATA, placed at ds:
    its bytes against the executable's, its pointers to its own data or named data against their
    addresses, its publics against their names. Other pointers (to code) are not checked."""
    seg = next((k for k, s in enumerate(obj.segs) if s and s['name'] == '_DATA'), None)
    if seg is None or not obj.segs[seg]['data']:
        return []
    data = bytes(obj.segs[seg]['data'])
    want = exe.d[exe.ds + ds:exe.ds + ds + len(data)]
    fields = candidate_fields(obj, seg, 0, len(data), code_seg=False)
    named = {n: v[1] for v, n in symbols.items() if v[0] == 'ds'}
    covered, problems = set(), []
    for o, f in fields.items():
        covered.update(range(o, o + f['size']))
        word = struct.unpack_from('<H', want, o)[0] if f['size'] >= 2 else None
        if f['kind'].startswith('ofs/') and word is not None:
            base = ds if f['name'] == 'seg:_DATA' else named.get(f['name'].removeprefix('_'))
            if base is not None and (base + f['addend']) & 0xFFFF != word:
                problems.append((o, f'pointer to {f["text"]}: the executable has 0x{word:04X}'))
    for o in range(len(data)):
        if o not in covered and data[o] != want[o]:
            problems.append((o, f'byte {want[o]:02X} expected, candidate {data[o]:02X}'))
    for name, s, off, _l in obj.pubs:
        if s != seg:
            continue
        place = named.get(name[1:])
        if place is None and re.fullmatch(rf'_g_{PREFIX[exe.name]}[0-9A-F]{{4}}', name):   # EXE's own
            place = int(name[-4:], 16)
        if place is not None and place != ds + off:
            problems.append((off, f'{name} is at ds:0x{ds + off:04X}'))
    return sorted(problems)


def show_data(exe, obj, ds, problems):
    """Print the differing runs of an object's data, at most eight."""
    seg = next(k for k, s in enumerate(obj.segs) if s and s['name'] == '_DATA')
    data = obj.segs[seg]['data']
    runs = []
    for o, msg in problems:
        if runs and o <= runs[-1][1] + 4:
            runs[-1][1] = o
        else:
            runs.append([o, o, msg])
    for a, z, msg in runs[:8]:
        z = min(z + 1, a + 32)
        print(f'  ds:0x{ds + a:04X} ({z - a} bytes): {msg}')
        print(f'    executable {exe.d[exe.ds + ds + a:exe.ds + ds + z].hex(" ")}')
        print(f'    candidate  {bytes(data[a:z]).hex(" ")}')
    if len(runs) > 8:
        print(f'  and {len(runs) - 8} more runs')


def verify(d, exe=None):
    """The version check of TESTS.md: each file of version directory d in its folder, and
    check_tree() of d for each executable its files build into (or exe, a path), every routine
    shown. An executable's segment spans come
    from spans/<EXE>.json beside this file where there is one (a task directory's), else from
    layout."""
    paths = [game_exe(exe)] if exe else [game_exe(e) for e in Manifest(d).exes()]
    worst = 0
    for path, want in misplaced(d):
        print(f'MISPLACED FILE {os.path.relpath(path, d)}: the executables whose link files name it '
              f'put it in {os.path.relpath(os.path.dirname(want), d)}')
        worst = 1
    for problem in make_problems(d):
        print('MAKEFILE ' + problem)
        worst = 1
    for path in paths:
        print(f'== {exe_name(path)}')
        saved = os.path.join(_here, 'spans', exe_name(path) + '.json')
        if os.path.exists(saved):
            spans = {int(b): tuple(v) for b, v in json.load(open(saved, encoding='utf-8')).items()}
        else:
            from layout import segment_spans
            spans = segment_spans(path)
        worst = max(worst, check_tree(d, path, spans, {}, verbose=True))
    return worst


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'listing':
        ap = argparse.ArgumentParser(prog='match.py listing')
        ap.add_argument('exe')
        ap.add_argument('offset', type=lambda x: int(x, 0))
        ap.add_argument('--length', type=lambda x: int(x, 0))
        ap.add_argument('--symbols')
        ap.add_argument('--out')
        a = ap.parse_args(sys.argv[2:])
        exe = Exe(a.exe)
        text = listing(exe, a.offset, a.length, load_symbols(a.symbols, exe.name))
        if a.out:
            open(a.out, 'w', encoding='utf-8').write(text)
        else:
            sys.stdout.write(text)
        return 0
    if len(sys.argv) > 1 and sys.argv[1] == 'obj':
        sys.stdout.write(obj_dump(Obj(sys.argv[2])))
        return 0
    if len(sys.argv) > 1 and sys.argv[1] == 'init':
        ap = argparse.ArgumentParser(prog='match.py init')
        ap.add_argument('dir')
        ap.add_argument('exe')
        ap.add_argument('offset')
        ap.add_argument('routine')
        ap.add_argument('--symbols')
        ap.add_argument('--bcc', default='-mm')
        init(ap.parse_args(sys.argv[2:]))
        return 0
    if len(sys.argv) > 1 and sys.argv[1] == 'verify':
        return verify(sys.argv[2] if len(sys.argv) > 2 else VERSION, sys.argv[3] if len(sys.argv) > 3 else None)
    ap = argparse.ArgumentParser()
    ap.add_argument('--config', default='match.json')
    ap.add_argument('--show', metavar='NAME', help='show one matched routine of the version in full')
    ap.add_argument('--data', nargs='+', metavar=('OFFSET', 'LENGTH'), type=lambda x: int(x, 0),
                    help='print the executable\'s data at ds:OFFSET (LENGTH bytes, default 0x100)')
    a = ap.parse_args()
    if a.data:
        exe = Exe(json.load(open(a.config, encoding='utf-8'))['exe'])
        start, n = a.data[0], a.data[1] if len(a.data) > 1 else 0x100
        for at in range(start - start % 16, start + n, 16):
            b = exe.d[exe.ds + at:exe.ds + at + 16]
            print(f'ds:{at:04X}  {b.hex(" "):47}  ' + ''.join(chr(c) if 32 <= c < 127 else '.' for c in b))
        return 0
    return check(a.config, a.show)


if __name__ == '__main__':
    sys.exit(main())
