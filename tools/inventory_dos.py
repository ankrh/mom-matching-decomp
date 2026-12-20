"""Instrument: lists the routines of a DOS WIZARDS.EXE build, segment by segment, with each
routine's extent, the evidence that it is one, its callers, its callees and the DS offsets it
addresses directly; read by agents choosing what to match next and by the user tracking
coverage.

    inventory_dos.py EXE [--version DIR] [--json FILE]

Code segments are the FBOV table's resident code entries (flags 1) and its overlaid entries; in
an executable without overlays, the frames of its relocated far calls below DGROUP (Resident).
Routines are found by recursive descent from:
  thunk    an overlay stub's thunk: every routine of an overlay that is called far
  far      the target of a far call (resident calls through MZ relocations, overlay calls through
           the table index)
  near     the target of a near call inside its segment
  farptr   a relocated far pointer outside any instruction that points into code, except those
           of the data's table of the program's segments (8-byte records of an offset below 16,
           a segment, a length in bytes and 1), which point at segments, not routines
  prologue `push bp; mov bp, sp` at the start of bytes no routine reaches
A routine's extent is the code reachable from its entry through jumps (not calls), cut at the
next entry in its segment. Indirect calls are not followed, so routines reached only through
code pointers built at run time, and frameless ones among them, may be missing: `uncovered`
counts each segment's bytes no routine reaches.

A routine is library code when libmatch_dos.py places a Borland library module there. The rest
are game code, and each has the signs of assembly its instructions show (asm_signs): a STRONG
one (an instruction Borland C does not emit), or no `push bp; mov bp, sp` at entry with any other
sign, makes it `asm`; only WEAK ones, or no frame alone, `maybe`; JUNK ones `junk?`, which
suggest data decoded as code.

With --version, routines listed in DIR/matches.json are marked matched and DIR/symbols.json
names them. A segment with an .ASM source there is whole and verified byte for byte, so what this
finds in it beyond the matched routines is data or a label inside one of them (inside_asm): it is
left out of the game code counted. The printed table has one line per segment, then the coverage of game code by
routines, bytes and instructions; --json writes every routine.
"""
import argparse
import json
import os
import re
import struct
import sys
from collections import defaultdict

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.join(_here, 'matching')]
from resolve_dos_overlays import Overlays  # noqa: E402
from match_dos import branch_target  # noqa: E402

PROLOGUE = b'\x55\x8B\xEC'
INTERRUPT_PROLOGUE = b'\x50\x53\x51\x52\x06\x1E\x56\x57\x55'    # a Borland C interrupt function
# Instructions no matched routine of this project has (Borland C 3.1, -mm -d): STRONG ones the
# compiler does not emit for C; WEAK ones it can (near functions, intrinsics such as
# geninterrupt or disable); JUNK ones a 1994 8086 program without floating point does not use.
STRING_OPS = {p + op + w for p in ('', 'rep ', 'repe ', 'repne ')
              for op in ('lods', 'stos', 'movs', 'scas', 'cmps', 'ins', 'outs') for w in 'bw'}
STRONG = {'string ops': STRING_OPS,
          'flag ops': {'cld', 'std', 'pushf', 'popf', 'clc', 'stc', 'cmc', 'lahf', 'sahf'},
          'loop ops': {'jcxz', 'loope', 'loopne', 'xlatb'},    # a sparse switch uses `loop`
          'far jmp': {'ljmp'},
          '186 ops': {'pusha', 'popa', 'enter', 'leave'},
          'bcd ops': {'daa', 'das', 'aaa', 'aas', 'aam', 'aad'},
          'asm encodings': set()}   # register to register with the direction bit clear (ASM_ENC)
WEAK = {'near ret': {'ret'}, 'int': {'int', 'into'}, 'cli/sti': {'cli', 'sti'},
        'in/out': {'in', 'out'}, 'lds': {'lds'}}
JUNK = {'386 prefix': set(), 'odd ops': {'bound', 'salc', 'ud0', 'ud2', 'bswap', 'shld', 'shrd',
                                          'femms', 'packuswb', 'packsswb', 'subps', 'hlt',
                                          'arpl', 'lock', 'wait'},
        'fpu': set()}
# Byte patterns of ASSEMBLY.md's kinds, which no compiled routine of this project has: the DS copy
# (`mov ax, ds; mov [bp+N], ax`), DS loaded from a register, ES loaded from one other than DX
# (Borland's far pointer returns come in DX:AX).
KINDS = {'DS copy': 'DS copy', 'DS switched': 'DS switched',
         'ES from a register': 'ES saved around a far access'}
# add, or, adc, sbb, and, sub, xor, cmp and mov register to register as Borland's inline assembler
# encodes them (`mov cx, ax` as 89 C1); its code generator sets the direction bit (8B C8)
ASM_ENC = {0x00, 0x01, 0x08, 0x09, 0x10, 0x11, 0x18, 0x19, 0x20, 0x21, 0x28, 0x29, 0x30, 0x31,
           0x38, 0x39, 0x88, 0x89}
DIRECT = re.compile(r'(?<![sc]s:)(?<!es:)\[0x([0-9a-f]+)\]')     # a DS operand with no register


class Resident:
    """An executable without overlays, in place of Overlays: everything is in the load module."""
    segnum = 0

    def __init__(self, path):
        self.data = d = open(path, 'rb').read()
        self.hdr = struct.unpack_from('<H', d, 0x08)[0] * 16
        self.load_end = len(d)

    def segments(self, relocs):
        """Its code segments, (index, frame base, start, end, False): the frames of the entry
        point and of relocated far calls below DGROUP, which the startup code loads first
        (`mov dx, DGROUP`), each ending at the next. With no table of the segments' lengths, a
        segment whose code runs past the next frame's paragraph is cut there."""
        d, hdr = self.data, self.hdr
        ip, cs = struct.unpack_from('<HH', d, 0x14)
        entry = hdr + cs * 16 + ip
        if d[entry] != 0xBA or entry + 1 not in relocs:
            raise ValueError('the entry point does not load DGROUP: not a Borland C program')
        code_end = hdr + struct.unpack_from('<H', d, entry + 1)[0] * 16
        frames = {cs} | {struct.unpack_from('<H', d, r)[0] for r in relocs
                         if r >= 3 and d[r - 3] == 0x9A and r < code_end}
        bases = sorted(b for b in (hdr + f * 16 for f in frames) if hdr <= b < code_end)
        return [(k, b, b, e, False) for k, (b, e) in enumerate(zip(bases, bases[1:] + [code_end]))]


class Inventory:
    def __init__(self, path, borland=None):
        from capstone import CS_ARCH_X86, CS_MODE_16, Cs
        self.md = Cs(CS_ARCH_X86, CS_MODE_16)
        self.borland = borland
        try:
            self.ov = ov = Overlays(path)
        except ValueError:                  # no FBOV: an executable without overlays
            self.ov = ov = Resident(path)
        self.d = d = ov.data
        n, tab = struct.unpack_from('<H', d, 0x06)[0], struct.unpack_from('<H', d, 0x18)[0]
        self.relocs = set()                 # file offsets of MZ-relocated segment words
        for k in range(n):
            o, s = struct.unpack_from('<HH', d, tab + 4 * k)
            self.relocs.add(ov.hdr + s * 16 + o)
        self.segs = []                      # (index, frame base, start, end, overlaid)
        if isinstance(ov, Resident):
            self.segs = ov.segments(self.relocs)
        prev_end = 0
        for k in sorted(range(ov.segnum), key=lambda k: ov.stub_file(k)):
            if ov.is_overlaid(k) or ov.table[k][2] != 1 or ov.table[k][1] <= 1:
                continue
            base = ov.stub_file(k)
            start = max(base, prev_end)
            end = base + ov.table[k][1]
            self.segs.append((k, base, start, end, False))
            prev_end = end
        self.stub_entry = {}                # stub thunk file offset -> overlay routine
        for k in range(ov.segnum):
            if ov.is_overlaid(k):
                base, size = ov.body(k)
                self.segs.append((k, base, base, base + size, True))
                for so, oo in ov.thunks(k):
                    self.stub_entry[ov.stub_file(k) + so] = base + oo
        self.segs.sort(key=lambda s: s[2])
        self.routines = {}                  # entry -> {'evidence', 'end', 'callees', 'callers'}

    def seg_of(self, at):
        for s in self.segs:
            if s[2] <= at < s[3]:
                return s
        return None

    def add(self, at, evidence, todo):
        if self.seg_of(at) is None:
            return False
        r = self.routines.get(at)
        if r is None:
            r = self.routines[at] = {'evidence': set(), 'end': None, 'callees': set(),
                                     'callers': set(), 'indirect': 0, 'data': set()}
            todo.append(at)
        r['evidence'].add(evidence)
        return True

    def far_target(self, pc, ins_at):
        """The file offset a `9A off:seg` at `ins_at` calls, or None."""
        off, seg = struct.unpack_from('<HH', self.d, ins_at + 1)
        if ins_at < self.ov.load_end:
            if ins_at + 3 not in self.relocs:
                return None
            t = self.ov.hdr + seg * 16 + off
            return self.stub_entry.get(t, t)
        return self.ov.resolve(seg, off).get('target')

    def walk(self, entry):
        """(end, calls, indirect calls, DS offsets, instructions) of the code reachable from
        `entry`; the instructions as (file offset, mnemonic, first byte)."""
        k, base, start, end, _o = self.seg_of(entry)
        decoded, todo, last = {}, [entry], entry
        calls, indirect, data = [], 0, set()
        while todo:
            pc = todo.pop()
            while start <= pc < end and pc not in decoded:
                ins = next(self.md.disasm(self.d[pc:pc + 16], 0), None)
                if ins is None:
                    break
                decoded[pc] = ins
                last = max(last, pc + ins.size)
                mn, b = ins.mnemonic, bytes(ins.bytes)
                ins.first = b[0]
                m = DIRECT.search(ins.op_str)
                if m:
                    data.add(int(m.group(1), 16))
                if mn in ('ret', 'retf', 'iret'):
                    break
                if mn in ('call', 'lcall'):
                    if b[0] == 0xE8:
                        rel = struct.unpack_from('<h', b, 1)[0]
                        calls.append(('near', base + ((pc - base + 3 + rel) & 0xFFFF)))
                    elif b[0] == 0x9A:
                        t = self.far_target(pc, pc)
                        if t is not None:
                            calls.append(('far', t))
                    else:
                        indirect += 1
                    pc += ins.size
                    continue
                if mn == 'ljmp' or b[0] == 0xEA:
                    break
                if mn == 'jmp' and b[:2] == b'\x2E\xFF':
                    # the bound is a `cmp reg, imm` among the instructions just before, which an
                    # earlier pass may have decoded when a branch jumps straight to this one
                    recent = [decoded[a] for a in sorted(a for a in decoded if pc - 20 <= a < pc)]
                    n = next((int(r.op_str.split(',')[1], 0) for r in reversed(recent[-5:])
                              if r.mnemonic == 'cmp' and ',' in r.op_str
                              and re.fullmatch(r'\s*(0x[0-9a-f]+|\d+)', r.op_str.split(',')[1])),
                             None)
                    disp = struct.unpack_from('<H', b, ins.size - 2)[0]
                    if n is not None and n < 256:
                        tab = base + disp
                        for j in range(n + 1):
                            todo.append(base + struct.unpack_from('<H', self.d, tab + 2 * j)[0])
                        if start <= tab < end:
                            last = max(last, tab + 2 * (n + 1))
                    break
                t = branch_target(ins)
                if t is not None:
                    todo.append(base + ((pc - base + t) & 0xFFFF))
                if mn == 'jmp':
                    break
                pc += ins.size
        ops = [(a, i.mnemonic, i.first) for a, i in sorted(decoded.items())]
        return last, calls, indirect, data, ops

    def segment_table(self):
        """Where the far pointers of the table of the program's segments lie: runs of at least
        four 8-byte records (offset below 16, relocated segment, length, 1)."""
        rec = {r - 2 for r in self.relocs
               if r - 2 >= 0 and self.d[r - 2] < 16 and self.d[r - 1] == 0
               and struct.unpack_from('<H', self.d, r + 4)[0] == 1}
        out = set()
        for at in rec:
            if at - 8 not in rec:           # the start of a run
                run = [at]
                while run[-1] + 8 in rec:
                    run.append(run[-1] + 8)
                if len(run) >= 4:
                    out.update(run)
        return out

    def farptrs(self):
        """Relocated far pointers that are not far-call operands, nor entries of the table of
        segments, and point into resident code."""
        out = []
        table = self.segment_table()
        for r in self.relocs:
            at = r - 2
            if at - 1 >= 0 and self.d[at - 1] == 0x9A or at in table:
                continue
            off, seg = struct.unpack_from('<HH', self.d, at)
            t = self.ov.hdr + seg * 16 + off
            t = self.stub_entry.get(t, t)
            s = self.seg_of(t)
            if s is not None and self.seg_of(at) is None:   # the pointer itself lies in data
                out.append(t)
        return out

    def run(self):
        todo = []
        for t in self.stub_entry.values():
            self.add(t, 'thunk', todo)
        for t in self.farptrs():
            self.add(t, 'farptr', todo)
        entry_ip, entry_cs = struct.unpack_from('<HH', self.d, 0x14)
        self.add(self.ov.hdr + entry_cs * 16 + entry_ip, 'entry', todo)
        while True:
            while todo:
                at = todo.pop()
                end, calls, indirect, data, ops = self.walk(at)
                r = self.routines[at]
                r['end'], r['indirect'], r['data'], r['ops'] = end, indirect, data, ops
                for kind, t in calls:
                    if self.add(t, kind, todo):
                        r['callees'].add(t)
            for at in self.gaps_with_prologue():
                self.add(at, 'prologue', todo)
            if not todo:
                break
        for at, r in self.routines.items():         # cut each extent at the next entry
            s = self.seg_of(at)
            nxt = min((e for e in self.routines if at < e < s[3]), default=s[3])
            r['end'] = min(r['end'], nxt)
            r['ops'] = [o for o in r['ops'] if at <= o[0] < r['end']]
            r['insns'] = len(r['ops'])
            for t in r['callees']:
                self.routines[t]['callers'].add(at)
        self.mark_library()
        for at, r in self.routines.items():
            r['asm'] = self.asm_signs(at)

    def mark_library(self):
        """Mark the routines that are Borland library code (libmatch_dos.py) in r['library']."""
        from libmatch_dos import library_routines, run
        self.library_found, self.library_report = run(self.d, self.borland)
        lib = library_routines(self.library_found, self.routines)
        for at, r in self.routines.items():
            r['library'] = lib.get(at)

    def asm_signs(self, at):
        """The signs that a routine was written in assembly, not compiled by Borland C: those of
        STRONG and WEAK the compiler never shows in this project's matched routines, and JUNK,
        which suggests data decoded as code."""
        r = self.routines[at]
        if r['library']:
            return []
        signs = set()
        if self.d[at:at + 3] != PROLOGUE and self.d[at:at + 9] != INTERRUPT_PROLOGUE:
            signs.add('no frame')
        d = self.d
        for a, mn, first in r['ops']:
            if mn == 'mov' and d[a] == 0x8C and d[a + 1] == 0xD8 and d[a + 2:a + 4] in (b'\x89\x46', b'\x89\x86'):
                signs.add('DS copy')
            elif mn == 'mov' and d[a] == 0x8E and 0xD8 <= d[a + 1] <= 0xDF:
                signs.add('DS switched')
            elif mn == 'mov' and d[a] == 0x8E and 0xC0 <= d[a + 1] <= 0xC7 and d[a + 1] != 0xC2:
                signs.add('ES from a register')
            elif d[a] in ASM_ENC and d[a + 1] >= 0xC0:
                signs.add('asm encodings')
            for kind, table in (('strong', STRONG), ('weak', WEAK), ('junk', JUNK)):
                for sign, mns in table.items():
                    if mn in mns or (sign == '386 prefix' and first in (0x66, 0x67)):
                        signs.add(sign)
            if mn.startswith('f') and mn not in ('fwait',):
                signs.add('fpu')
        return sorted(signs)

    def asm_verdict(self, at):
        """'asm' (a strong sign, or no frame with another sign), 'maybe' (only weak signs, or no
        frame alone: BCC -k- drops the frame of a routine with no parameters and no locals),
        'junk?' (data decoded as code) or ''."""
        s = set(self.routines[at]['asm'])
        if s & (set(STRONG) | set(KINDS)) or ('no frame' in s and len(s) > 1):
            return 'asm'
        if s & set(JUNK):
            return 'junk?'
        return 'maybe' if s else ''

    def covered(self, s):
        cov = bytearray(s[3] - s[2])
        for at, r in self.routines.items():
            if s[2] <= at < s[3] and r['end']:
                cov[at - s[2]:r['end'] - s[2]] = b'\x01' * (r['end'] - at)
        return cov

    def gaps_with_prologue(self):
        out = []
        for s in self.segs:
            cov = self.covered(s)
            code = self.d[s[2]:s[3]]
            i = code.find(PROLOGUE)
            while i >= 0:
                if not cov[i]:
                    out.append(s[2] + i)
                i = code.find(PROLOGUE, i + 1)
        return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('exe')
    ap.add_argument('--version')
    ap.add_argument('--json')
    a = ap.parse_args()
    inv = Inventory(a.exe)
    inv.run()
    matched, names, asm_segs = set(), {}, set()
    if a.version:
        asm_segs = {int(f[1:-4], 16) for f in os.listdir(a.version)
                    if re.fullmatch(r'S[0-9A-F]{5}\.ASM', f, re.I)}
        m = json.load(open(os.path.join(a.version, 'matches.json'), encoding='utf-8'))
        matched = {int(r['target'], 0) for r in m['routines']}
        sp = os.path.join(a.version, 'symbols.json')
        if os.path.exists(sp):
            names = {int(k, 0): v for k, v in json.load(open(sp, encoding='utf-8')).items()
                     if not k.startswith('ds:')}
    by_seg = defaultdict(list)
    for at in inv.routines:
        by_seg[inv.seg_of(at)[0]].append(at)
    print(f'{"seg":>4} {"kind":4} {"start":>6} {"size":>6} {"routines":>8} {"library":>7} '
          f'{"matched":>7} {"asm":>4} {"maybe":>5} {"junk?":>5} {"uncovered":>9}')
    tot = defaultdict(int)
    for s in inv.segs:
        k, _b, start, end, ovl = s
        unc = (end - start) - sum(inv.covered(s))
        rs = by_seg[k]
        lib = sum(1 for at in rs if inv.routines[at]['library'])
        mt = sum(1 for at in rs if at in matched)
        v = defaultdict(int)
        for at in rs:
            v[inv.asm_verdict(at)] += 1
        print(f'{k:4d} {"ovl" if ovl else "res":4} {start:06X} {end - start:6X} {len(rs):8d} '
              f'{lib:7d} {mt:7d} {v["asm"]:4d} {v["maybe"]:5d} {v["junk?"]:5d} {unc:9d}')
        tot['size'] += end - start
        tot['uncovered'] += unc
    inside_asm = {at for at, r in inv.routines.items()
                  if not r['library'] and at not in matched and inv.seg_of(at)[1] in asm_segs}
    game = [at for at, r in inv.routines.items() if not r['library'] and at not in inside_asm]
    done = [at for at in game if at in matched]
    size = {at: r['end'] - at for at, r in inv.routines.items()}
    ins = {at: r['insns'] for at, r in inv.routines.items()}
    verdict = defaultdict(list)
    for at in game:
        verdict[inv.asm_verdict(at)].append(at)
    print(f'{len(inv.segs)} code segments, {tot["size"]} bytes, {len(inv.routines)} routines, '
          f'{len(inv.routines) - len(game)} of them library code, {tot["uncovered"]} bytes '
          f'uncovered')
    print(f'game code: {len(game)} routines, {sum(size[a] for a in game)} bytes, '
          f'{sum(ins[a] for a in game)} instructions; matched {len(done)} routines '
          f'({100 * len(done) / len(game):.1f}%), {sum(size[a] for a in done)} bytes '
          f'({100 * sum(size[a] for a in done) / sum(size[a] for a in game):.1f}%), '
          f'{sum(ins[a] for a in done)} instructions '
          f'({100 * sum(ins[a] for a in done) / sum(ins[a] for a in game):.1f}%)')
    if inside_asm:
        print(f'left out: {len(inside_asm)} entries, {sum(size[a] for a in inside_asm)} bytes, in '
              f'segments written as .ASM files: data or labels inside their routines')
    for v in ('asm', 'maybe', 'junk?'):
        print(f'{v:5} {len(verdict[v]):4d} game routines, {sum(size[a] for a in verdict[v])} bytes')
    missing = matched - set(inv.routines)
    if missing:
        print('matched routines the inventory does not find: '
              + ', '.join(f'{m:X}' for m in sorted(missing)))
    if a.json:
        out = []
        for at in sorted(inv.routines):
            r = inv.routines[at]
            s = inv.seg_of(at)
            out.append({'at': f'0x{at:X}', 'name': names.get(at, f'FUN_{at:05X}'),
                        'seg': s[0], 'overlay': s[4], 'size': r['end'] - at,
                        'evidence': sorted(r['evidence']), 'matched': at in matched,
                        'library': r['library'], 'inside_asm': at in inside_asm,
                        'asm': inv.asm_verdict(at),
                        'asm_signs': r['asm'], 'instructions': r['insns'],
                        'indirect_calls': r['indirect'],
                        'globals': [f'ds:0x{g:X}' for g in sorted(r['data'])],
                        'callers': [f'0x{c:X}' for c in sorted(r['callers'])],
                        'callees': [f'0x{c:X}' for c in sorted(r['callees'])]})
        json.dump(out, open(a.json, 'w', encoding='utf-8'), indent=1)
    return 0


if __name__ == '__main__':
    sys.exit(main())
