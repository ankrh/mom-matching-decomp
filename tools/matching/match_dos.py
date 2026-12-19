"""Instrument: compiles a candidate C reconstruction with Borland C++ 3.1 (run in DOSBox-X) and
compares one routine's code with a DOS WIZARDS.EXE build's; read by agents doing matching
reconstruction of the DOS builds.

    match_dos.py [--config match.json]           compile src/ and compare (the default in a task dir)
    match_dos.py [--config match.json] --data OFFSET [LENGTH]
                                                 print the executable's data at ds:OFFSET
    match_dos.py listing EXE OFFSET [--length N] [--symbols FILE] [--out FILE]
                                                 print the routine at a file offset, symbolized
    match_dos.py obj FILE.OBJ                    dump an object's segments, publics, externs, fixups
    match_dos.py init DIR EXE OFFSET ROUTINE [--symbols FILE] [--bcc OPTS]
                                                 make a task directory
    match_dos.py verify DIR [EXE]                re-check every routine DIR/matches.json lists, its
                                                 place in its segment, and each file's
                                                 initialized data and code length (EXE: the
                                                 toolchain's WIZARDS.EXE)

A verified directory holds its .C, .H and .ASM files, matches.json ({"bcc": OPTS, "tasm": OPTS,
"routines": [{"file": "S0FED0.C", "routine": "_FUN_0FFA8", "target": "0xFFA8"}, ...]}) and an
optional symbols.json; each listed routine's name joins the symbols at its target.

The executable has no symbol table, so names come from the candidate: a routine matches when its
code in the candidate object and the executable's bytes from OFFSET agree byte for byte, except in
the fields the object leaves to the linker (its fixups) and in near calls and jumps that leave the
routine. Each such field binds what the candidate names there (an extern, a segment or group, or a
routine of the object, plus the fixup's addend) to what the executable holds there: a far or near
call's target as a file offset, a data offset, a segment word. A name must bind to one value
throughout and two names may not bind one value. Where the symbols file names a value, the
candidate must use that name, and a name the symbols file gives a value must bind that value.
The compared length is the candidate routine's (it runs to the next public in its segment, or the
segment's end, so a jump table after the code is compared too), and must cover the executable
routine's reachable code.

A routine that uses its file's initialized data (_DATA) binds where that data starts; the data
then matches when its bytes agree with the executable's from there (ds:0 is the DGROUP paragraph
the startup code loads), except pointers in it, which must point where the executable's do when
they point into that data or at a named global (pointers to code are not checked), and when each
public g_XXXX in it lies at ds:XXXX. verify also requires the routines of one file to agree on
where its data starts.

verify also checks each file against its code segment, which the file's name gives (S07240.C:
the segment at file offset 0x7240), as the inventory finds it: each listed routine must lie as
far into the file's code as its target into the segment, and the file's code must be as long as
the segment. With every routine of a file matched, that compares the whole segment.

TLINK rewrites a far call into its own segment as `nop; push cs; call near`; a candidate far call
there is compared with the target of that near call.

match.json keys: exe (WIZARDS.EXE), target (file offset of the routine's entry, "0x..."), routine
(the candidate's public name, e.g. _FUN_0FFA8), src (directory of .C and .H files, 8.3 names), build
(output directory), bcc (BCC options, e.g. "-mm -O"), symbols (optional JSON file: {"0xFFA8":
"FUN_0FFA8", "ds:0x7846": "g_7846"}, code by file offset and data by DS offset; a C name's leading
underscore is not part of it), borland (the BORLANDC directory) and dosbox (dosbox-x.exe), which
default to the toolchain's (setting()).
"""
import argparse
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
sys.path[:0] = [_here, os.path.dirname(_here)]  # beside it in a task dir, tools/ in the repo
from resolve_dos_overlays import Overlays  # noqa: E402

NAME83 = re.compile(r'^[A-Za-z0-9_$~!#%&\-{}@^]{1,8}\.(c|h|asm|inc|C|H|ASM|INC)$')
TASM_OPTS = '/ml'                   # case-sensitive names, as BCC's publics are

# The toolchain, which tools/setup_toolchain.py sets up: each path comes from a task's match.json,
# else the environment variable PATHS names, else the repository's untracked toolchain.json.
PATHS = {'borland': 'MOM_BORLAND', 'dosbox': 'MOM_DOSBOX', 'game': 'MOM_GAME'}
SETTINGS = os.path.join(os.path.dirname(os.path.dirname(_here)), 'toolchain.json')
# SHA-256 of the Borland C++ 3.1 files the tools use, by path in its BORLANDC directory: those a
# build runs or includes, checked before a build, and the libraries libmatch_dos.py reads.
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
    if os.path.exists(SETTINGS):
        value = json.load(open(SETTINGS, encoding='utf-8')).get(key)
        if value:
            return value
    raise SystemExit(f'No {key} path: set {PATHS[key]}, or run python tools/setup_toolchain.py setup')


def game_exe(name='WIZARDS.EXE'):
    return os.path.join(setting('game'), name)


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
                                  'data': bytearray(length)})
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
        self.ov = Overlays(path)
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

    def resident(self, at):
        return at < self.ov.load_end

    def segment_base(self, at):
        """File offset of offset 0 of the code segment holding `at`."""
        ov = self.ov
        if not self.resident(at):
            for k in range(ov.segnum):
                if ov.is_overlaid(k):
                    base, size = ov.body(k)
                    if base <= at < base + size:
                        return base
            return None
        best = None
        for k in range(ov.segnum):
            if ov.is_overlaid(k):
                continue
            base = ov.stub_file(k)
            if base <= at < base + ov.table[k][1] + 1 and (best is None or base > best):
                best = base
        return best

    def far_target(self, at, field):
        """File offset a far pointer at `field` (off:seg) in code at `at` points to, or None."""
        off, seg = struct.unpack_from('<HH', self.d, field)
        if self.resident(at):
            if field + 2 not in self.relocs:
                return None
            return self.ov.hdr + seg * 16 + off
        r = self.ov.resolve(seg, off)
        return r.get('target')

    def extent(self, start, limit=0x8000):
        """End of the code reachable from `start`, following branches and jump tables."""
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


def load_symbols(path):
    if not path:
        return {}
    out = {}
    for k, v in json.load(open(path, encoding='utf-8')).items():
        if k.startswith('ds:'):
            out[('ds', int(k[3:], 0))] = v
        else:
            out[('code', int(k, 0))] = v
    return out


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
        if tkind == 0 and tidx == seg and fx['loc'] == 3:
            routine = obj.code_name(seg, addend)    # a far call to a routine of this object
            if not routine.startswith('seg:'):
                name, addend = routine, 0
        if fx['self_rel']:
            kind = 'near'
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


def compare(exe, obj, seg, start, end, target, symbols):
    """Problems (list of (routine offset, message)) and the bindings made."""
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
    reach = exe.extent(target)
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
                val = ('code', (at + 4 + struct.unpack_from('<h', exe.d, at + 2)[0]) & 0xFFFFF)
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
            val = ('code', at + 2 + struct.unpack_from('<h', exe.d, at)[0])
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
        known = symbols.get(base)
        if known is not None and f['name'] not in (known, '_' + known):
            problems.append((o, f'{f["name"]} binds {fmt(base)}, which the symbols name {known}'))
        at = named.get(f['name'].removeprefix('_'))
        if at is not None and base[0] in ('ds', 'code') and at != base:
            problems.append((o, f'{f["name"]} binds {fmt(base)}, but the symbols put it at {fmt(at)}'))
    return sorted(problems), bind, fields


def fmt(v):
    kind, x = v
    return f'{kind}:0x{x:X}'


# ---------------------------------------------------------------------------------------------
# Listings

def disasm(code):
    """Instructions decoded at routine offsets (16-bit branch targets wrap at 64K)."""
    from capstone import CS_ARCH_X86, CS_MODE_16, Cs
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    out, covered = [], 0
    for i in md.disasm(code, 0):
        out.append(i)
        covered += i.size
    return out, covered


def target_notes(exe, routine, ins, symbols):
    """Annotation of one executable instruction: what its calls and data operands name."""
    at, b = routine + ins.address, bytes(ins.bytes)
    notes = []
    if b[0] == 0x9A and len(b) == 5:
        t = exe.far_target(routine, at + 1)
        notes.append(f'-> {symbols.get(("code", t), f"fn_{t:05X}") if t is not None else "unresolved"}')
    elif b[0] == 0xE8 and len(b) == 3:
        t = at + 3 + struct.unpack_from('<h', b, 1)[0]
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
    ins, covered = disasm(exe.d[start:end])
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

def compile_candidate(cfg, root):
    src = os.path.join(root, cfg.get('src', 'src'))
    build = os.path.join(root, cfg.get('build', 'build'))
    os.makedirs(build, exist_ok=True)
    files = sorted(os.listdir(src))
    bad = [f for f in files if not NAME83.match(f)]
    if bad:
        return None, 'source file names must be 8.3 .C, .H, .ASM or .INC names: ' + ', '.join(bad)
    cs = [f for f in files if f.lower().endswith('.c')]
    asms = [f for f in files if f.lower().endswith('.asm')]
    if not cs and not asms:
        return None, 'no .C or .ASM files in ' + src
    both = {f[:-2].upper() for f in cs} & {f[:-4].upper() for f in asms}
    if both:
        return None, 'a .C and a .ASM file share a name: ' + ', '.join(sorted(both))
    for f in os.listdir(build):
        os.remove(os.path.join(build, f))
    for f in files:
        shutil.copy2(os.path.join(src, f), os.path.join(build, f.upper()))
    opts = cfg.get('bcc', '-mm')
    borland = setting('borland', cfg)
    if borland not in _checked:
        bad = file_problems(borland, BUILD_FILES)
        if bad:
            return None, 'Borland C++ 3.1 is not the expected install:\n' + '\n'.join(bad)
        _checked.add(borland)
    bat = ['@echo off', 'set PATH=C:\\BIN']
    bat += [f'BCC -c {opts} -IC:\\INCLUDE {f.upper()} >> OUT.TXT' for f in cs]
    bat += [f'TASM {cfg.get("tasm", TASM_OPTS)} {f.upper()} >> OUT.TXT' for f in asms]
    open(os.path.join(build, 'RUN.BAT'), 'w', newline='\r\n').write('\n'.join(bat) + '\n')
    cmd = [setting('dosbox', cfg), '-silent', '-fastlaunch', '-nogui', '-nomenu', '-defaultconf',
           '-set', 'dosbox memsize=16', '-set', 'sdl output=surface',
           '-c', f'mount c "{borland}"', '-c', f'mount d "{build}"',
           '-c', 'd:', '-c', 'call RUN.BAT', '-c', 'exit']
    subprocess.run(cmd, cwd=build, capture_output=True, timeout=300)
    out = open(os.path.join(build, 'OUT.TXT'), encoding='latin1').read() \
        if os.path.exists(os.path.join(build, 'OUT.TXT')) else ''
    objs = [os.path.join(build, f[:-2].upper() + '.OBJ') for f in cs]
    objs += [os.path.join(build, f[:-4].upper() + '.OBJ') for f in asms]
    if re.search(r'^(Error|Fatal)( \S+ \d+)?:|^\*\*(Error|Fatal)\*\*', out, re.M) or \
            not all(os.path.exists(o) for o in objs):
        msgs = [l for l in out.splitlines() if l.strip() and not l.startswith('Borland C++')
                and not l.strip().startswith('Available memory')]
        return None, '\n'.join(msgs) or 'no object file was written'
    warnings = [l for l in out.splitlines() if l.startswith('Warning')]
    return (objs, warnings), None


def check(cfg_path):
    root = os.path.dirname(os.path.abspath(cfg_path))
    cfg = json.load(open(cfg_path, encoding='utf-8'))
    log = os.path.join(root, 'attempts.jsonl')
    t0 = time.time()

    def record(result, **kw):
        with open(log, 'a', encoding='utf-8') as f:
            f.write(json.dumps({'time': round(t0, 1), 'result': result, **kw}) + '\n')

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
    symbols = load_symbols(cfg.get('symbols') and os.path.join(root, cfg['symbols']))
    problems, bind, fields = compare(exe, obj, seg, start, end, target, symbols)
    for w in warnings:
        print(w)
    if not problems:
        data = data_problems(exe, obj, bind[('seg:_DATA', 'ds')][1], symbols) \
            if ('seg:_DATA', 'ds') in bind else []
        if data:
            record('data_mismatch', bytes=end - start, problems=len(data))
            print(f"DATA MISMATCH  {cfg['routine']} matches, but its file's initialized data, "
                  f"placed at {fmt(bind[('seg:_DATA', 'ds')])}, differs from the executable's:")
            show_data(exe, obj, bind[('seg:_DATA', 'ds')][1], data)
            return 1
        record('match', bytes=end - start)
        print(f"MATCH  {cfg['routine']}: {end - start} bytes")
        for (name, _k), v in sorted(bind.items()):
            print(f'  {name} = {fmt(v)}')
        return 0
    record('mismatch', bytes=end - start, problems=len(problems))
    show_mismatch(exe, obj, seg, start, end, target, problems, fields, symbols)
    return 1


def show_mismatch(exe, obj, seg, start, end, target, problems, fields, symbols):
    code = bytes(obj.segs[seg]['data'][start:end])
    reach = max(exe.extent(target), target + len(code))
    t, _ = disasm(exe.d[target:reach])
    c, _ = disasm(code)

    def masked(ins, own):
        b = bytearray(ins.bytes)
        for k in range(len(b)):
            o = ins.address + k
            if own and any(f <= o < f + fields[f]['size'] for f in fields):
                b[k] = 0
        if not own and b[0] in (0x9A, 0xE8, 0xE9):
            b[1:] = bytes(len(b) - 1)
        return bytes(b)

    def key(ins):
        return (ins.mnemonic, re.sub(r'\b(0x[0-9a-f]+|\d+)\b', 'N', ins.op_str))

    print(f'MISMATCH  target 0x{reach - target:X} bytes reachable, candidate 0x{len(code):X} bytes, '
          f'{len(problems)} problems.')
    for o, msg in problems[:12]:
        print(f'  +{o:04X}  {msg}')
    if len(problems) > 12:
        print(f'  ... {len(problems) - 12} more')
    print('Diff (- target, + candidate; offsets from routine start):')
    sm = difflib.SequenceMatcher(a=[key(i) for i in t], b=[key(i) for i in c], autojunk=False)
    bad = {o for o, _m in problems}

    def tline(i):
        return (f' - {i.address:04X}  {bytes(i.bytes).hex():<14} {i.mnemonic} {i.op_str}'
                .rstrip() + target_notes(exe, target, i, symbols))

    def cline(i):
        o = i.address
        notes = [fields[f]['text'] for f in sorted(fields) if o <= f < o + i.size]
        return (f' + {o:04X}  {bytes(i.bytes).hex():<14} {i.mnemonic} {i.op_str}'.rstrip()
                + ('  ; ' + ', '.join(notes) if notes else ''))

    shown = 0
    for op, i1, i2, j1, j2 in sm.get_opcodes():
        if op == 'equal':
            for a, b in zip(t[i1:i2], c[j1:j2]):
                oa, ob = a.address, b.address
                differs = any(oa <= o < oa + a.size for o in bad) if oa == ob \
                    else masked(a, False) != masked(b, True)
                if differs and shown < 40:
                    print(tline(a))
                    print(cline(b))
                    shown += 2
            continue
        if shown >= 40:
            print(' ... (more differences)')
            break
        for i in t[i1:i2]:
            print(tline(i))
            shown += 1
        for i in c[j1:j2]:
            print(cline(i))
            shown += 1


# ---------------------------------------------------------------------------------------------

def init(a):
    os.makedirs(os.path.join(a.dir, 'src'), exist_ok=True)
    for f in ('match_dos.py',):
        shutil.copy2(os.path.join(_here, f), a.dir)
    shutil.copy2(os.path.join(os.path.dirname(_here), 'resolve_dos_overlays.py'), a.dir)
    cfg = {'exe': os.path.abspath(a.exe), 'target': a.offset, 'routine': a.routine,
           'src': 'src', 'build': 'build', 'bcc': a.bcc, **toolchain()}
    if a.symbols:
        shutil.copy2(a.symbols, os.path.join(a.dir, 'symbols.json'))
        cfg['symbols'] = 'symbols.json'
    json.dump(cfg, open(os.path.join(a.dir, 'match.json'), 'w', encoding='utf-8'), indent=2)
    exe = Exe(a.exe)
    open(os.path.join(a.dir, 'target.txt'), 'w', encoding='utf-8').write(
        listing(exe, int(a.offset, 0), symbols=load_symbols(a.symbols)))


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
        if s == seg and re.fullmatch(r'_g_[0-9A-F]{4}', name) and int(name[3:], 16) != ds + off:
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


def verify(d, exe):
    man = json.load(open(os.path.join(d, 'matches.json'), encoding='utf-8'))
    sym_path = os.path.join(d, 'symbols.json')
    syms = json.load(open(sym_path, encoding='utf-8')) if os.path.exists(sym_path) else {}
    for r in man['routines']:
        syms[f"0x{int(r['target'], 0):X}"] = r['routine'].lstrip('_')
    symbols = {(('ds', int(k[3:], 0)) if k.startswith('ds:') else ('code', int(k, 0))): v
               for k, v in syms.items()}
    sources = [f for f in os.listdir(d) if f.lower().endswith(('.c', '.h', '.asm', '.inc'))]
    failed = []
    from layout_dos import segment_spans
    spans = segment_spans(exe)
    with tempfile.TemporaryDirectory() as tmp:          # one build of every file
        os.makedirs(os.path.join(tmp, 'src'))
        for f in sources:
            shutil.copy2(os.path.join(d, f), os.path.join(tmp, 'src', f))
        built, err = compile_candidate({'bcc': man['bcc'], 'tasm': man.get('tasm', TASM_OPTS)}, tmp)
        if err:
            print('COMPILE ERROR\n' + err)
            return 1
        objs = {os.path.basename(p).upper(): Obj(p) for p in built[0]}
        exe = Exe(exe)
        owners = {}
        for f, o in objs.items():
            for name, _s, _o, local in o.pubs:
                if not local:
                    owners.setdefault(name, []).append(f)
        for name, fs in sorted(owners.items()):         # one routine, one definition
            if len(fs) > 1:
                print(f'DUPLICATE: {name} is defined in {", ".join(sorted(fs))}')
                failed.append(name)
        places = {}                                     # object -> {ds offset of its _DATA}
        for r in man['routines']:
            print(f"== {r['file']} {r['routine']} at {r['target']}")
            objname = os.path.splitext(r['file'])[0].upper() + '.OBJ'
            obj = objs[objname]
            found = obj.routine(r['routine'])
            if not found:
                print(f"MISSING: {r['file']} does not define the public {r['routine']}")
                failed.append(r['routine'])
                continue
            seg, start, end = found
            target = int(r['target'], 0)
            seg_start = spans[int(objname[1:-4], 16)][0]
            if start != target - seg_start:
                print(f"MISPLACED {r['routine']}: it compiles at +0x{start:X} in {r['file']}, "
                      f"the executable has it at +0x{target - seg_start:X} in its segment")
                failed.append(r['routine'])
                continue
            problems, bind, fields = compare(exe, obj, seg, start, end, target, symbols)
            if problems:
                show_mismatch(exe, obj, seg, start, end, target, problems, fields, symbols)
                failed.append(r['routine'])
                continue
            print(f"MATCH  {r['routine']}: {end - start} bytes")
            for (name, _k), v in sorted(bind.items()):
                print(f'  {name} = {fmt(v)}')
            if ('seg:_DATA', 'ds') in bind:
                places.setdefault(objname, set()).add(bind[('seg:_DATA', 'ds')][1])
        bad_data, bad_length = [], []
        for objname, obj in sorted(objs.items()):       # each object's code length
            seg_start, seg_end, _entries = spans[int(objname[1:-4], 16)]
            size = sum(len(s['data']) for s in obj.segs[1:] if s and s['class'] == 'CODE')
            if size != seg_end - seg_start:
                print(f'LENGTH {objname}: its code is {size} bytes, its segment '
                      f'{seg_end - seg_start}')
                bad_length.append(objname)
        for objname, obj in sorted(objs.items()):       # each object's initialized data
            seg = next((k for k, s in enumerate(obj.segs) if s and s['name'] == '_DATA'), None)
            size = len(obj.segs[seg]['data']) if seg is not None else 0
            at = places.get(objname, set())
            if len(at) > 1:
                print(f'DATA {objname}: {size} bytes, which its routines place at '
                      + ', '.join(f'ds:0x{v:04X}' for v in sorted(at)))
                bad_data.append(objname)
            elif size and not at:
                print(f'DATA {objname}: {size} bytes, not checked: no matched routine places them')
            elif size:
                ds = at.pop()
                problems = data_problems(exe, obj, ds, symbols)
                if problems:
                    print(f'DATA MISMATCH {objname}: {size} bytes at ds:0x{ds:04X}, '
                          f'{len(problems)} problems')
                    show_data(exe, obj, ds, problems)
                    bad_data.append(objname)
                else:
                    print(f'DATA MATCH {objname}: {size} bytes at ds:0x{ds:04X}')
    print(f"{len(man['routines']) - len(failed)} of {len(man['routines'])} match"
          + (': failed ' + ', '.join(failed) if failed else ''))
    if bad_data:
        print('data differs in ' + ', '.join(bad_data))
    if bad_length:
        print('code length differs in ' + ', '.join(bad_length))
    return 1 if failed or bad_data or bad_length else 0


def main():
    if len(sys.argv) > 1 and sys.argv[1] == 'listing':
        ap = argparse.ArgumentParser(prog='match_dos.py listing')
        ap.add_argument('exe')
        ap.add_argument('offset', type=lambda x: int(x, 0))
        ap.add_argument('--length', type=lambda x: int(x, 0))
        ap.add_argument('--symbols')
        ap.add_argument('--out')
        a = ap.parse_args(sys.argv[2:])
        text = listing(Exe(a.exe), a.offset, a.length, load_symbols(a.symbols))
        if a.out:
            open(a.out, 'w', encoding='utf-8').write(text)
        else:
            sys.stdout.write(text)
        return 0
    if len(sys.argv) > 1 and sys.argv[1] == 'obj':
        sys.stdout.write(obj_dump(Obj(sys.argv[2])))
        return 0
    if len(sys.argv) > 1 and sys.argv[1] == 'init':
        ap = argparse.ArgumentParser(prog='match_dos.py init')
        ap.add_argument('dir')
        ap.add_argument('exe')
        ap.add_argument('offset')
        ap.add_argument('routine')
        ap.add_argument('--symbols')
        ap.add_argument('--bcc', default='-mm')
        init(ap.parse_args(sys.argv[2:]))
        return 0
    if len(sys.argv) > 1 and sys.argv[1] == 'verify':
        return verify(sys.argv[2], sys.argv[3] if len(sys.argv) > 3 else game_exe())
    ap = argparse.ArgumentParser()
    ap.add_argument('--config', default='match.json')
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
    return check(a.config)


if __name__ == '__main__':
    sys.exit(main())
