"""Batch matching for MoM 1.31: runs one matching agent per routine over chosen code segments of
WIZARDS.EXE and integrates each match into the version's source.

    batch_dos.py plan SEGS
    batch_dos.py run SEGS [--jobs N] [--limit N] [--only FUN_X,...] [--commit] [--max-cost USD]
                          [--budget USD] [--timeout MIN] [--retry-failed]
    batch_dos.py reintegrate [--only FUN_X,...] [--asm-ok] [--commit]
                                           integrate again the runs that matched but conflicted
    batch_dos.py repair[-plan] [--files S8B3D0,...] [--jobs N] [--commit]
                                           one agent per file whose initialized data is wrong
    batch_dos.py prepare FUN_X DIR         make one task directory, run no agent

SEGS is a comma list of segment starts (S80330 or 0x80330), or `combat`: the segments where at
least three routines address the battle-unit table g_922A directly. Each segment's unmatched
routines run in turn, callees first, except library code and frameless assembly (needs_module),
which only a TASM module rebuilds; up to --jobs segments run at once.

An agent (Opus 5.5, high effort) works in its own directory under --runs-dir with copies of the
segment's source, MOM.H, symbols.json, AGENTS.md and ASSEMBLY.md, the target listing and the
harness, and never sees the repository. A run counts when pristine harness copies match the target
and every routine already matched in its file, it adds no file, writes no code as bytes, and uses
assembly only in a routine where the inventory finds signs of it (else the run is held as
asm_review); comments, and the copy of DS through AX that AGENTS.md has written as two asm lines, do
not count. The driver then merges the run's source file and MOM.H into the version element by
element (merge_elements; a conflict re-queues the routine once), adds the routine to matches.json
and the names it bound to symbols.json, lays the file out again (layout_dos), re-verifies the whole
version, undoing the merge if anything stops matching, and with --commit commits those files. Every
attempt appends a row to batch.jsonl in --runs-dir; a routine with an attempt there that was not
integrated is skipped unless --retry-failed. An agent that ends with no compile and no answer
(agent_error, as when a usage limit is hit) is retried after a pause.
"""
import argparse
import concurrent.futures as cf
import datetime as dt
import difflib
import json
import os
import re
import shutil
import subprocess
import sys
import threading
import time

MATCHING = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(MATCHING)
REPO = os.path.dirname(TOOLS)
sys.path[:0] = [MATCHING, TOOLS, os.path.join(MATCHING, 'bench')]
from match_dos import Exe, game_exe, listing, load_symbols, toolchain  # noqa: E402
from inventory_dos import Inventory  # noqa: E402
from layout_dos import FILL, lay_out_file  # noqa: E402
from run_bench import NOT_C, ensure_python, run_agent  # noqa: E402

VERSION = os.path.join(REPO, 'mom131')
AGENT = 'opus-high'                                     # AGENTS.md: Opus 5.5 on high effort
DEFAULT_RUNS = os.path.join(os.path.dirname(REPO), 'matching-runs')
BIND = re.compile(r'^\s+_(\w+) = (code|ds):0x([0-9A-F]+)$', re.M)
PAUSE_MIN, MAX_PAUSES = 30, 12       # an agent that does no work waits, up to six hours in a row
TRAILER = 'Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>'
# AGENTS.md: Simtex's copy of DS through AX, which a matched source writes as two asm lines
DS_COPY = re.compile(r'\basm\s+mov\s+ax\s*,\s*ds\s*[;\n]\s*asm\s+mov\s+\w+\s*,\s*ax\b', re.I)
COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)


def fun(at):
    return f'FUN_{at:05X}'


def segfile(base):
    return f'S{base:05X}.C'


def read_lf(path):
    return open(path, encoding='latin1').read().replace('\r\n', '\n') if os.path.exists(path) else ''


def write_lf(path, text):
    open(path, 'w', encoding='latin1', newline='\n').write(text)


def manifest():
    return json.load(open(os.path.join(VERSION, 'matches.json'), encoding='utf-8'))


def write_manifest(man):
    rows = sorted(man['routines'], key=lambda r: int(r['target'], 0))
    head = ''.join(f'  {json.dumps(k)}: {json.dumps(v)},\n' for k, v in man.items() if k != 'routines')
    write_lf(os.path.join(VERSION, 'matches.json'),
             '{\n' + head + '  "routines": [\n'
             + ',\n'.join('    ' + json.dumps(r) for r in rows) + '\n  ]\n}\n')


def write_symbols(syms):
    def key(k):
        ds = k.startswith('ds:')
        return ds, int(k[3:] if ds else k, 16)
    write_lf(os.path.join(VERSION, 'symbols.json'),
             json.dumps(dict(sorted(syms.items(), key=lambda kv: key(kv[0]))), indent=2) + '\n')


# ---------------------------------------------------------------------------------------------
# The work list

def segments(inv, spec):
    if spec == 'combat':
        count = {}
        for at, r in inv.routines.items():
            if 0x922A in r['data']:
                b = inv.seg_of(at)[1]
                count[b] = count.get(b, 0) + 1
        return sorted(b for b, n in count.items() if n >= 3)
    bases = {s[1] for s in inv.segs}
    out = []
    for p in spec.split(','):
        b = int(p[1:] if p.upper().startswith('S') else p, 16)
        if b not in bases:
            sys.exit(f'{p}: no code segment starts at file offset {b:X}')
        out.append(b)
    return out


def needs_module(inv, at):
    """Whether a routine looks like assembly with no C frame, which only a TASM module rebuilds
    (BCC saves SI and DI around inline asm that uses them); the driver does not merge .ASM files."""
    return inv.asm_verdict(at) == 'asm' and 'no frame' in inv.routines[at]['asm']


def queue(inv, base, matched):
    """The segment's unmatched routines, library code and needs_module ones aside, each after the
    routines of the segment it calls."""
    left = {at for at, r in inv.routines.items()
            if inv.seg_of(at)[1] == base and at not in matched and not r['library']
            and not needs_module(inv, at)}
    out = []
    while left:
        ready = sorted(a for a in left if not (inv.routines[a]['callees'] & (left - {a})))
        nxt = ready[0] if ready else min(left)
        out.append(nxt)
        left.remove(nxt)
    return out


# ---------------------------------------------------------------------------------------------
# One task directory

def best_attempt(runs_dir, name):
    """The most promising earlier run of a routine from batch.jsonl, or None: one whose code
    matched but could not be integrated, else the mismatch with the fewest problems. Runs that did
    not compile do not count."""
    log = os.path.join(runs_dir or '', 'batch.jsonl')
    if not runs_dir or not os.path.exists(log):
        return None
    best = None
    for ln in open(log, encoding='utf-8'):
        r = json.loads(ln)
        if r['routine'] != name or r['outcome'] == 'integrated':
            continue
        verdict = os.path.join(r['run_dir'], '_verify', 'verdict.txt')
        report = read_lf(verdict) if os.path.exists(verdict) else ''
        if r['outcome'] == 'mismatch':
            m = re.search(r'MISMATCH .*?(\d+) problems', report)
            if not m:
                continue
            rank = int(m.group(1))
        elif r['outcome'] in ('version_broke', 'conflict') or r['outcome'].startswith('broke_'):
            rank = 0
        elif r['outcome'] == 'bad_name':
            rank = 1
        else:
            continue
        if best is None or rank < best[0]:
            best = (rank, r, report)
    return best and (best[1], best[2])


def seed(run_dir, sf, name, attempt):
    """Put an earlier attempt in previous/ of a task directory: its routine, its MOM.H changes,
    the judge's report and the agent's closing notes. Returns the TASK.md line about it."""
    r, report = attempt
    old = os.path.join(r['run_dir'])
    code = dict(elements(read_lf(os.path.join(old, 'src', sf)) or '', True)).get(('fn ' + name, 0))
    if not code:
        return ''
    prev = os.path.join(run_dir, 'previous')
    os.makedirs(prev)
    write_lf(os.path.join(prev, name + '.c'), code + '\n')
    diff = difflib.unified_diff(read_lf(os.path.join(old, '_base', 'MOM.H')).splitlines(),
                                read_lf(os.path.join(old, 'src', 'MOM.H')).splitlines(),
                                'MOM.H before', 'MOM.H after', lineterm='', n=1)
    write_lf(os.path.join(prev, 'MOM.H.diff'), '\n'.join(diff) + '\n')
    write_lf(os.path.join(prev, 'report.txt'), report)
    write_lf(os.path.join(prev, 'notes.txt'), (r.get('final') or '') + '\n')
    how = {'mismatch': 'it did not match',
           'conflict': 'it matched, but could not be merged with later changes',
           'bad_name': f'its bytes matched only by binding a name to the wrong address '
                       f'({r.get("detail") or ""}), so a field offset in it is wrong',
           'version_broke': f'it matched, but broke other routines ({r.get("detail") or ""})'}
    state = how.get(r['outcome'], f'it matched, but {r["outcome"]}')
    return (f'- An earlier attempt at {name} is in `previous/`: its code (`{name}.c`), the MOM.H '
            f'changes it made (`MOM.H.diff`), the check of it (`report.txt`) and its author\'s '
            f'closing notes (`notes.txt`); {state}. The files here may have changed since. Start '
            f'from it if it helps.\n')


def asm_evidence(inv, at):
    """The task's sentence on the inventory's signs of assembly in the routine."""
    signs = inv.routines[at]['asm']
    if inv.asm_verdict(at) in ('asm', 'maybe'):
        frame = ' (`no frame`: it does not start with `push bp; mov bp, sp`)' \
            if 'no frame' in signs else ''
        return f'The inventory finds these signs of assembly in {fun(at)}: {", ".join(signs)}{frame}.'
    return (f'The inventory finds no sign of assembly in {fun(at)}, so a result that uses it is '
            f'held for the user\'s review, not merged.')


def prepare(run_dir, base, at, exe_path, callers, runs_dir=None, evidence=''):
    """Make a task directory: the target's segment file and MOM.H to edit, and, to check
    against only, the files of the matched routines in other segments that call it."""
    man = manifest()
    sf = segfile(base)
    src = os.path.join(run_dir, 'src')
    os.makedirs(src)
    os.makedirs(os.path.join(run_dir, '_base'))
    text = read_lf(os.path.join(VERSION, sf))     # '' while the segment has no file yet
    start = text or lay_out_file(sf, '/*\n */\n#include "MOM.H"\n', VERSION, exe_path)[0]
    outside = [r for r in man['routines']
               if int(r['target'], 0) in callers and r['file'] != sf]
    files = [(sf, text), ('MOM.H', read_lf(os.path.join(VERSION, 'MOM.H')))]
    files += [(f, read_lf(os.path.join(VERSION, f))) for f in sorted({r['file'] for r in outside})]
    for f, t in files:                          # _base: the version's files as read, src: to edit
        write_lf(os.path.join(src, f), start if f == sf else t)     # a new file: placeholders
        write_lf(os.path.join(run_dir, '_base', f), t)
    shutil.copy2(os.path.join(VERSION, 'symbols.json'), run_dir)
    shutil.copy2(os.path.join(REPO, 'AGENTS.md'), run_dir)
    shutil.copy2(os.path.join(VERSION, 'ASSEMBLY.md'), run_dir)
    shutil.copy2(os.path.join(MATCHING, 'match_dos.py'), os.path.join(run_dir, 'match.py'))
    shutil.copy2(os.path.join(TOOLS, 'resolve_dos_overlays.py'), run_dir)

    def config(target, name):
        return {'exe': exe_path, 'target': f'0x{target:X}', 'routine': '_' + name,
                'bcc': man['bcc'], 'src': 'src', 'build': 'build', 'symbols': 'symbols.json',
                **toolchain()}
    json.dump(config(at, fun(at)), open(os.path.join(run_dir, 'match.json'), 'w'), indent=1)
    others = [r for r in man['routines'] if r['file'] == sf]
    for r in others + outside:
        name = r['routine'].lstrip('_')
        json.dump(config(int(r['target'], 0), name),
                  open(os.path.join(run_dir, f'match-{name}.json'), 'w'), indent=1)
    write_lf(os.path.join(run_dir, 'target.txt'),
             listing(Exe(exe_path), at, symbols=load_symbols(os.path.join(run_dir, 'symbols.json'))))
    names = [r['routine'].lstrip('_') for r in others]
    note = ('- Already matched in this file, and must still match: '
            + ', '.join(names) + '. Check each with `python match.py --config match-NAME.json`.\n'
            if names else '')
    if outside:
        note += ('- Matched routines in other files call ' + fun(at) + ': '
                 + ', '.join(f"{r['routine'].lstrip('_')} in `src/{r['file']}`" for r in outside)
                 + '. They must still match, so its prototype in MOM.H must suit their calls; check'
                 ' each the same way. Those files are here only for that check: do not edit them.\n')
    names += [r['routine'].lstrip('_') for r in outside]
    attempt = best_attempt(runs_dir, fun(at))
    if attempt:
        note += seed(run_dir, sf, fun(at), attempt)
    prompt = open(os.path.join(MATCHING, 'prompt_mom131.md'), encoding='utf-8').read().format(
        target=f'0x{at:X}', routine=fun(at), segfile=sf, bcc=man['bcc'], others=note,
        asm_evidence=evidence)
    write_lf(os.path.join(run_dir, 'TASK.md'), prompt)
    return prompt, names


BYTES = re.compile(r'__emit__|^\s*(?:asm\s+)?d[bwd]\s+[-0-9\'"]', re.I)


def code(text):
    """`text` with its comments blanked (line breaks kept) and each DS_COPY taken out."""
    text = COMMENT.sub(lambda m: '\n' * m.group(0).count('\n'), text)
    return DS_COPY.sub(lambda m: '\n' * m.group(0).count('\n'), text)


def judge(run_dir, at, others, base, asm_ok, span):
    """Check the run with pristine harness copies: (verdict, bindings, detail). Assembly in the
    lines it adds is held for review ('asm_review') unless asm_ok, the inventory finding signs of
    it in the routine. A routine defined in the segment file must lie in span, the segment's
    [start, end)."""
    vdir = os.path.join(run_dir, '_verify')
    shutil.rmtree(vdir, ignore_errors=True)
    shutil.copytree(os.path.join(run_dir, 'src'), os.path.join(vdir, 'src'))
    shutil.copy2(os.path.join(run_dir, 'symbols.json'), vdir)
    sf = segfile(base)
    new = sorted(set(os.listdir(os.path.join(vdir, 'src'))) - set(os.listdir(os.path.join(run_dir, '_base'))))
    if new:
        return 'new_file', {}, 'adds ' + ', '.join(new)
    for f in os.listdir(os.path.join(run_dir, '_base')):   # the files only to check against
        if f not in (sf, 'MOM.H') and \
                read_lf(os.path.join(vdir, 'src', f)) != read_lf(os.path.join(run_dir, '_base', f)):
            return 'edited_other', {}, f'edits {f}'
    for ln in read_lf(os.path.join(vdir, 'src', sf)).splitlines():
        d = DEFN.match(ln)
        if d and not span[0] <= int(d.group(1)[4:], 16) < span[1]:
            return 'foreign_def', {}, f'defines {d.group(1)}, which is not in this segment'
    added = []                                  # the code lines it adds, comments blanked
    for f in (sf, 'MOM.H'):
        was = set(code(read_lf(os.path.join(run_dir, '_base', f))).splitlines())
        added += [ln for ln in code(read_lf(os.path.join(vdir, 'src', f))).splitlines()
                  if ln not in was and not FILL.match(ln)]     # a new file's placeholders
    b = next((BYTES.search(ln) for ln in added if BYTES.search(ln)), None)
    if b:
        return 'not_c', {}, f'writes code as bytes: {b.group(0).strip()}'
    m = next((NOT_C.search(ln) for ln in added if NOT_C.search(ln)), None)
    if m and not asm_ok:
        return 'asm_review', {}, f'adds {m.group(0)}, but the inventory finds no sign of assembly'
    bindings, report = {}, []
    for name in [fun(at)] + others:
        cfg = json.load(open(os.path.join(run_dir, 'match.json' if name == fun(at)
                                          else f'match-{name}.json')))
        path = os.path.join(vdir, f'match-{name}.json')
        json.dump(cfg, open(path, 'w'))
        r = subprocess.run([sys.executable, os.path.join(MATCHING, 'match_dos.py'), '--config', path],
                           capture_output=True, text=True)
        report.append(f'== {name}\n{r.stdout}{r.stderr}')
        if r.returncode != 0:
            write_lf(os.path.join(vdir, 'verdict.txt'), '\n'.join(report))
            return ('mismatch' if name == fun(at) else 'broke_' + name), {}, r.stdout[-400:]
        if name == fun(at):
            bindings = {n: (k, int(v, 16)) for n, k, v in BIND.findall(r.stdout)}
    write_lf(os.path.join(vdir, 'verdict.txt'), '\n'.join(report))
    for n, (k, v) in bindings.items():          # the names AGENTS.md prescribes
        if (k == 'code' and n.startswith('FUN_') and n != fun(v)) or \
                (k == 'ds' and n.startswith('g_') and n != f'g_{v:04X}') or \
                not re.fullmatch(r'FUN_[0-9A-F]{5}|g_[0-9A-F]{4}', n):
            return 'bad_name', {}, f'{n} = {k}:0x{v:X}'
    return 'match', bindings, ''


# ---------------------------------------------------------------------------------------------
# Integration into the version

def merge(ours, base, theirs, tmp):
    """git merge-file of three texts: (merged text, number of conflicts)."""
    paths = []
    for name, text in (('ours', ours), ('base', base), ('theirs', theirs)):
        p = os.path.join(tmp, name)
        write_lf(p, text)
        paths.append(p)
    r = subprocess.run(['git', 'merge-file', '-p'] + paths, capture_output=True)
    return r.stdout.decode('latin1'), r.returncode


DECL = re.compile(r'\b(FUN_[0-9A-F]{5})\s*\(|^extern\b.*?\b(g_[0-9A-F]{4})\b')
DEFN = re.compile(r'^[A-Za-z].*\b(FUN_[0-9A-F]{5})\s*\([^;]*$')


def elements(text, source):
    """A file as [(key, text)]. MOM.H: a struct block keyed by its tag, a declaration line by the
    routine or global it declares. A segment's source: its top comment, and a routine's
    definition keyed by the routine, with the comment and #pragma lines just above it and the
    #pragma lines just after it, so they move with it. Any other line is keyed by its own text."""
    out, seen, lines, i = [], {}, text.split('\n'), 0
    attached = re.compile(r'#pragma\b|/\*.*\*/\s*$')

    def add(key, body):
        n = seen.get(key, 0)                    # a repeated line keeps its own key
        seen[key] = n + 1
        out.append(((key, n), body))
    if source and text.startswith('/*'):
        j = next((k for k, ln in enumerate(lines) if '*/' in ln), 0)
        add('comment', '\n'.join(lines[:j + 1]))
        i = j + 1
    while i < len(lines):
        ln = lines[i]
        s = None if source else re.match(r'(?:struct|union)\s+(\w+)\s*\{', ln)
        f = DEFN.match(ln) if source else None
        if s or f:
            j = i
            if s:
                while '};' not in lines[j] and j + 1 < len(lines):
                    j += 1
            elif not ('{' in ln and '}' in ln):
                while lines[j] != '}' and j + 1 < len(lines):
                    j += 1
            head = []
            if f:
                while out and out[-1][0][0].startswith('line ') and attached.match(out[-1][1]):
                    (key, n), body = out.pop()
                    seen[key] = n
                    head.insert(0, body)
                while j + 1 < len(lines) and lines[j + 1].startswith('#pragma'):
                    j += 1
            add(('struct ' + s.group(1)) if s else ('fn ' + f.group(1)),
                '\n'.join(head + lines[i:j + 1]))
            i = j + 1
            continue
        d = None if source else DECL.search(ln)
        add('decl ' + (d.group(1) or d.group(2)) if d else 'line ' + ln, ln)
        i += 1
    return out


def merge_comment(ours, base, theirs):
    """The union of two edits of a top comment's lines, ours first."""
    def lines(c):
        c = c.strip()
        c = c[2:] if c.startswith('/*') else c
        c = c[:-2] if c.endswith('*/') else c
        return [ln.strip() for ln in c.split('\n') if ln.strip()]
    o, b, t = lines(ours), lines(base), lines(theirs)
    keep = [ln for ln in o if ln in t or ln not in b] + [ln for ln in t if ln not in o and ln not in b]
    if not keep:
        return '/*\n */'
    return '/* ' + '\n   '.join(keep) + ' */'


MEMBER = re.compile(r'(\**\s*)\b(f_([0-9A-F]+)|pad([0-9A-Fa-f]+))\b(.*)$')
SIZES = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'int': 2, 'signed': 2, 'unsigned': 2,
         'unsigned int': 2, 'long': 4, 'unsigned long': 4}


def struct_fields(block):
    """A struct block as ({offset: (declaration, size)}, end); None if a member does not parse.
    A member's offset is in its name (f_<hex>, pad<hex>); its size runs to the next member's
    offset, and the last member's comes from its pad expression or its type."""
    members = []                                # (offset, declaration or None for a pad, size)
    for ln in block.split('\n')[1:-1]:
        s = ln.strip()
        if not s:
            continue
        if not s.endswith(';'):
            return None
        s, depth, first = s[:-1], 0, None
        for i, ch in enumerate(s):              # the first declarator outside braces
            depth += (ch in '{[') - (ch in '}]')
            if depth == 0 and MEMBER.match(s, i) and (i == 0 or not (s[i - 1].isalnum() or s[i - 1] == '_')):
                first = i
                break
        if first is None:
            return None
        prefix, decls, depth, cur = s[:first].rstrip(), [], 0, ''
        for ch in s[first:]:
            if ch == ',' and depth == 0:
                decls.append(cur.strip())
                cur = ''
                continue
            depth += (ch == '[') - (ch == ']')
            cur += ch
        decls.append(cur.strip())
        for d in decls:
            m = MEMBER.fullmatch(d)
            if not m:
                return None
            if m.group(4) is not None:
                dims = re.findall(r'\[([^\]]+)\]', m.group(5))
                size = eval(dims[0], {'__builtins__': {}}) if dims else 1
                members.append((int(m.group(4), 16), None, size))
            else:
                members.append((int(m.group(3), 16), f'{prefix} {d}', None))
    members.sort(key=lambda x: x[0])
    fields, end = {}, 0
    for i, (off, decl, size) in enumerate(members):
        if i + 1 < len(members):
            size = members[i + 1][0] - off
        elif decl is not None:
            prefix = re.sub(r'[\s*]*\bf_[0-9A-F]+\b.*$', '', decl)
            if '*' in decl:
                size = 4 if 'far' in decl else 2
            elif prefix in SIZES:
                size = SIZES[prefix]
            else:
                return None
            for n in re.findall(r'\[([^\]]+)\]', decl):
                size *= eval(n, {'__builtins__': {}})
        if decl is not None:
            fields[off] = (decl, size)
        end = off + size
    return fields, end


def merge_struct(ours, base, theirs):
    """A 3-way merge of a struct block by field offset, padding the gaps; None on a conflict:
    a field both sides changed differently, overlapping fields, or a size both changed."""
    parsed = [struct_fields(x) for x in (ours, base, theirs)]
    if None in parsed:
        return None
    (o, oe), (b, be), (t, te) = parsed
    end = oe if te in (oe, be) else te if oe == be else None
    if end is None:
        return None
    fields = {}
    for off in set(o) | set(b) | set(t):
        ov, bv, tv = (x.get(off) for x in (o, b, t))
        od, bd, td = (x and x[0] for x in (ov, bv, tv))
        if od == td or td == bd:
            v = ov
        elif od == bd:
            v = tv
        else:
            return None
        if v:
            fields[off] = v
    head, tail = ours.split('\n')[0], ours.split('\n')[-1]
    lines, at = [head], 0

    def pad(a, z):
        lines.append(f'    char pad{a:X};' if z - a == 1 else f'    char pad{a:X}[0x{z:X} - 0x{a:X}];')
    for off in sorted(fields):
        decl, size = fields[off]
        if off < at:
            return None
        if off > at:
            pad(at, off)
        lines.append(f'    {decl};')
        at = off + size
    if at > end:
        return None
    if at < end:
        pad(at, end)
    return '\n'.join(lines + [tail])


def merge_elements(ours, base, theirs, tmp, source, target):
    """A 3-way merge by element: an element one side changed takes that side's text, one both
    changed alike takes it. When both changed it differently, a top comment takes the union of
    their lines, a struct merges by field (merge_struct, else git merge-file), the target
    routine's definition takes theirs and another routine's ours; anything else conflicts. A new
    element goes after the element before it on its side; then a source's routine definitions
    are put in address order in the places routine definitions hold."""
    if source:                                  # layout filler is not merged but laid out again
        ours, base, theirs = ('\n'.join(l for l in x.split('\n') if not FILL.match(l))
                              for x in (ours, base, theirs))
    o, b, t = (dict(elements(x, source)) for x in (ours, base, theirs))
    order = [k for k, _ in elements(ours, source)]
    t_order = [k for k, _ in elements(theirs, source)]
    conflicts, result = 0, {}
    for k in set(o) | set(t):
        ov, bv, tv = o.get(k), b.get(k), t.get(k)
        if ov == tv or tv == bv:
            v = ov
        elif tv is None and k[0].startswith(('decl ', 'struct ')):
            v = ov                              # an agent's deletion of a declaration is ignored
        elif ov == bv:
            v = tv
        elif k[0] == 'comment' and ov and tv:
            v = merge_comment(ov, bv or '', tv)
        elif k[0] == 'fn ' + target and tv:
            v = tv
        elif k[0].startswith('fn ') and ov:
            v = ov
        elif k[0].startswith('struct ') and ov and bv and tv:
            v = merge_struct(ov, bv, tv)
            if v is None:
                v, c = merge(ov + '\n', bv + '\n', tv + '\n', tmp)
                v = v.rstrip('\n')
                conflicts += c
        else:
            conflicts += 1
            v = ov
        if v is not None:
            result[k] = v
    for i, k in enumerate(t_order):             # place what only their side has
        if k in result and k not in order:
            prev = next((p for p in reversed(t_order[:i]) if p in order), None)
            order.insert(order.index(prev) + 1 if prev else 0, k)
    final = [k for k in order if k in result]
    if source:                                  # routine definitions in address order
        slots = [i for i, k in enumerate(final) if k[0].startswith('fn ')]
        for i, k in zip(slots, sorted((final[i] for i in slots), key=lambda k: int(k[0][7:], 16))):
            final[i] = k
    return '\n'.join(result[k] for k in final), conflicts


def integrate(run_dir, base, at, bindings, exe_path, commit):
    sf = segfile(base)
    files = [sf, 'MOM.H', 'matches.json', 'symbols.json']
    saved = {f: read_lf(os.path.join(VERSION, f)) if os.path.exists(os.path.join(VERSION, f)) else None
             for f in files}
    tmp = os.path.join(run_dir, '_merge')
    os.makedirs(tmp, exist_ok=True)
    merged = {}
    for f in (sf, 'MOM.H'):
        text, conflicts = merge_elements(saved[f] or '', read_lf(os.path.join(run_dir, '_base', f)),
                                         read_lf(os.path.join(run_dir, 'src', f)), tmp,
                                         f != 'MOM.H', fun(at))
        if conflicts:
            return 'conflict', f'{conflicts} conflicts in {f}'
        merged[f] = text
    for f, t in merged.items():
        write_lf(os.path.join(VERSION, f), t)
    man = manifest()
    man['routines'].append({'file': sf, 'routine': '_' + fun(at), 'target': f'0x{at:X}'})
    write_manifest(man)
    syms = json.load(open(os.path.join(VERSION, 'symbols.json'), encoding='utf-8'))
    syms[f'0x{at:X}'] = fun(at)
    for n, (k, v) in bindings.items():
        syms[f'0x{v:X}' if k == 'code' else f'ds:0x{v:X}'] = n
    write_symbols(syms)
    relayout(sf, exe_path, run_dir)
    return settle(run_dir, saved, exe_path, commit, f'mom131: match {fun(at)} in {sf}')


def relayout(sf, exe_path, run_dir):
    """Lay out the version's sf again after a merge (layout_dos), noting any problem in the run."""
    path = os.path.join(VERSION, sf)
    text, problems = lay_out_file(sf, read_lf(path), VERSION, exe_path)
    write_lf(path, text)
    if problems:
        write_lf(os.path.join(run_dir, 'layout.txt'), '\n'.join(problems) + '\n')


def settle(run_dir, saved, exe_path, commit, message, data_of=None):
    """Re-verify the version after a merge: undo it (restoring saved, {file: text or None}) if
    anything fails, else commit those files with --commit. With data_of, a source file, only the
    data faults of that file count."""
    r = subprocess.run([sys.executable, os.path.join(MATCHING, 'match_dos.py'), 'verify', VERSION,
                        exe_path], capture_output=True, text=True)
    write_lf(os.path.join(run_dir, 'version-verify.txt'), r.stdout + r.stderr)
    failed = r.returncode != 0
    if failed and data_of:
        obj = data_of[:-2] + '.OBJ'
        failed = 'COMPILE ERROR' in r.stdout or 'DUPLICATE' in r.stdout \
            or re.search(r'^\d+ of \d+ match: failed', r.stdout, re.M) \
            or re.search(rf'^DATA (MISMATCH )?{obj}:', r.stdout, re.M)
    if failed:
        for f, t in saved.items():
            if t is None:
                os.remove(os.path.join(VERSION, f))
            else:
                write_lf(os.path.join(VERSION, f), t)
        lines = (r.stdout + r.stderr).strip().splitlines() or ['']
        first = next((ln for ln in lines if re.match(r'Error|Fatal|DUPLICATE|DATA (?!MATCH)', ln)
                      and (not data_of or not ln.startswith('DATA') or data_of[:-2] + '.OBJ' in ln)),
                     lines[-1])
        return 'version_broke', first
    if commit:
        paths = [os.path.join('mom131', f) for f in saved]
        subprocess.run(['git', 'add', '--'] + paths, cwd=REPO, check=True, capture_output=True)
        subprocess.run(['git', 'commit', '-q', '-F', '-', '--'] + paths, cwd=REPO, check=True,
                       input=f'{message}\n\n{TRAILER}\n', text=True)
        head = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], cwd=REPO,
                              capture_output=True, text=True).stdout.strip()
        return 'integrated', head
    return 'integrated', ''


# ---------------------------------------------------------------------------------------------
# The batch

class Batch:
    def __init__(self, a, inv):
        self.a, self.inv = a, inv
        self.lock = threading.Lock()            # integration, the log and the counters
        self.cost = 0.0
        self.started = 0
        self.log = os.path.join(a.runs_dir, 'batch.jsonl')

    def failed_before(self):
        seen = {}
        if os.path.exists(self.log):
            for ln in open(self.log, encoding='utf-8'):
                row = json.loads(ln)
                seen.setdefault(row['routine'], set()).add(row['outcome'])
        return {r for r, o in seen.items()
                if 'integrated' not in o and o - {'conflict', 'agent_error'}}

    def may_start(self):
        with self.lock:
            if self.a.max_cost is not None and self.cost >= self.a.max_cost:
                return False
            if self.a.limit is not None and self.started >= self.a.limit:
                return False
            self.started += 1
            return True

    def attempt(self, base, at):
        stamp = dt.datetime.now().strftime('%Y%m%d-%H%M%S')
        run_dir = os.path.join(self.a.runs_dir, segfile(base)[:-2], f'{fun(at)}-{stamp}')
        with self.lock:                         # the version's files as of one integration
            prompt, others = prepare(run_dir, base, at, self.a.exe, self.inv.routines[at]['callers'],
                                     self.a.runs_dir, asm_evidence(self.inv, at))
        s = run_agent(AGENT, prompt, run_dir, self.a.runs_dir, self.a.timeout, self.a.budget)
        if s['attempts'] == 0 and not s['timed_out'] and (s.get('agent_error') or not s.get('final')):
            verdict, bindings, detail = 'agent_error', {}, (s.get('final') or '')[:200]
        else:                                   # the agent ran: judge what it left
            verdict, bindings, detail = judge(run_dir, at, others, base,
                                              self.inv.asm_verdict(at) in ('asm', 'maybe'),
                                              self.inv.seg_of(at)[2:4])
        outcome = verdict
        with self.lock:
            self.cost += s.get('cost_usd') or 0
            if verdict == 'match':
                outcome, detail = integrate(run_dir, base, at, bindings, self.a.exe, self.a.commit)
            row = {'routine': fun(at), 'segment': segfile(base), 'started': stamp, 'run_dir': run_dir,
                   'outcome': outcome, 'detail': detail, 'cost_usd': s.get('cost_usd'),
                   'wall_s': s['wall_s'], 'timed_out': s['timed_out'], 'compiles': s['attempts'],
                   'final': s.get('final'), 'agent_error': s.get('agent_error')}
            with open(self.log, 'a', encoding='utf-8') as f:
                f.write(json.dumps(row) + '\n')
            cost = s.get('cost_usd')
            print(f"{fun(at)} ({segfile(base)}): {outcome} {detail}  "
                  f"${cost if cost is None else round(cost, 2)}  {s['wall_s']:.0f}s  "
                  f"total ${self.cost:.2f}", flush=True)
        return outcome

    def segment(self, base, todo):
        requeued, pauses = set(), 0
        while todo:
            at = todo.pop(0)
            if not self.may_start():
                return
            try:
                outcome = self.attempt(base, at)
            except Exception as e:      # one broken attempt does not stop the segment
                print(f'{fun(at)}: driver error {e!r}', flush=True)
                continue
            if outcome == 'agent_error':        # no work done, as when a usage limit is hit
                pauses += 1
                if pauses > MAX_PAUSES:
                    print(f'{segfile(base)}: stopped after {MAX_PAUSES} pauses', flush=True)
                    return
                print(f'{segfile(base)}: agent failed to start; pausing {PAUSE_MIN} min', flush=True)
                time.sleep(PAUSE_MIN * 60)
                todo.insert(0, at)
                continue
            pauses = 0
            if outcome == 'conflict' and at not in requeued:
                requeued.add(at)
                todo.append(at)


# ---------------------------------------------------------------------------------------------
# Data repair: one agent per source file whose initialized data differs from the executable's

DATA_LINE = re.compile(r'^DATA (?:MISMATCH )?(\S+\.OBJ): (\d+) bytes(?:, which its routines place| at)'
                       r'(?: at)? (.*?)(?:, \d+ problems)?$')


def data_faults(exe_path):
    """{source file: (its verify lines, size, [ds offsets its routines place _DATA at])} for the
    files verify finds data faults in."""
    r = subprocess.run([sys.executable, os.path.join(MATCHING, 'match_dos.py'), 'verify', VERSION,
                        exe_path], capture_output=True, text=True)
    lines, out = r.stdout.splitlines(), {}
    for i, ln in enumerate(lines):
        m = DATA_LINE.match(ln)
        if not m or ln.startswith('DATA MATCH'):
            continue
        j = i + 1
        while j < len(lines) and lines[j].startswith('  '):
            j += 1
        block = lines[i:j]
        at = [int(x, 16) for x in re.findall(r'ds:0x([0-9A-F]+)', m.group(3))]
        out[m.group(1)[:-4] + '.C'] = (block, int(m.group(2)), at)
    return out


def data_listing(exe, inv, sf, size, at, man):
    """data.txt for a repair: the executable's bytes around the file's data and the routines of
    its segment with the data offsets their code names."""
    from capstone import CS_ARCH_X86, CS_MODE_16, Cs
    lo, hi = max(0, min(at) - 0x40), max(at) + size + 0x200
    out = [f'The executable\'s data from ds:0x{lo:04X} to ds:0x{hi:04X} (hex, then text):', '']
    for a in range(lo, hi, 16):
        b = exe.d[exe.ds + a:exe.ds + a + 16]
        out.append(f'ds:{a:04X}  {b.hex(" "):47}  ' + ''.join(chr(c) if 32 <= c < 127 else '.' for c in b))
    base = int(sf[1:6], 16)
    seg = next(s for s in inv.segs if s[1] == base)
    matched = {int(r['target'], 0) for r in man['routines'] if r['file'] == sf}
    md = Cs(CS_ARCH_X86, CS_MODE_16)
    out += ['', f'The routines of this segment, in address order, and the offsets in ds:0x{lo:04X}-'
                f'0x{hi:04X} their code names (as an address or an immediate, which may be a number):']
    for r in sorted(a for a in inv.routines if seg[2] <= a < seg[3]):
        refs = set(inv.routines[r]['data'])
        for ins in md.disasm(exe.d[r:inv.routines[r]['end']], 0):
            refs.update(int(x, 16) for x in re.findall(r'0x([0-9a-f]+)', ins.op_str))
        refs = sorted(x for x in refs if lo <= x < hi)
        out.append(f'{fun(r)} ({"matched" if r in matched else "placeholder"}): '
                   + (', '.join(f'0x{x:04X}' for x in refs) or '-'))
    return '\n'.join(out) + '\n'


def repair_one(a, inv, lock, sf, fault):
    stamp = dt.datetime.now().strftime('%Y%m%d-%H%M%S')
    run_dir = os.path.join(a.runs_dir, 'repair', f'{sf[:-2]}-{stamp}')
    block, size, at = fault
    with lock:                                  # the version's files as of one integration
        man = manifest()
        src = os.path.join(run_dir, 'src')
        os.makedirs(src)
        os.makedirs(os.path.join(run_dir, '_base'))
        for f in (sf, 'MOM.H'):
            text = read_lf(os.path.join(VERSION, f))
            write_lf(os.path.join(src, f), text)
            write_lf(os.path.join(run_dir, '_base', f), text)
    shutil.copy2(os.path.join(VERSION, 'symbols.json'), run_dir)
    shutil.copy2(os.path.join(REPO, 'AGENTS.md'), run_dir)
    shutil.copy2(os.path.join(VERSION, 'ASSEMBLY.md'), run_dir)
    shutil.copy2(os.path.join(MATCHING, 'match_dos.py'), os.path.join(run_dir, 'match.py'))
    shutil.copy2(os.path.join(TOOLS, 'resolve_dos_overlays.py'), run_dir)
    names = []
    for r in man['routines']:
        if r['file'] == sf:
            name = r['routine'].lstrip('_')
            names.append(name)
            json.dump({'exe': a.exe, 'target': r['target'], 'routine': r['routine'], 'bcc': man['bcc'],
                       'src': 'src', 'build': 'build', 'symbols': 'symbols.json', **toolchain()},
                      open(os.path.join(run_dir, f'match-{name}.json'), 'w'), indent=1)
    exe = Exe(a.exe)
    write_lf(os.path.join(run_dir, 'data.txt'),
             'What `match.py verify` finds:\n' + '\n'.join(block) + '\n\n'
             + data_listing(exe, inv, sf, size, at, man))
    prompt = open(os.path.join(MATCHING, 'prompt_data_mom131.md'), encoding='utf-8').read().format(
        segfile=sf, bcc=man['bcc'], names=', '.join(names), first=names[0])
    write_lf(os.path.join(run_dir, 'TASK.md'), prompt)
    s = run_agent(AGENT, prompt, run_dir, a.runs_dir, a.timeout, None)
    verdict, detail = judge_repair(run_dir, sf, names)
    with lock:
        outcome = verdict
        if verdict == 'match':
            saved = {f: read_lf(os.path.join(VERSION, f)) for f in (sf, 'MOM.H')}
            tmp = os.path.join(run_dir, '_merge')
            os.makedirs(tmp, exist_ok=True)
            merged, conflicts = {}, 0
            for f in saved:
                merged[f], c = merge_elements(saved[f], read_lf(os.path.join(run_dir, '_base', f)),
                                              read_lf(os.path.join(run_dir, 'src', f)), tmp,
                                              f != 'MOM.H', '')
                conflicts += c
            if conflicts:
                outcome, detail = 'conflict', f'{conflicts} conflicts'
            else:
                for f, text in merged.items():
                    write_lf(os.path.join(VERSION, f), text)
                relayout(sf, a.exe, run_dir)
                outcome, detail = settle(run_dir, saved, a.exe, a.commit,
                                         f'mom131: correct the initialized data of {sf}', sf)
        row = {'file': sf, 'started': stamp, 'run_dir': run_dir, 'outcome': outcome,
               'detail': detail, 'cost_usd': s.get('cost_usd'), 'wall_s': s['wall_s'],
               'timed_out': s['timed_out'], 'compiles': s['attempts'], 'final': s.get('final'),
               'agent_error': s.get('agent_error')}
        with open(os.path.join(a.runs_dir, 'repair.jsonl'), 'a', encoding='utf-8') as f:
            f.write(json.dumps(row) + '\n')
        cost = s.get('cost_usd')
        print(f"{sf}: {outcome} {detail}  ${cost if cost is None else round(cost, 2)}  "
              f"{s['wall_s']:.0f}s", flush=True)
    return cost or 0


def judge_repair(run_dir, sf, names):
    """A repair counts when it edits only its file and MOM.H, adds no assembly or code as bytes,
    and pristine harness copies match every routine of the file, code and data."""
    vdir = os.path.join(run_dir, '_verify')
    shutil.rmtree(vdir, ignore_errors=True)
    shutil.copytree(os.path.join(run_dir, 'src'), os.path.join(vdir, 'src'))
    shutil.copy2(os.path.join(run_dir, 'symbols.json'), vdir)
    if sorted(os.listdir(os.path.join(vdir, 'src'))) != sorted(os.listdir(os.path.join(run_dir, '_base'))):
        return 'new_file', 'adds or removes a file'
    added = []
    for f in (sf, 'MOM.H'):
        old = set(read_lf(os.path.join(run_dir, '_base', f)).splitlines())
        added += [ln for ln in read_lf(os.path.join(vdir, 'src', f)).splitlines() if ln not in old]
    bad = next((m for ln in added for m in (BYTES.search(ln), NOT_C.search(ln)) if m), None)
    if bad:
        return 'not_c', f'adds {bad.group(0).strip()}'
    report = []
    for name in names:
        cfg = json.load(open(os.path.join(run_dir, f'match-{name}.json')))
        path = os.path.join(vdir, f'match-{name}.json')
        json.dump(cfg, open(path, 'w'))
        r = subprocess.run([sys.executable, os.path.join(MATCHING, 'match_dos.py'), '--config', path],
                           capture_output=True, text=True)
        report.append(f'== {name}\n{r.stdout}{r.stderr}')
        if r.returncode != 0:
            write_lf(os.path.join(vdir, 'verdict.txt'), '\n'.join(report))
            return 'mismatch', f'{name}: ' + (r.stdout.strip().splitlines() or [''])[0][:200]
    write_lf(os.path.join(vdir, 'verdict.txt'), '\n'.join(report))
    return 'match', ''


def repair(a):
    faults = data_faults(a.exe)
    if a.files:
        faults = {f: v for f, v in faults.items() if f[:-2] in a.files.upper().split(',')}
    print(f'{len(faults)} files with data faults: ' + ', '.join(sorted(faults)), flush=True)
    if a.cmd == 'repair-plan' or not faults:
        return 0
    inv = Inventory(a.exe)
    inv.run()
    ensure_python(a.runs_dir)
    lock = threading.Lock()
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        costs = list(ex.map(lambda kv: repair_one(a, inv, lock, *kv), sorted(faults.items())))
    print(f'spent ${sum(costs):.2f}')
    return 0


def reintegrate(a):
    """Integrate again, with no new agent, each routine whose run matched but conflicted or broke
    the version when merged, as after a fix to the merge; with --only, the latest run of each
    routine named, whatever its outcome, as after its source in the run was corrected by hand.
    With --asm-ok, the assembly of the routines named was reviewed and is let through."""
    log = os.path.join(a.runs_dir, 'batch.jsonl')
    rows = [json.loads(ln) for ln in open(log, encoding='utf-8')]
    matched = {int(r['target'], 0) for r in manifest()['routines']}
    done = {r['routine'] for r in rows if r['outcome'] == 'integrated'}
    runs, inv = {}, None
    only = set(a.only.split(',')) if a.only else None
    for r in rows:                              # the latest such run of each routine
        if r['routine'] in done:
            continue
        if (r['routine'] in only) if only else r['outcome'] in ('conflict', 'version_broke'):
            runs[r['routine']] = r
    for name, r in sorted(runs.items()):
        at = int(name[4:], 16)
        if at in matched:
            continue
        base = int(r['segment'][1:-2], 16)
        others = sorted(f[6:-5] for f in os.listdir(r['run_dir'])
                        if re.fullmatch(r'match-FUN_\w+\.json', f))
        if inv is None:
            inv = Inventory(a.exe)
            inv.run()
        asm_ok = a.asm_ok or inv.asm_verdict(at) in ('asm', 'maybe')
        verdict, bindings, detail = judge(r['run_dir'], at, others, base, asm_ok,
                                          inv.seg_of(at)[2:4])
        outcome = verdict
        if verdict == 'match':
            outcome, detail = integrate(r['run_dir'], base, at, bindings, a.exe, a.commit)
        row = dict(r, outcome=outcome, detail=detail, cost_usd=0, reintegrated=True)
        with open(log, 'a', encoding='utf-8') as f:
            f.write(json.dumps(row) + '\n')
        print(f'{name} ({r["segment"]}): {outcome} {detail}', flush=True)
    return 0


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    for name in ('plan', 'run'):
        p = sub.add_parser(name)
        p.add_argument('segs')
        p.add_argument('--only', help='comma list of FUN_ names to restrict the work to')
        p.add_argument('--exe', help="the game's WIZARDS.EXE (default: the toolchain's)")
        p.add_argument('--runs-dir', default=DEFAULT_RUNS)
        p.add_argument('--retry-failed', action='store_true')
    r = sub.choices['run']
    r.add_argument('--jobs', type=int, default=1, help='segments at once')
    r.add_argument('--limit', type=int, help='agents to start in all')
    r.add_argument('--max-cost', type=float, help='USD; no agent starts past it')
    r.add_argument('--budget', type=float, help='USD cap per agent (default: none)')
    r.add_argument('--timeout', type=float, default=60, help='minutes per agent')
    r.add_argument('--commit', action='store_true', help='commit each integrated routine')
    p = sub.add_parser('reintegrate')
    p.add_argument('--only', help='comma list of FUN_ names: their latest runs, whatever happened')
    p.add_argument('--asm-ok', action='store_true', help="the named runs' assembly was reviewed")
    p.add_argument('--exe', help="the game's WIZARDS.EXE (default: the toolchain's)")
    p.add_argument('--runs-dir', default=DEFAULT_RUNS)
    p.add_argument('--commit', action='store_true')
    for name in ('repair', 'repair-plan'):
        p = sub.add_parser(name)
        p.add_argument('--files', help='comma list of source files (S8B3D0) to restrict it to')
        p.add_argument('--exe', help="the game's WIZARDS.EXE (default: the toolchain's)")
        p.add_argument('--runs-dir', default=DEFAULT_RUNS)
        p.add_argument('--jobs', type=int, default=4)
        p.add_argument('--timeout', type=float, default=60, help='minutes per agent')
        p.add_argument('--commit', action='store_true', help='commit each repaired file')
    p = sub.add_parser('prepare')
    p.add_argument('routine')
    p.add_argument('dir')
    p.add_argument('--exe', help="the game's WIZARDS.EXE (default: the toolchain's)")
    p.add_argument('--runs-dir', default=DEFAULT_RUNS, help='where earlier attempts are logged')
    a = ap.parse_args()
    a.exe = a.exe or game_exe()
    if a.cmd == 'reintegrate':
        return reintegrate(a)
    if a.cmd in ('repair', 'repair-plan'):
        return repair(a)

    inv = Inventory(a.exe)
    inv.run()
    if a.cmd == 'prepare':
        at = int(a.routine.upper().removeprefix('FUN_'), 16)
        if at not in inv.routines:
            sys.exit(f'{a.routine}: not a routine the inventory finds')
        prepare(a.dir, inv.seg_of(at)[1], at, a.exe, inv.routines[at]['callers'], a.runs_dir,
                asm_evidence(inv, at))
        print('prepared', a.dir)
        return 0
    matched = {int(r['target'], 0) for r in manifest()['routines']}
    only = {int(n.upper().removeprefix('FUN_'), 16) for n in a.only.split(',')} if a.only else None
    os.makedirs(a.runs_dir, exist_ok=True)
    batch = Batch(a, inv) if a.cmd == 'run' else None
    skip = set() if a.retry_failed or not os.path.exists(os.path.join(a.runs_dir, 'batch.jsonl')) \
        else (batch or Batch(a, inv)).failed_before()
    work = {}
    for base in segments(inv, a.segs):
        todo = [at for at in queue(inv, base, matched)
                if (only is None or at in only) and fun(at) not in skip]
        if todo:
            work[base] = todo
    if a.cmd == 'plan':
        for base, todo in work.items():
            size = sum(inv.routines[at]['end'] - at for at in todo)
            print(f'{segfile(base)}: {len(todo)} routines, {size} bytes: '
                  + ' '.join(fun(at) for at in todo))
        print(f'{sum(len(t) for t in work.values())} routines in {len(work)} segments'
              + (f'; {len(skip)} skipped after failed attempts' if skip else ''))
        return 0
    ensure_python(a.runs_dir)
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        list(ex.map(lambda kv: batch.segment(*kv), work.items()))
    print(f'spent ${batch.cost:.2f}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
