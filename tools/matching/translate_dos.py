"""Translates a code segment of a DOS executable (WIZARDS.EXE, MAGIC.EXE or ITEMMAKE.EXE) that was
written in assembly into TASM 3.1
source, assembles it, and checks every line against the executable's bytes; read by agents
reconstructing a version's .ASM segments.

    translate_dos.py EXE SEGMENT... --version DIR --out DIR [--integrate]

SEGMENT is the file offset (hex) of the segment's start (its frame for a resident segment, its
body for an overlaid one), as in the source file's name (S, M or I and the offset, AGENTS.md:
Names). For each, DIR/<NAME>/ gets <NAME>.ASM, a matches.json listing its routines, a copy of the
version's symbols.json with their names and the verify output (verify.txt). With --integrate, a segment whose routines all verify is added to the
version: its .ASM file, its routines in matches.json (with the TASM options, "tasm") and the names
it uses in symbols.json. Decide first, from ASSEMBLY.md's evidence, that the segment was written in
assembly: the translation matches C code just as well.

Code is decoded from the inventory's routines (inventory_dos.py), following branches, near calls
and jump tables (`jmp cs:[bx+T]` after `cmp bx, N`): first those that are called, then those found
by a prologue, then orphans (a gap after a ret or jmp that starts with a push, holds a
relocation or is an offset a `mov` loads into a word, and decodes to code ending in a ret or jmp), then those found only by a far pointer,
and orphans again. An entry inside an instruction is dropped; one without call evidence is dropped
when its code overlaps other code or holds instructions the program never uses (data); a called
one that starts with zero bytes is a far label in data. Bytes nothing reaches are written as `db`.

Far calls name their targets from the symbols (else FUN_<file offset>), and relocated segment words
DGROUP, the segment itself or `seg` of another; direct DS operands with no register name
g_<offset> while the routine has not changed DS; `cs:` operands, branches into an instruction
(label+n), jump tables and an 81-form immediate that TASM would have written in the 83 form (an
`offset`) name labels of the segment. TASM writes a far call to a routine of its own segment as
`push cs; call near`, with a `nop` after it when the routine comes later (TASM has only reserved 5
bytes on its one pass); the translator writes `call NAME` or `call far ptr NAME` for those.

A line whose assembled bytes differ from the executable's (fixup fields aside), or that TASM
rejects, is tried in another spelling (`xchg b, a`), then rewritten as `db` with the instruction in
a comment and listed in the report: those lines are left for an agent. Lengths are settled first,
since a wrong length moves every branch across it.
"""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys

_here = os.path.dirname(os.path.abspath(__file__))
WORD_REGS = {'ax', 'bx', 'cx', 'dx', 'si', 'di', 'bp', 'sp'}
sys.path[:0] = [_here, os.path.dirname(_here)]
from match_dos import Exe, Obj, game_exe, branch_target, candidate_fields, compile_candidate  # noqa: E402
from inventory_dos import JUNK, Inventory  # noqa: E402
from version_dos import Manifest, Symbols, data_name, file_stem, fun_name, version_path  # noqa: E402

TASM = '/ml'                        # the options a version's .ASM files are assembled with
TASM_OPTS = TASM + ' /l'            # and a listing, to check each line
STRONG_EVIDENCE = {'far', 'near', 'thunk', 'entry'}
STRING = re.compile(r'^(rep |repe |repne )?(movs|stos|lods|scas|cmps|ins|outs)([bw])$')
HEXNUM = re.compile(r'0x([0-9a-f]+)')
CS_REF = re.compile(r'cs:\[([a-z+]*?)\+?([0-9A-F]+h|\d+)\]')


def parse_num(t):
    return int(t[:-1], 16) if t.endswith('h') else int(t)


def tasm_num(v):
    s = f'{v:X}'
    return (('0' + s) if s[0] in 'ABCDEF' else s) + 'h' if v > 9 else str(v)


def tasm_text(op):
    """Capstone's operand text in TASM syntax: hex numbers, no spaces in addresses."""
    op = HEXNUM.sub(lambda m: tasm_num(int(m.group(1), 16)), op)
    op = re.sub(r'\[([^\]]*)\]', lambda m: '[' + m.group(1).replace(' ', '') + ']', op)
    op = re.sub(r'(^|, )ptr (?=(?:[cdes]s:)?\[)', r'\1dword ptr ', op)      # les/lds: capstone prints "ptr ["
    return op


class Segment:
    def __init__(self, exe, inv, segment, version):
        self.exe, self.inv = exe, inv
        self.d = self.exe.d
        seg = next((s for s in self.inv.segs if s[1] == segment), None)
        if seg is None:
            raise SystemExit(f'no code segment starts at 0x{segment:X}')
        self.k, self.base, self.start, self.end, self.overlaid = seg
        self.symbols = Symbols(os.path.join(version, 'symbols.json')).of(exe.name)
        self.stem = file_stem(exe.name, self.base)
        self.report = []

    # -----------------------------------------------------------------------------------------
    # Decoding

    def name(self, at):
        return '_' + self.symbols.get(('code', at), fun_name(self.exe.name, at))

    def data_name(self, off):
        return '_' + self.symbols.get(('ds', off), data_name(self.exe.name, off))

    def decode(self):
        from capstone import CS_ARCH_X86, CS_MODE_16, Cs
        md = Cs(CS_ARCH_X86, CS_MODE_16)
        rs = {at: r for at, r in self.inv.routines.items() if self.start <= at < self.end}
        lib = [at for at, r in rs.items() if r['library']]
        if lib:
            raise SystemExit('the segment holds library code at '
                             + ', '.join(f'0x{a:X}' for a in lib))
        strong = sorted(at for at, r in rs.items() if r['evidence'] & STRONG_EVIDENCE)
        weak = sorted(at for at in set(rs) - set(strong) if rs[at]['evidence'] != {'farptr'})
        farptr = sorted(set(rs) - set(strong) - set(weak))     # often inside an instruction
        self.ins, self.owner, self.tables = {}, {}, {}   # tables: start -> (entries)
        self.labels, self.entries, self.data_entries = set(), [], []
        for group in (strong, weak, 'orphans', farptr, 'orphans'):
            if group == 'orphans':
                self.orphans(md)
                continue
            for at in group:
                if at in self.entries:
                    continue
                if at in self.owner and self.owner[at] != at:
                    self.report.append(f'dropped entry 0x{at:X} ({", ".join(sorted(rs[at]["evidence"]))}): '
                                       f'inside the instruction at 0x{self.owner[at]:X}')
                    continue
                if group is not strong and at in self.owner:
                    self.report.append(f'dropped entry 0x{at:X} ({", ".join(sorted(rs[at]["evidence"]))}): '
                                       f'inside the code of another routine')
                    continue
                saved = (dict(self.ins), dict(self.owner), dict(self.tables), set(self.labels),
                         list(self.entries), len(self.report))
                self.entries.append(at)
                clean = self.walk(md, at)
                zeros = self.d[at:at + 2] == b'\0\0'
                if group is not strong and (not clean or self.junk(saved[0])) or zeros:
                    self.ins, self.owner, self.tables, self.labels, self.entries, n = saved
                    del self.report[n:]
                    ev = ", ".join(sorted(rs[at]["evidence"]))
                    if group is not strong:
                        self.report.append(f'dropped entry 0x{at:X} ({ev}): its code overlaps other '
                                           f'code or is data')
                    else:
                        self.report.append(f'entry 0x{at:X} ({ev}) holds zero bytes, not code: a '
                                           f'label in data')
                        self.data_entries.append(at)
        self.entries.sort()
        for at in [e for e in self.entries if e not in self.ins]:
            self.report.append(f'dropped entry 0x{at:X}: not the start of an instruction')
            self.entries.remove(at)
        self.alias, self.data_labels = {}, set()   # branch target -> (anchor, addend)
        for pc, ins in self.ins.items():
            t = branch_target(ins)
            if t is None:
                continue
            tgt = self.base + ((pc - self.base + t) & 0xFFFF)
            if not self.start <= tgt < self.end or tgt in self.ins or tgt in self.entries:
                continue
            anchor = self.owner.get(tgt, tgt)
            self.labels.add(anchor)
            self.alias[tgt] = (anchor, tgt - anchor)
        self.offsets = {}                           # instruction -> label its immediate is
        for pc, ins in self.ins.items():
            b = bytes(ins.bytes)
            if b[0] == 0x81 and len(b) >= 4 and (b[1] >> 6 == 3 or ins.size == 4):
                v = struct.unpack_from('<h', b, len(b) - 2)[0]
                at = self.base + (v & 0xFFFF)
                if -128 <= v < 128 and self.start <= at < self.end:   # TASM would use 83
                    anchor = self.owner.get(at, at)
                    self.labels.add(anchor)
                    if anchor not in self.ins:
                        self.data_labels.add(anchor)
                    self.offsets[pc] = (anchor, at - anchor)
        self.cs_refs = {}                               # instruction -> (anchor, addend)
        for pc, ins in self.ins.items():
            m = CS_REF.search(tasm_text(ins.op_str))
            at = self.base + parse_num(m.group(2)) if m else None
            if at is None or not self.start <= at < self.end:
                continue
            anchor = self.owner.get(at, at)
            if anchor not in self.ins and anchor not in self.tables:
                anchor = at                             # a data byte: label it
                self.data_labels.add(at)
            self.labels.add(anchor)
            self.cs_refs[pc] = (anchor, at - anchor)

    def pointed(self):
        """The segment offsets that a decoded `mov` loads as a word immediate (into a word
        register or a word of memory): possible code pointers, such as an interrupt handler's."""
        out = set()
        for ins in self.ins.values():
            m = re.fullmatch(r'(\w+|word ptr .*), (0x[0-9a-f]+|\d+)', ins.op_str)
            if ins.mnemonic == 'mov' and m and (m.group(1) in WORD_REGS or m.group(1).startswith('word')):
                out.add(int(m.group(2), 0))
        return out

    def orphans(self, md):
        """Routines no call reaches: a gap after a ret or jmp that starts with a push, holds a
        relocation or is an offset a `mov` loads (pointed), and decodes to code that ends in a
        ret or jmp without overlapping."""
        ends = ('ret', 'retf', 'iret', 'jmp', 'ljmp')
        found = True
        while found:
            found = False
            pointed = self.pointed()
            for pc in range(self.start + 1, self.end):
                if pc in self.owner or pc - 1 not in self.owner:
                    continue
                last = self.ins.get(self.owner[pc - 1])
                if last is None or last.mnemonic not in ends:
                    continue
                gap = pc
                while gap < self.end and gap not in self.owner:
                    gap += 1
                push = self.d[pc] in (0x06, 0x1E, 0x50, 0x51, 0x52, 0x53, 0x55, 0x56, 0x57, 0x9C)
                if not push and pc - self.base not in pointed \
                        and not any(a in self.exe.relocs for a in range(pc, gap)):
                    continue
                saved = (dict(self.ins), dict(self.owner), dict(self.tables), set(self.labels),
                         list(self.entries), len(self.report))
                self.entries.append(pc)
                new = set()
                if self.walk(md, pc) and not self.junk(saved[0]):
                    new = set(self.ins) - set(saved[0])
                if new and all(a < gap for a in new) \
                        and any(self.ins[a].mnemonic in ends for a in new):
                    self.report.append(f'orphan routine at 0x{pc:X}: no call reaches it')
                    found = True
                    break
                self.ins, self.owner, self.tables, self.labels, self.entries, n = saved
                del self.report[n:]

    def junk(self, before):
        """Whether the instructions decoded since `before` hold ones a 1994 8086 program does not
        use (inventory_dos.py's JUNK): data decoded as code."""
        odd = JUNK['odd ops']
        return any(self.ins[a].mnemonic in odd or self.ins[a].mnemonic.startswith('f')
                   and self.ins[a].mnemonic != 'fwait' for a in set(self.ins) - set(before))

    def walk(self, md, entry):
        """Decode from entry; False when its code overlaps code decoded before."""
        todo, clean = [entry], True
        while todo:
            pc = todo.pop()
            while self.start <= pc < self.end and pc not in self.ins:
                ins = next(md.disasm(self.d[pc:pc + 16], pc), None)
                if ins is None or pc + ins.size > self.end:
                    break
                hit = next((a for a in range(pc, pc + ins.size) if a in self.owner), None)
                if hit is not None:
                    self.report.append(f'code at 0x{pc:X} overlaps the instruction at '
                                       f'0x{self.owner[hit]:X}')
                    clean = False
                    break
                self.ins[pc] = ins
                for a in range(pc, pc + ins.size):
                    self.owner[a] = pc
                mn, b = ins.mnemonic, bytes(ins.bytes)
                if mn in ('ret', 'retf', 'iret') or mn == 'ljmp':
                    break
                if b[:2] == b'\x2E\xFF' and mn in ('jmp', 'call'):
                    self.jump_table(pc, ins, todo)
                    if mn == 'jmp':
                        break
                    pc += ins.size
                    continue
                t = branch_target(ins)
                if t is not None:
                    tgt = self.base + ((pc - self.base + t) & 0xFFFF)
                    if mn == 'call':
                        if not self.start <= tgt < self.end:
                            self.report.append(f'near call at 0x{pc:X} leaves the segment')
                        elif tgt not in self.entries:
                            self.entries.append(tgt)
                            todo.append(tgt)
                    else:
                        self.labels.add(tgt)
                        todo.append(tgt)
                if mn == 'jmp':
                    break
                pc += ins.size
        return clean

    def jump_table(self, pc, ins, todo):
        """A `jmp/call cs:[reg+T]`: its entries, bounded by a `cmp reg, N` just before."""
        recent = [self.ins[a] for a in sorted(a for a in self.ins if pc - 20 <= a < pc)][-5:]
        n = next((int(r.op_str.split(',')[1], 0) for r in reversed(recent)
                  if r.mnemonic == 'cmp' and ',' in r.op_str
                  and re.fullmatch(r'\s*(0x[0-9a-f]+|\d+)', r.op_str.split(',')[1])), None)
        disp = struct.unpack_from('<H', bytes(ins.bytes), ins.size - 2)[0]
        tab = self.base + disp
        if n is None or n >= 256 or not self.start <= tab < self.end:
            self.report.append(f'jump table at 0x{ins.address:X}: no bound found')
            return
        k = n + 1
        entries = []
        for j in range(k):
            t = self.base + struct.unpack_from('<H', self.d, tab + 2 * j)[0]
            entries.append(t)
            self.labels.add(t)
            todo.append(t)
        self.tables[tab] = entries
        self.labels.add(tab)
        for a in range(tab, tab + 2 * k):
            self.owner[a] = tab

    # -----------------------------------------------------------------------------------------
    # Writing

    def label(self, at):
        if at in self.entries:
            return self.name(at)
        if at in self.alias and self.alias[at][1]:
            anchor, add = self.alias[at]
            return f'{self.label(anchor)}+{add}'
        return f'L{at:05X}'

    def distance(self, at):
        """FAR when the routine returns with retf (or is called far), else NEAR."""
        nxt = min((e for e in self.entries if e > at), default=self.end)
        rets = {self.ins[a].mnemonic for a in self.ins if at <= a < nxt}
        if 'retf' in rets:
            return 'FAR'
        if 'ret' in rets:
            return 'NEAR'
        ev = self.inv.routines.get(at, {}).get('evidence', set())
        return 'FAR' if ev & {'far', 'thunk', 'farptr'} else 'NEAR'

    def lines(self):
        """[(file offset, length, text, kind)] for the whole segment; kind is 'code', 'db',
        'proc' or 'endp'."""
        self.dist = {e: self.distance(e) for e in self.entries}
        self.i386 = any(x in (0x66, 0x67) for ins in self.ins.values() for x in bytes(ins.bytes)[:-1])
        self.ext_far, self.ext_data, self.data_at = {}, {}, {}   # name -> address, size
        out, pc, cur, ds_changed = [], self.start, None, False
        while pc < self.end:
            if pc in self.entries:
                if cur is not None:
                    out.append((pc, 0, f'{self.name(cur)} ENDP', 'endp'))
                cur, ds_changed = pc, False
                out.append((pc, 0, f'{self.name(pc)} PROC {self.dist[pc]}', 'proc'))
            elif pc in self.data_entries:
                out.append((pc, 0, f'{self.name(pc)} LABEL FAR', 'label'))
            elif pc in self.labels:
                if pc in self.tables:
                    out.append((pc, 0, f'{self.label(pc)} LABEL WORD', 'label'))
                elif pc in self.data_labels and pc not in self.ins and pc not in self.alias:
                    out.append((pc, 0, f'{self.label(pc)} LABEL BYTE', 'label'))
                else:
                    out.append((pc, 0, f'{self.label(pc)}:', 'label'))
            if pc in self.tables:
                for t in self.tables[pc]:
                    out.append((pc, 2, f'dw      {self.label(t)}', 'code'))
                    pc += 2
                continue
            if pc in self.ins:
                n, text, ds_changed = self.instruction(pc, ds_changed)
                out.append((pc, n, text, 'code'))
                pc += n
                continue
            run = pc + 1
            while run < self.end and run not in self.ins and run not in self.tables \
                    and run not in self.entries and run not in self.labels \
                    and run not in self.data_entries and run - pc < 8:
                run += 1
            out.append((pc, run - pc, self.db(pc, run - pc), 'db'))
            if any(a in self.exe.relocs for a in range(pc, run)):
                self.report.append(f'unreached bytes at 0x{pc:X} hold a relocation')
            pc = run
        if cur is not None:
            out.append((self.end, 0, f'{self.name(cur)} ENDP', 'endp'))
        return out

    def db(self, at, n, comment=''):
        text = 'db      ' + ', '.join(tasm_num(b) for b in self.d[at:at + n])
        return text + (f'      ; {comment}' if comment else '')

    def instruction(self, pc, ds_changed):
        """(bytes covered, TASM text, DS changed after it) of the instruction at pc."""
        ins = self.ins[pc]
        mn, op, b = ins.mnemonic, ins.op_str, bytes(ins.bytes)
        if re.match(r'(mov ds|lds|pop ds)', f'{mn} {op}'):
            ds_changed = mn != 'pop'
        # TASM's far call to a routine of its own segment
        if b == b'\x0E' and pc + 1 in self.ins and self.d[pc + 1] == 0xE8:
            call = self.ins[pc + 1]
            tgt = self.base + ((pc + 1 - self.base + 3 + struct.unpack_from('<h', bytes(call.bytes), 1)[0]) & 0xFFFF)
            if tgt in self.entries and self.dist.get(tgt) == 'FAR':
                nop = pc + 4 in self.ins and self.d[pc + 4] == 0x90 and pc + 4 not in self.labels \
                    and pc + 4 not in self.entries
                if nop and tgt > pc:
                    return 5, f'call    far ptr {self.name(tgt)}', ds_changed
                if not nop and tgt < pc:
                    return 4, f'call    {self.name(tgt)}', ds_changed
        if b[0] in (0x9A, 0xEA) and len(b) == 5:
            t = self.exe.far_target(pc, pc + 1)
            if t is None:
                return len(b), self.db(pc, len(b), f'{mn} {op}: unresolved'), ds_changed
            if self.start <= t < self.end:
                self.report.append(f'far call into its own segment at 0x{pc:X}')
                return len(b), self.db(pc, len(b), f'{mn} {op}'), ds_changed
            self.ext_far[self.name(t)] = t
            return len(b), f'{"call" if b[0] == 0x9A else "jmp"}    {self.name(t)}', ds_changed
        relocated = [a for a in range(pc, pc + len(b)) if a in self.exe.relocs]
        if relocated:
            frame = self.exe.ov.hdr + struct.unpack_from('<H', self.d, relocated[0])[0] * 16
            expr = self.segment_expr(frame)
            if expr is None or relocated != [pc + len(b) - 2] or ',' not in op:
                self.report.append(f'relocation in {mn} {op} at 0x{pc:X} not handled')
                return len(b), self.db(pc, len(b), f'{mn} {op}'), ds_changed
            dest = tasm_text(op.rsplit(',', 1)[0])
            return len(b), f'{mn:7} {dest}, {expr}', ds_changed
        t = branch_target(ins)
        if t is not None:
            tgt = self.base + ((pc - self.base + t) & 0xFFFF)
            lab = self.label(tgt)
            if mn == 'call':
                if tgt in self.entries and self.dist[tgt] == 'FAR':
                    return len(b), f'call    near ptr {lab}', ds_changed
                return len(b), f'call    {lab}', ds_changed
            if mn == 'jmp':
                if b[0] == 0xEB:
                    return len(b), f'jmp     short {lab}', ds_changed
                return len(b), f'jmp     near ptr {lab}', ds_changed
            return len(b), f'{mn:7} {"short " if self.i386 else ""}{lab}', ds_changed
        m = STRING.match(mn)
        if m:
            seg = re.search(r'\b([cdes]s):\[si\]', op)
            if any(x in (0x26, 0x2E, 0x36, 0x3E) for x in b[:-1]) or (seg and seg.group(1) != 'ds'):
                return len(b), self.db(pc, len(b), f'{mn} {op}'), ds_changed
            return len(b), mn, ds_changed
        if b in (b'\x98', b'\x99'):                    # capstone prints cwde/cdq here
            return 1, 'cbw' if b == b'\x98' else 'cwd', ds_changed
        if mn == 'xlatb':
            return len(b), 'xlat', ds_changed
        if mn == 'int3':                               # TASM writes CC as int 3
            return len(b), 'int     3', ds_changed
        if mn in ('lcall', 'ljmp'):
            mn = mn[1:]
            op = op.replace('ptr', 'dword ptr') if 'dword' not in op else op
        if mn in ('rol', 'ror', 'rcl', 'rcr', 'shl', 'sal', 'shr', 'sar') and ',' not in op:
            op += ', 1'
        k = next((j for j, x in enumerate(b) if x not in (0x26, 0x2E, 0x36, 0x3E)), 0)
        if b[k] == 0xFF and (b[k + 1] >> 3) & 7 in (2, 3, 4, 5) and b[k + 1] >> 6 != 3:
            far = (b[k + 1] >> 3) & 7 in (3, 5)         # FF /3, /5: through a far pointer
            mn = 'call' if (b[k + 1] >> 3) & 7 in (2, 3) else 'jmp'
            op = re.sub(r'^(?:[a-z]+ )?ptr ', '', op)
            op = ('dword ptr ' if far else 'word ptr ') + op
        text = tasm_text(op)
        if pc in self.offsets:
            anchor, add = self.offsets[pc]
            text = text.rsplit(',', 1)[0] + f', offset {self.label(anchor)}' + (f'+{add}' if add else '')
        cs_ref = CS_REF.search(text)
        if cs_ref and pc in self.cs_refs:
            anchor, add = self.cs_refs[pc]
            regs = cs_ref.group(1).rstrip('+')
            text = text.replace(cs_ref.group(0), f'cs:{self.label(anchor)}'
                                + (f'+{add}' if add else '') + (f'[{regs}]' if regs else ''))
        direct = re.search(r'(?<![a-z]:)\[([0-9A-F]+h|\d+)\]', text)
        if direct:
            off = int(direct.group(1).rstrip('h'), 16 if direct.group(1).endswith('h') else 10)
            if not ds_changed:
                nm = self.data_name(off)
                size = re.search(r'(byte|word|dword) ptr ' + re.escape(direct.group(0)), text)
                self.ext_data.setdefault(nm, size.group(1).upper() if size else 'WORD')
                self.data_at[nm] = off
                text = text.replace(direct.group(0), nm)
            else:
                text = text.replace(direct.group(0), 'ds:' + direct.group(0))
        if mn in ('ret', 'retf'):
            far = self.dist_of(pc) == 'FAR'
            mn = {('ret', True): 'retn', ('retf', True): 'ret'}.get((mn, far), mn)
        return len(b), f'{mn:7} {text}'.rstrip(), ds_changed

    def segment_expr(self, frame):
        """The TASM expression for the segment whose frame (file offset) a relocated word
        names: DGROUP, this segment, or `seg` of the first routine of another."""
        if frame == self.exe.ds:
            return 'DGROUP'
        if frame == self.base:
            return f'{self.stem}_TEXT'
        seg = next((s for s in self.inv.segs if s[1] == frame and not s[4]), None)
        first = min((a for a in self.inv.routines if seg and seg[2] <= a < seg[3]), default=None)
        if first is None:
            return None
        self.ext_far[self.name(first)] = first
        return f'seg {self.name(first)}'

    def dist_of(self, pc):
        e = max((e for e in self.entries if e <= pc), default=None)
        return self.dist.get(e, 'NEAR')

    def source(self, lines, fallback):
        """The .ASM text, and {source line number: index into lines}."""
        name = self.stem
        head = [f'; Segment at file offset 0x{self.base:X}, written in assembly (ASSEMBLY.md: TASM '
                f'segments).', '']
        for nm in sorted(self.ext_far):
            head.append(f'        EXTRN   {nm}:FAR')
        use = ' USE16' if self.i386 else ''
        if self.i386:
            head = head[:1] + ['        .386'] + head[1:]
        head += ['', 'DGROUP  GROUP   _DATA', f'_DATA   SEGMENT WORD PUBLIC{use} \'DATA\'']
        for nm, size in sorted(self.ext_data.items()):
            head.append(f'        EXTRN   {nm}:{size}')
        head += ['_DATA   ENDS', '']
        align = 'BYTE' if (self.start - self.base) % 2 else 'WORD'   # an odd start: not WORD
        head += [f'{name}_TEXT SEGMENT {align} PUBLIC{use} \'CODE\'',
                 f'        ASSUME  CS:{name}_TEXT, DS:DGROUP']
        pubs = [self.name(e) for e in sorted(self.entries + self.data_entries)]
        for i in range(0, len(pubs), 5):
            head.append('        PUBLIC  ' + ', '.join(pubs[i:i + 5]))
        text, where = head + [''], {}
        for i, (at, n, line, kind) in enumerate(lines):
            if kind in ('proc', 'endp'):
                text.append(line)
                if kind == 'endp':
                    text.append('')
                continue
            if kind == 'label':
                text.append(line)
                continue
            if i in fallback:
                options = alternatives(line) + [self.db(at, n, lines[i][2])]
                line = options[min(fallback[i], len(options)) - 1]
            where[len(text) + 1] = i
            text.append('        ' + line)
        text.append(f'{name}_TEXT ENDS')
        text.append('        END')
        return '\n'.join(text) + '\n', where


# ---------------------------------------------------------------------------------------------
# Assembling and checking

def alternatives(line):
    """Other spellings of a line that TASM encodes differently: `xchg a, b` as `xchg b, a`."""
    m = re.fullmatch(r'xchg\s+(\w+), (\w+)', line.strip())
    return [f'xchg    {m.group(2)}, {m.group(1)}'] if m else []


LST_LINE = re.compile(r'^\s*(\d+)\s+([0-9A-F]{4})\s+((?:[0-9A-F]+[a-z]*\s?)+)')


def listing_bytes(lst):
    """[(assembled offset, length)] of the listing's lines that emit bytes, in order. TASM
    numbers listing lines, not source lines: a line whose bytes wrap continues on a numbered line
    with no offset. Columns (tabs at 8): number 0-7, offset 8-11, bytes 14-39, source from 40."""
    out = []
    for raw in lst.splitlines():
        parts = raw.split('\t')
        if len(parts) < 2 or not re.fullmatch(r'\s*\d+', parts[0]):
            continue
        m = re.match(r'^\s*([0-9A-F]{4}|[0-9A-F]{8})(?:  (.*))?$', parts[1])
        field = [(m.group(2) or '') if m else parts[1]]
        for p in parts[2:]:                     # bytes that ran past a tab stop ("00+")
            if p.strip() and not re.fullmatch(r'(?:[0-9A-F]{2,8}[a-z]*\+? ?)+', p.strip()):
                break
            field.append(p)
        groups = re.findall(r'\b([0-9A-F]{2,8})[a-z]*\+?', ' '.join(field))
        if not groups or (not m and not re.fullmatch(r'[\s0-9A-Fa-z+]*', parts[1])):
            continue
        n = sum(len(g) // 2 for g in groups)
        if m:
            out.append((int(m.group(1), 16), n))
        elif out:
            out[-1] = (out[-1][0], out[-1][1] + n)
    return out


def assemble(seg, lines, outdir, fallback):
    src, where = seg.source(lines, fallback)
    name = seg.stem
    work = os.path.join(outdir, 'asm')     # not src/: outdir is checked as a flat version
    os.makedirs(work, exist_ok=True)
    for f in os.listdir(work):
        os.remove(os.path.join(work, f))
    open(os.path.join(work, name + '.ASM'), 'w', newline='\r\n').write(src)
    built, err = compile_candidate({'tasm': TASM_OPTS, 'src': 'asm'}, outdir, cache=False)
    build = os.path.join(outdir, 'build')
    out = open(os.path.join(build, 'OUT.TXT'), encoding='latin1').read() \
        if os.path.exists(os.path.join(build, 'OUT.TXT')) else ''
    errors = {int(m.group(1)) for m in re.finditer(r'\*\*Error\*\* \S+\((\d+)\)', out)}
    if errors:
        return src, where, None, [where[e] for e in errors if e in where], out
    if err:
        return src, where, None, None, err
    obj = Obj(built[0][0])
    lst = open(os.path.join(build, name + '.LST'), encoding='latin1').read()
    return src, where, (obj, listing_bytes(lst)), [], out


def mismatches(seg, lines, where, obj, placed):
    code_seg = next(k for k, s in enumerate(obj.segs) if s and s['class'] == 'CODE')
    data = obj.segs[code_seg]['data']
    fields = candidate_fields(obj, code_seg, 0, len(data), code_seg=False)
    masked = set()
    for o, f in fields.items():
        masked.update(range(o, o + f['size']))
    order = [where[num] for num in sorted(where)]
    if len(order) != len(placed):
        raise SystemExit(f'the listing has {len(placed)} lines with bytes, the source {len(order)}')
    sized = [i for i, (_off, ln) in zip(order, placed) if ln != lines[i][1]]
    if sized:               # fix lengths first: a wrong length moves every branch across it
        return sized
    return [i for i, (off, _ln) in zip(order, placed)
            if any(data[off + j] != seg.d[lines[i][0] + j]
                   for j in range(lines[i][1]) if off + j not in masked)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('exe')
    ap.add_argument('segments', nargs='+', type=lambda x: int(x, 16))
    ap.add_argument('--version', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--integrate', action='store_true')
    a = ap.parse_args()
    a.exe = game_exe(a.exe)
    exe, inv = Exe(a.exe), Inventory(a.exe)
    inv.run()
    failed = 0
    for segment in a.segments:
        outdir = os.path.join(os.path.abspath(a.out), file_stem(exe.name, segment))
        try:
            failed |= translate(exe, inv, a.exe, segment, a.version, outdir, a.integrate)
        except SystemExit as e:
            print(f'{file_stem(exe.name, segment)}: {e}')
            failed = 1
    return failed


def translate(exe, inv, exe_path, segment, version, outdir, integrate=False):
    seg = Segment(exe, inv, segment, version)
    seg.decode()
    lines = seg.lines()
    fallback = {}                       # line -> attempts: its alternatives, then db
    for _round in range(12):
        src, where, built, bad, out = assemble(seg, lines, outdir, fallback)
        if bad is None or (built is None and not bad):
            print(out)
            return 1
        if built is not None:
            bad = mismatches(seg, lines, where, *built)
        if not bad:
            break
        for i in bad:
            fallback[i] = fallback.get(i, 0) + 1
    name = seg.stem
    fallback = {i for i, k in fallback.items() if k > len(alternatives(lines[i][2]))}
    shutil.copy2(os.path.join(outdir, 'asm', name + '.ASM'), outdir)
    syms = name_segment(seg, Symbols(os.path.join(version, 'symbols.json')))
    syms.save(os.path.join(outdir, 'symbols.json'))
    Manifest(outdir, {'bcc': '-mm -d', 'tasm': TASM,
              exe.name: {name + '.ASM': [seg.name(e)[1:] for e in seg.entries]}}).save()
    for i in sorted(fallback):
        at, _n, text, _k = lines[i]
        seg.report.append(f'written as db at 0x{at:X}: {text}')
    unreached = sum(n for _a, n, _t, k in lines if k == 'db')
    print(f'{name}.ASM: {len(seg.entries)} routines, {len(seg.ins)} instructions, '
          f'{unreached} unreached bytes, {len(fallback)} lines as db')
    for r in seg.report:
        print('  ' + r)
    v = subprocess.run([sys.executable, os.path.join(_here, 'match_dos.py'), 'verify', outdir, exe_path],
                       capture_output=True, text=True)
    open(os.path.join(outdir, 'verify.txt'), 'w', encoding='utf-8').write(v.stdout + v.stderr)
    print((v.stdout.strip().splitlines() or ['verify printed nothing'])[-1])
    if integrate and v.returncode == 0:
        add_to_version(seg, version, os.path.join(outdir, name + '.ASM'))
        print(f'  added to {version}')
    return v.returncode


def name_segment(seg, syms):
    """syms with the names the segment's source uses at their addresses in its executable, where
    no other name has one there."""
    exe, taken = seg.exe.name, syms.of(seg.exe.name)
    for nm, kind, at in ([(seg.name(e), 'code', e) for e in seg.entries]
                         + [(n, 'code', a) for n, a in seg.ext_far.items()]
                         + [(n, 'ds', o) for n, o in seg.data_at.items()]):
        if (kind, at) not in taken:
            syms.set(nm[1:], exe, kind, at)
            taken[(kind, at)] = nm[1:]
    return syms


def add_to_version(seg, version, asm):
    """The segment's .ASM file, routines and names, into the version."""
    name = os.path.basename(asm)
    text = open(asm, encoding='latin1').read().replace('\r\n', '\n')
    path = version_path(version, name, seg.exe.name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'w', encoding='latin1', newline='\r\n').write(text)
    syms = name_segment(seg, Symbols(os.path.join(version, 'symbols.json')))
    syms.save()
    man = Manifest(version)
    man.data.setdefault('tasm', TASM)
    man.data[seg.exe.name][name] = []
    for e in seg.entries:
        man.add(seg.exe.name, name, seg.name(e)[1:], syms)
    man.save()


if __name__ == '__main__':
    sys.exit(main())
