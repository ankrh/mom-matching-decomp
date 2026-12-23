"""Instrument: finds the routines of a DOS WIZARDS.EXE build that another Simtex executable (such
as Master of Orion's ORION.EXE or STARMAP.EXE) also contains, as they are or changed; read by the
user and by agents looking for the shared Simtex library and for the object-file boundaries
inside a segment.

    shared.py EXE OTHER [OTHER ...] [--version DIR] [--json FILE]

Both files' routines come from inventory.py; Borland library code is left out. Bytes that
name an address the linker or the data layout fixes are not compared: far call and far jump
targets, near call and jump targets outside the routine, direct memory operands, and 16-bit
immediates of at least MIN_ADDR moved into a register or memory (which may be DS offsets). Bytes
after the last instruction the disassembler decodes, such as a switch's jump table, are not
compared.

A routine is shared when its bytes, so masked, occur in an OTHER file (routines shorter than
MIN_SIZE bytes are not looked for). The rest are compared with candidate routines of the OTHER
file, instruction by instruction (difflib's ratio over the masked instructions); a routine of at
least NEAR_MIN instructions is `near` when its best candidate scores at least NEAR. Candidates
come from the pairs found so far: the OTHER file's routines between the counterparts of a
routine's nearest paired neighbours in its segment, and the unpaired callees and callers of a
paired routine's counterpart. Each new pair adds candidates, until none is found. A near score is
a similarity, not proof: short routines and ones low in the range can pair by chance.

The printed table has, per segment with any routine paired, its game routines, those shared,
those near, the share of the bytes of its routines looked for that are paired, its class by that
share (CLASSES: library, mostly, mixed or game), and each run of consecutive paired routines
(shared or near; a routine too short to look for does not end a run), with the near ones counted
after `~` and, with --version, the matched ones after `*`. --json writes every paired routine
with its counterparts and score. A run takes about four minutes.
"""
import argparse
import difflib
import json
import os
import re
import sys
from collections import defaultdict

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from inventory import Inventory  # noqa: E402
from version import symbols_path, Manifest, Symbols, exe_name  # noqa: E402
from match import game_exe  # noqa: E402

MIN_SIZE = 12
MIN_ADDR = 0x100
NEAR = 0.75
NEAR_MIN = 10              # the fewest instructions a near routine has
MAX_GAP = 0x4000            # the most bytes between two counterparts that bound a gap
CLASSES = [(0.95, 'library'), (0.6, 'mostly'), (0.2, 'mixed'), (0.0, 'game')]


def instructions(md, d, at, end):
    """The routine's instructions, each a tuple of its bytes with None where they name an
    address."""
    out = []
    for ins in md.disasm(d[at:end], at):
        b = bytes(ins.bytes)
        m = list(b)
        op = b[0]
        if op in (0x9A, 0xEA):                              # far call / jmp ptr16:16
            m[1:5] = [None] * 4
        elif op in (0xE8, 0xE9):                            # near call / jmp rel16
            t = (ins.address + 3 + int.from_bytes(b[1:3], 'little', signed=True)) & 0xFFFFF
            if op == 0xE8 or not at <= t < end:
                m[1:3] = [None, None]
        elif op in (0xA0, 0xA1, 0xA2, 0xA3):                # mov al/ax <-> [moffs16]
            m[1:3] = [None, None]
        else:
            o = ins.disp_offset
            if ins.disp_size == 2 and o and b[o - 1] & 0xC7 == 0x06:   # [disp16]
                m[o:o + 2] = [None, None]
            o = ins.imm_offset
            if ins.imm_size == 2 and o and (0xB8 <= op <= 0xBF or op == 0xC7):
                if int.from_bytes(b[o:o + 2], 'little') >= MIN_ADDR:
                    m[o:o + 2] = [None, None]
        out.append(tuple(m))
    return out


def finder(m):
    """A function (data -> offsets where the masked bytes `m` occur), or None."""
    runs, cur, start = [], [], 0
    for i, x in enumerate(m + [None]):
        if x is None:
            if cur:
                runs.append((start, bytes(cur)))
            cur = []
        else:
            if not cur:
                start = i
            cur.append(x)
    if not runs:
        return None
    a_off, anchor = max(runs, key=lambda r: len(r[1]))
    rx = re.compile(b''.join(b'.' if x is None else re.escape(bytes([x])) for x in m), re.S)

    def find(d):
        hits, p = [], d.find(anchor)
        while p >= 0:
            s = p - a_off
            if s >= 0 and rx.match(d, s):
                hits.append(s)
            p = d.find(anchor, p + 1)
        return hits
    return find


class Side:
    """One executable: its inventory and its game routines' masked instructions."""

    def __init__(self, path, md):
        self.name = os.path.basename(path)
        self.inv = Inventory(path)
        self.inv.run()
        self.d = self.inv.d
        self.game = sorted(at for at, r in self.inv.routines.items() if not r['library'])
        self.ins = {at: instructions(md, self.d, at, self.inv.routines[at]['end'])
                    for at in self.game}
        self.starts = sorted(self.game)


def score(a, b):
    if not a or not b or min(len(a), len(b)) * 2 < max(len(a), len(b)):
        return 0.0
    return difflib.SequenceMatcher(None, a, b, autojunk=False).ratio()


def pair(mom, oth):
    """{MoM routine: (counterparts, score)}: score 1.0 for the shared ones."""
    pairs, rev = {}, defaultdict(set)
    for at in mom.game:
        r = mom.inv.routines[at]
        if r['end'] - at < MIN_SIZE:
            continue
        f = finder([x for i in mom.ins[at] for x in i])
        hits = f(oth.d) if f else []
        if hits:
            pairs[at] = (hits, 1.0)
            for h in hits:
                rev[h].add(at)
    import bisect
    by_seg = defaultdict(list)
    for x in mom.game:
        by_seg[mom.inv.seg_of(x)[0]].append(x)

    def gap_candidates(at):
        rs = by_seg[mom.inv.seg_of(at)[0]]
        i = rs.index(at)
        lo = next((pairs[x][0] for x in reversed(rs[:i]) if x in pairs and len(pairs[x][0]) == 1),
                  None)
        hi = next((pairs[x][0] for x in rs[i + 1:] if x in pairs and len(pairs[x][0]) == 1), None)
        if not lo or not hi or not 0 < hi[0] - lo[0] <= MAX_GAP:
            return []
        a, b = bisect.bisect_right(oth.starts, lo[0]), bisect.bisect_left(oth.starts, hi[0])
        return oth.starts[a:b]

    while True:
        cand = defaultdict(set)
        for at in mom.game:
            if at not in pairs:
                cand[at].update(gap_candidates(at))
        for at, (hits, _s) in pairs.items():
            if len(hits) != 1 or hits[0] not in oth.inv.routines:
                continue
            ro, rm = oth.inv.routines[hits[0]], mom.inv.routines[at]
            for key in ('callees', 'callers'):
                um = [x for x in rm[key] if x in mom.ins and x not in pairs]
                uo = [x for x in ro[key] if x in oth.ins and x not in rev]
                for x in um:
                    cand[x].update(uo)
        best = []
        for at, cs in cand.items():
            cs = [c for c in cs if c not in rev and c in oth.ins]
            if not cs or len(mom.ins[at]) < NEAR_MIN:
                continue
            s, c = max((score(mom.ins[at], oth.ins[c]), c) for c in cs)
            if s >= NEAR:
                best.append((s, at, c))
        new = 0
        for s, at, c in sorted(best, reverse=True):
            if at in pairs or c in rev:
                continue
            pairs[at] = ([c], min(round(s, 3), 0.999))     # 1.0 only for the shared
            rev[c].add(at)
            new += 1
        if not new:
            return pairs


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('exe')
    ap.add_argument('other', nargs='+')
    ap.add_argument('--version')
    ap.add_argument('--json')
    a = ap.parse_args()
    a.exe, a.other = game_exe(a.exe), [game_exe(o) for o in a.other]
    from capstone import CS_ARCH_X86, CS_MODE_16, Cs
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    md.detail = True
    mom = Side(a.exe, md)
    found = defaultdict(dict)                   # MoM routine -> {other: (counterparts, score)}
    for p in a.other:
        oth = Side(p, md)
        for at, v in pair(mom, oth).items():
            found[at][oth.name] = v
    matched = set()
    if a.version:
        syms = Symbols(symbols_path(a.version))
        matched = {int(r['target'], 0) for r in Manifest(a.version).routines(exe_name(a.exe), syms)}
    best = {at: max(s for _h, s in v.values()) for at, v in found.items()}
    print(f'routines of {mom.name} also in {" ".join(os.path.basename(p) for p in a.other)}')
    print(f'{"seg":>4} {"start":>6} {"game":>5} {"shared":>6} {"near":>5} {"bytes":>6} '
          f'{"share":>5} {"class":7}  runs')
    tot = defaultdict(int)
    for s in mom.inv.segs:
        rs = [at for at in mom.game if s[2] <= at < s[3]]
        pr = [at for at in rs if at in found]
        if not pr:
            continue
        runs, cur = [], []
        for at in rs:
            if at in found:
                cur.append(at)
            elif cur and mom.inv.routines[at]['end'] - at >= MIN_SIZE:
                runs.append(cur)
                cur = []
        if cur:
            runs.append(cur)
        sh = sum(best[at] == 1.0 for at in pr)
        b = sum(mom.inv.routines[at]['end'] - at for at in pr)
        size = [mom.inv.routines[at]['end'] - at for at in rs]
        looked = sum(n for n in size if n >= MIN_SIZE)
        share = sum(mom.inv.routines[at]['end'] - at for at in pr
                    if mom.inv.routines[at]['end'] - at >= MIN_SIZE) / max(looked, 1)
        cls = next(c for t, c in CLASSES if share >= t)
        tot['game'] += len(rs)
        tot['shared'] += sh
        tot['near'] += len(pr) - sh
        tot['bytes'] += b

        def label(r):
            t = f'{r[0]:05X}-{r[-1]:05X} ({len(r)}'
            n = sum(best[x] < 1.0 for x in r)
            t += f', {n}~' if n else ''
            t += f', {sum(x in matched for x in r)}*' if a.version else ''
            return t + ')'
        print(f'{s[0]:4d} {s[2]:06X} {len(rs):5d} {sh:6d} {len(pr) - sh:5d} {b:6X} '
              f'{share:5.0%} {cls:7}  '
              + ', '.join(label(r) for r in runs))
    print(f'{tot["shared"]} shared and {tot["near"]} near of {len(mom.game)} game routines, '
          f'{tot["bytes"]} bytes')
    if a.json:
        out = {f'0x{at:05X}': {n: {'at': [f'0x{h:X}' for h in hs], 'score': s}
                               for n, (hs, s) in v.items()}
               for at, v in sorted(found.items())}
        json.dump(out, open(a.json, 'w', encoding='utf-8'), indent=1)
    return 0


if __name__ == '__main__':
    sys.exit(main())
