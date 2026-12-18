"""Batch matching for MoM 1.31: runs one matching agent per routine over chosen code segments of
WIZARDS.EXE and integrates each match into the version's source.

    batch_dos.py plan SEGS
    batch_dos.py run SEGS [--jobs N] [--limit N] [--only FUN_X,...] [--commit] [--max-cost USD]
                          [--budget USD] [--timeout MIN] [--retry-failed]
    batch_dos.py prepare FUN_X DIR         make one task directory, run no agent

SEGS is a comma list of segment starts (S80330 or 0x80330), or `combat`: the segments where at
least three routines address the battle-unit table g_922A directly. Each segment's unmatched
routines run in turn, callees first; up to --jobs segments run at once.

An agent (Opus 5.5, high effort) works in its own directory under --runs-dir with copies of the
segment's source, MOM.H, symbols.json and AGENTS.md, the target listing and the harness, and never
sees the repository. A run counts when pristine harness copies match the target and every routine
already matched in its file, and the lines it added hold no assembly. The driver then merges the
run's source file and MOM.H into the version with git merge-file (a conflict re-queues the routine
once), adds the routine to matches.json and the names it bound to symbols.json, re-verifies the
whole version, undoing the merge if anything stops matching, and with --commit commits those
files. Every attempt appends a row to batch.jsonl in --runs-dir; a routine with an attempt there
that was not integrated is skipped unless --retry-failed.
"""
import argparse
import concurrent.futures as cf
import datetime as dt
import json
import os
import re
import shutil
import subprocess
import sys
import threading

MATCHING = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(MATCHING)
REPO = os.path.dirname(TOOLS)
sys.path[:0] = [MATCHING, TOOLS, os.path.join(MATCHING, 'bench')]
from match_dos import Exe, listing, load_symbols  # noqa: E402
from inventory_dos import Inventory  # noqa: E402
from run_bench import NOT_C, ensure_python, run_agent  # noqa: E402

VERSION = os.path.join(REPO, 'mom131')
EXE = json.load(open(os.path.join(MATCHING, 'bench', 'tasks.json'),
                     encoding='utf-8'))['engines']['mom131']['exe']
AGENT = 'opus-high'                                     # AGENTS.md: Opus 5.5 on high effort
DEFAULT_RUNS = os.path.join(os.path.dirname(REPO), 'matching-runs')
BIND = re.compile(r'^\s+_(\w+) = (code|ds):0x([0-9A-F]+)$', re.M)
TRAILER = 'Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>'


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
    write_lf(os.path.join(VERSION, 'matches.json'),
             '{\n  "bcc": ' + json.dumps(man['bcc']) + ',\n  "routines": [\n'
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


def queue(inv, base, matched):
    """The segment's unmatched routines, each after the routines of the segment it calls."""
    left = {at for at in inv.routines if inv.seg_of(at)[1] == base and at not in matched}
    out = []
    while left:
        ready = sorted(a for a in left if not (inv.routines[a]['callees'] & (left - {a})))
        nxt = ready[0] if ready else min(left)
        out.append(nxt)
        left.remove(nxt)
    return out


# ---------------------------------------------------------------------------------------------
# One task directory

def prepare(run_dir, base, at, exe_path):
    man = manifest()
    sf = segfile(base)
    src = os.path.join(run_dir, 'src')
    os.makedirs(src)
    os.makedirs(os.path.join(run_dir, '_base'))
    text = read_lf(os.path.join(VERSION, sf)) or '/*\n */\n#include "MOM.H"\n'
    for f, t in ((sf, text), ('MOM.H', read_lf(os.path.join(VERSION, 'MOM.H')))):
        write_lf(os.path.join(src, f), t)
        write_lf(os.path.join(run_dir, '_base', f), read_lf(os.path.join(VERSION, f)))
    shutil.copy2(os.path.join(VERSION, 'symbols.json'), run_dir)
    shutil.copy2(os.path.join(REPO, 'AGENTS.md'), run_dir)
    shutil.copy2(os.path.join(MATCHING, 'match_dos.py'), os.path.join(run_dir, 'match.py'))
    shutil.copy2(os.path.join(TOOLS, 'resolve_dos_overlays.py'), run_dir)

    def config(target, name):
        return {'exe': exe_path, 'target': f'0x{target:X}', 'routine': '_' + name,
                'bcc': man['bcc'], 'src': 'src', 'build': 'build', 'symbols': 'symbols.json'}
    json.dump(config(at, fun(at)), open(os.path.join(run_dir, 'match.json'), 'w'), indent=1)
    others = [r for r in man['routines'] if r['file'] == sf]
    for r in others:
        name = r['routine'].lstrip('_')
        json.dump(config(int(r['target'], 0), name),
                  open(os.path.join(run_dir, f'match-{name}.json'), 'w'), indent=1)
    write_lf(os.path.join(run_dir, 'target.txt'),
             listing(Exe(exe_path), at, symbols=load_symbols(os.path.join(run_dir, 'symbols.json'))))
    names = [r['routine'].lstrip('_') for r in others]
    note = ('- Already matched in this file, and must still match: '
            + ', '.join(names) + '. Check each with `python match.py --config match-NAME.json`.\n'
            if names else '')
    prompt = open(os.path.join(MATCHING, 'prompt_mom131.md'), encoding='utf-8').read().format(
        target=f'0x{at:X}', routine=fun(at), segfile=sf, bcc=man['bcc'], others=note)
    write_lf(os.path.join(run_dir, 'TASK.md'), prompt)
    return prompt, names


def judge(run_dir, at, others, base):
    """Check the run with pristine harness copies: (verdict, bindings, detail)."""
    vdir = os.path.join(run_dir, '_verify')
    shutil.rmtree(vdir, ignore_errors=True)
    shutil.copytree(os.path.join(run_dir, 'src'), os.path.join(vdir, 'src'))
    shutil.copy2(os.path.join(run_dir, 'symbols.json'), vdir)
    sf = segfile(base)
    old = read_lf(os.path.join(run_dir, '_base', sf)).splitlines()
    added = [ln for ln in read_lf(os.path.join(vdir, 'src', sf)).splitlines() if ln not in old]
    added += [ln for ln in read_lf(os.path.join(vdir, 'src', 'MOM.H')).splitlines()
              if ln not in read_lf(os.path.join(run_dir, '_base', 'MOM.H')).splitlines()]
    m = next((NOT_C.search(ln) for ln in added if NOT_C.search(ln)), None)
    if m:
        return 'not_c', {}, f'adds {m.group(0)}'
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


def integrate(run_dir, base, at, bindings, exe_path, commit):
    sf = segfile(base)
    files = [sf, 'MOM.H', 'matches.json', 'symbols.json']
    saved = {f: read_lf(os.path.join(VERSION, f)) if os.path.exists(os.path.join(VERSION, f)) else None
             for f in files}
    tmp = os.path.join(run_dir, '_merge')
    os.makedirs(tmp, exist_ok=True)
    merged = {}
    for f in (sf, 'MOM.H'):
        text, conflicts = merge(saved[f] or '', read_lf(os.path.join(run_dir, '_base', f)),
                                read_lf(os.path.join(run_dir, 'src', f)), tmp)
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
    r = subprocess.run([sys.executable, os.path.join(MATCHING, 'match_dos.py'), 'verify', VERSION,
                        exe_path], capture_output=True, text=True)
    write_lf(os.path.join(run_dir, 'version-verify.txt'), r.stdout + r.stderr)
    if r.returncode != 0:
        for f, t in saved.items():
            if t is None:
                os.remove(os.path.join(VERSION, f))
            else:
                write_lf(os.path.join(VERSION, f), t)
        lastline = (r.stdout.strip().splitlines() or [''])[-1]
        return 'version_broke', lastline
    if commit:
        paths = [os.path.join('mom131', f) for f in files]
        subprocess.run(['git', 'add', '--'] + paths, cwd=REPO, check=True, capture_output=True)
        subprocess.run(['git', 'commit', '-q', '-F', '-', '--'] + paths, cwd=REPO, check=True,
                       input=f'mom131: match {fun(at)} in {sf}\n\n{TRAILER}\n', text=True)
        head = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], cwd=REPO,
                              capture_output=True, text=True).stdout.strip()
        return 'integrated', head
    return 'integrated', ''


# ---------------------------------------------------------------------------------------------
# The batch

class Batch:
    def __init__(self, a):
        self.a = a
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
        return {r for r, o in seen.items() if 'integrated' not in o and o - {'conflict'}}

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
        prompt, others = prepare(run_dir, base, at, self.a.exe)
        s = run_agent(AGENT, prompt, run_dir, self.a.runs_dir, self.a.timeout, self.a.budget)
        verdict, bindings, detail = judge(run_dir, at, others, base)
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
        requeued = set()
        while todo:
            at = todo.pop(0)
            if not self.may_start():
                return
            try:
                outcome = self.attempt(base, at)
            except Exception as e:      # one broken attempt does not stop the segment
                print(f'{fun(at)}: driver error {e!r}', flush=True)
                continue
            if outcome == 'conflict' and at not in requeued:
                requeued.add(at)
                todo.append(at)


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    for name in ('plan', 'run'):
        p = sub.add_parser(name)
        p.add_argument('segs')
        p.add_argument('--only', help='comma list of FUN_ names to restrict the work to')
        p.add_argument('--exe', default=EXE)
        p.add_argument('--runs-dir', default=DEFAULT_RUNS)
        p.add_argument('--retry-failed', action='store_true')
    r = sub.choices['run']
    r.add_argument('--jobs', type=int, default=1, help='segments at once')
    r.add_argument('--limit', type=int, help='agents to start in all')
    r.add_argument('--max-cost', type=float, help='USD; no agent starts past it')
    r.add_argument('--budget', type=float, default=10, help='USD cap per agent')
    r.add_argument('--timeout', type=float, default=60, help='minutes per agent')
    r.add_argument('--commit', action='store_true', help='commit each integrated routine')
    p = sub.add_parser('prepare')
    p.add_argument('routine')
    p.add_argument('dir')
    p.add_argument('--exe', default=EXE)
    a = ap.parse_args()

    inv = Inventory(a.exe)
    inv.run()
    if a.cmd == 'prepare':
        at = int(a.routine.upper().removeprefix('FUN_'), 16)
        if at not in inv.routines:
            sys.exit(f'{a.routine}: not a routine the inventory finds')
        prepare(a.dir, inv.seg_of(at)[1], at, a.exe)
        print('prepared', a.dir)
        return 0
    matched = {int(r['target'], 0) for r in manifest()['routines']}
    only = {int(n.upper().removeprefix('FUN_'), 16) for n in a.only.split(',')} if a.only else None
    os.makedirs(a.runs_dir, exist_ok=True)
    batch = Batch(a) if a.cmd == 'run' else None
    skip = set() if a.retry_failed or not os.path.exists(os.path.join(a.runs_dir, 'batch.jsonl')) \
        else (batch or Batch(a)).failed_before()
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
