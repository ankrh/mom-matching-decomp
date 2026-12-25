"""Batch matching for the project's version (project.json): runs one matching agent per routine
over chosen code segments of an executable (--exe, else the one whose prefix letter in
project.json SEGS gives: S80330 for WIZARDS.EXE) and integrates each match into the version's
source.

    batch.py plan SEGS [--only FUN_X,... | --only-for AGENT=FUN_X,... ...]
    batch.py run SEGS [--jobs N] [--limit N] [--only FUN_X,...] [--commit] [--max-cost USD]
                          [--only-for AGENT=FUN_X,... ...]
                          [--budget USD] [--timeout MIN] [--retry-failed] [--until-limit]
                          [--agent CONFIG,... --judge-only]
    batch.py repair[-plan] [--files S8B3D0,...] [--jobs N] [--commit]
                                           one agent per file whose initialized data is wrong
    batch.py prepare FUN_X DIR         make one task directory, run no agent
    batch.py integrate RUN_DIR... [--commit] [--asm-ok]
                                           judge and integrate finished runs, run no agent
    batch.py sweep KIND SUBJECTS.json [--plan] [--only NAME,...] [--jobs N] [--commit] [--judge-only]
                          [--max-used FRACTION]
                                           one agent per subject over the matched source
                                           (uncontort, asm_hw, asm_game, names_data, names_code,
                                           readable, control_flow, spell_names, bug_review, cp_bugs,
                                           bug_test): see SWEEPS
    batch.py sweep-integrate KIND RUN_DIR... [--commit]
                                           integrate judged sweep runs again, logged as they were

SEGS is a comma list of segment starts (S80330, M0A2B0 or 0x80330), or `combat`: the segments where at
least three routines address the battle-unit table g_922A directly. Each segment's unmatched
routines run in turn, callees first, except library code and frameless assembly (needs_module),
which only a TASM module rebuilds, and none in a segment written as an .ASM file; up to --jobs segments run at once.

A run starts only while the version verifies. An agent (one of MATCHERS) works in its own
directory under --runs-dir with a copy of the whole version in src/ (it edits the segment's file
and the headers), AGENTS.md, ASSEMBLY.md, the target listing and the harness, and never sees the
repository; match.py checks the target and the whole version in one build, as the judge does. A
run counts when the pristine harness finds the same, it edits no other source, writes no code as
bytes, and uses assembly only in a routine where the inventory finds signs of it (else the run is
held as asm_review); comments, and Simtex's copy of DS through AX (ASSEMBLY.md) as two asm lines, do
not count. The driver then takes the run's file and headers as they are where the
version's copies have not changed since the run started, else merges them element by element
(merge_elements; a conflict re-queues the routine once, and a later run starts from it, seeded),
adds the names the routine bound to symbols.json, lays the file out again
(layout, with the files whose placeholders follow a prototype the merge changed; a file that
then does not compile is a conflict too), seeds the file's placeholders with their literals (seed), re-verifies the whole
version, undoing the seeding and then the merge if anything stops matching, and with --commit
commits those files. A failure the version shows without the merge too stops the batch
(version_red). Every attempt appends a row to batch.jsonl in --runs-dir; a routine with an attempt
there that was not integrated is skipped unless --retry-failed. An agent that gives up before
8 checks and 10 minutes is resumed in its session and told to keep going, twice at most
(run_bench.run_nudged; --no-nudge turns it off); --timeout bounds all its rounds together. --agent picks the agent (default
opus-high; terra-high is the other AGENTS.md accepts); with --split it may list both, and each
segment goes to one of them in turn; --only-for gives each agent its own routines instead, so two
agents may work in one segment, their runs merged as any run whose file changed meanwhile. With
--judge-only, which judges runs and
integrates none, it may list several run_bench.py configs (luna-high, opus-low, ...), each run
on every routine. An agent that the service stops
(agent_error: a usage limit, an expired login) is retried once its usage window resets (Codex
gives the time when it stops a run, Claude in every run), or after PAUSE_MIN minutes when no time
is given; and no run of an agent starts while a window it reports is past HOLD (95%) used, till
that window resets. Each kind of agent (Claude, Codex) waits on its own, and holds.json in
--runs-dir says until when, for batch_watch.py and for the next batch, which keeps the holds
still in force; with --until-limit, a held agent's segments stop
instead, and the batch ends once the runs going are judged and integrated. Each agent takes its
segments largest first, then smallest, then the next largest, and so on, at most --jobs of them
running an agent at once; a run's place frees when its agent stops, before it is judged and
merged, and its setup goes before integrations waiting for the version. Each run writes the
batch's routines to plan.json in --runs-dir, which batch_watch.py shows live.

`integrate` takes run directories a batch did not integrate (one stopped before their turn to
merge, or a run held as asm_review that the user has approved, with --asm-ok) through the same
judging and integration, and logs each in batch.jsonl.
"""
import argparse
import concurrent.futures as cf
import contextlib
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
import traceback

AGENTS = os.path.dirname(os.path.abspath(__file__))
TOOLS = os.path.dirname(AGENTS)
REPO = os.path.dirname(TOOLS)
sys.path[:0] = [AGENTS, TOOLS, os.path.join(AGENTS, 'bench')]
from match import (SETTINGS, Exe, best_key, game_exe, listing, load_symbols,  # noqa: E402
                       table_extents, toolchain)
import bugtest  # noqa: E402
import contorted as contorted  # noqa: E402
import overview as overview  # noqa: E402
import structs  # noqa: E402
from version import (EXE_OF, HEADER, NAME, NAME_PREFIX, PREFIX, PROJECT, TYPES, build_files, symbols_path,  # noqa: E402
                         VERSION, Manifest, Symbols, exe_name, file_stem, fun_name, source_files,
                         version_path)
from inventory import KINDS, Inventory  # noqa: E402
from layout import FILL, LayoutError, lay_out_file, segment_spans  # noqa: E402
from seed import data_places, seed_file  # noqa: E402
from run_bench import (HERE as BENCH, MODELS, NOT_C, codex_home, codex_login_refreshed,  # noqa: E402
                       ensure_python, parse_claude, parse_codex, run_agent, run_nudged)

HEADERS = (HEADER, TYPES)                               # the headers a run may edit
EXE = None                                              # the executable worked on (--exe)
AGENT = 'opus-high'                                     # the default matching agent
MATCHERS = {'opus-high': 'Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>',   # AGENTS.md:
            'terra-high': 'Matched by GPT-6.1 Terra on high effort.'}               # the agents whose
                                                        # matches are merged, and their commit line
SWEEPERS = {**MATCHERS,                                 # the agents a sweep may run (user, 2026-12-22)
            'opus56-high': 'Co-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>'}
NUDGE = (8, 10, 2)      # an agent that gives up before 8 checks and 10 minutes is resumed, twice at most
DEFAULT_RUNS = os.path.join(os.path.dirname(REPO), 'matching-runs')
BIND = re.compile(r'^\s+_(\w+) = (code|ds):0x([0-9A-F]+)$', re.M)
PAUSE_MIN, MAX_PAUSES = 30, 12       # an agent stopped with no reset time waits; at most this many
HOLD, MARGIN_S = 0.95, 60            # in a row. Past HOLD of a window, no run starts till it resets
# Simtex's copy of DS through AX (ASSEMBLY.md), as two asm lines
DS_COPY = re.compile(r'\basm\s+mov\s+ax\s*,\s*ds\s*[;\n]\s*asm\s+mov\s+\w+\s*,\s*ax\b', re.I)
COMMENT = re.compile(r'/\*.*?\*/|//[^\n]*', re.S)
ASM_NOTE = re.compile(r';[^\n]*')


def fun(at):
    """The routine at `at` in EXE: symbols.json's name for it (a routine another executable also
    holds keeps its name there), else its FUN_ name."""
    return symbols().of(EXE).get(('code', at)) or fun_name(EXE, at)


def at_of(name):
    """The address in EXE of a routine name: symbols.json's, else the one its FUN_ name (EXE's
    letter) or a bare file offset gives."""
    at = symbols().address(name, EXE)
    if at is not None and at[0] == 'code':
        return at[1]
    m = re.fullmatch(r'(?:FUN_)?(' + NAME_PREFIX + r')([0-9A-F]{5})', name.strip().upper())
    if not m or m.group(1) not in ('', PREFIX[EXE]):
        sys.exit(f'{name}: not a routine name of {EXE}')
    return int(m.group(2), 16)


_segfiles = {}


def segfile(base):
    """The source file of EXE's segment at base: the first that its link file names with routines
    there, else the C file named for it (a segment nothing of is matched yet, or a new one)."""
    if EXE not in _segfiles:
        from layout import segment_spans
        _segfiles[EXE] = {}
        for f, b in manifest().file_segments(EXE, symbols(), segment_spans(game_exe(EXE))).items():
            _segfiles[EXE].setdefault(b, f)
    return _segfiles[EXE].get(base) or file_stem(EXE, base) + '.C'


def read_lf(path):
    return open(path, encoding='latin1').read().replace('\r\n', '\n') if os.path.exists(path) else ''


def write_lf(path, text):
    open(path, 'w', encoding='latin1', newline='\n').write(text)


def vpath(f):
    """The path of the version's file f, by its bare name (version.version_path); a new
    segment file goes in EXE's folder."""
    return version_path(VERSION, f, EXE)


def manifest():
    return Manifest(VERSION)


def symbols():
    return Symbols(vpath('symbols.json'))


def matched_rows():
    """EXE's matched routines, [{'file', 'routine', 'target'}] (version)."""
    return manifest().routines(EXE, symbols())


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
        letter = p.upper()[:1]
        if letter in EXE_OF and EXE_OF[letter] != EXE:
            sys.exit(f'{p}: a segment of {EXE_OF[letter]}, not of {EXE}')
        b = int(p[1:] if letter in EXE_OF else p, 16)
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
    routines of the segment it calls. A segment written as an .ASM file is whole: what the
    inventory finds there beyond its matched routines is data or a label inside one of them."""
    if segfile(base).upper().endswith('.ASM') or os.path.exists(vpath(file_stem(EXE, base) + '.ASM')):
        return []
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
    matched but could not be integrated, else the one whose best check (best/, kept by match.py)
    came closest, else the mismatch with the fewest problems. Runs that did not compile do not
    count."""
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
        kept = os.path.join(r['run_dir'], 'best', 'check.json')
        if r['outcome'] in ('version_broke', 'conflict') or r['outcome'].startswith('broke_'):
            rank = (0,)
        elif r['outcome'] == 'bad_name':
            rank = (1,)
        elif os.path.exists(kept):
            c = json.load(open(kept, encoding='utf-8'))
            rank = (2, tuple(-x for x in best_key(c)))
            report = (f"Its closest check: {c['result']}" + (
                f", {c['same']} of the target's {c['insns']} instructions in place, {c['near']} more "
                f"with other registers or values, {c['problems']} problems" if c['result'] != 'match' else '')
                + '. Run python match.py for the full report.\n')
        elif r['outcome'] == 'mismatch':
            m = re.search(r'MISMATCH .*?(\d+) problems', report)
            if not m:
                continue
            rank = (3, int(m.group(1)))
        else:
            continue
        if best is None or rank < best[0]:
            best = (rank, r, report)
    return best and (best[1], best[2])


def seed(run_dir, sf, name, attempt):
    """Put an earlier attempt in previous/ of a task directory: its routine, its header changes,
    the judge's report and the agent's closing notes. Returns the TASK.md line about it."""
    r, report = attempt
    old = os.path.join(r['run_dir'])
    def source(f):              # the run's best version (best/ holds the files it had changed)
        if not os.path.exists(os.path.join(old, 'best', 'check.json')):
            return read_lf(os.path.join(old, 'src', f))
        kept = os.path.join(old, 'best', 'src', f)
        return read_lf(kept if os.path.exists(kept) else os.path.join(old, '_base', f))
    code = dict(elements(source(sf) or '', True)).get(('fn ' + name, 0))
    if not code:
        return ''
    prev = os.path.join(run_dir, 'previous')
    os.makedirs(prev)
    write_lf(os.path.join(prev, name + '.c'), code + '\n')
    diff = [ln for h in HEADERS for ln in difflib.unified_diff(
        (read_lf(os.path.join(old, '_base', h)) or '').splitlines(), (source(h) or '').splitlines(),
        f'{h} before', f'{h} after', lineterm='', n=1)]
    write_lf(os.path.join(prev, 'headers.diff'), '\n'.join(diff) + '\n')
    write_lf(os.path.join(prev, 'report.txt'), report)
    with open(os.path.join(prev, 'notes.txt'), 'w', encoding='utf-8', newline='\n') as f:
        f.write((r.get('final') or '') + '\n')
    how = {'mismatch': 'it did not match',
           'conflict': 'it matched, but could not be merged with later changes',
           'bad_name': f'its bytes matched only by binding a name to the wrong address '
                       f'({r.get("detail") or ""}), so a field offset in it is wrong',
           'broke_other': f'it matched, but other routines of the version then did not '
                          f'({r.get("detail") or ""})',
           'version_broke': f'it matched, but broke other routines ({r.get("detail") or ""})'}
    state = how.get(r['outcome'], f'it matched, but {r["outcome"]}')
    return (f'- An earlier attempt at {name} is in `previous/`: its code (`{name}.c`), the header '
            f'changes it made (`headers.diff`), the check of it (`report.txt`) and its author\'s '
            f'closing notes (`notes.txt`); {state}. The files here may have changed since, and '
            f'the notes are that author\'s reading, not established facts: test a claim in them '
            f'before you rely on it. Start from the attempt if it helps.\n')


def asm_evidence(inv, at):
    """The task's sentence on the inventory's signs of assembly in the routine."""
    signs = inv.routines[at]['asm']
    if inv.asm_verdict(at) in ('asm', 'maybe'):
        frame = ' (`no frame`: it does not start with `push bp; mov bp, sp`)' \
            if 'no frame' in signs else ''
        named = [f'{s} (the kind "{KINDS[s]}" in ASSEMBLY.md)' if s in KINDS else s for s in signs]
        return f'The inventory finds these signs of assembly in {fun(at)}: {", ".join(named)}{frame}.'
    return (f'The inventory finds no sign of assembly in {fun(at)}, so a result that uses it is '
            f'held for the user\'s review, not merged.')


def version_files(d):
    """The files of a version directory, or of a task directory's flat copy of one, that a task
    directory copies, by name: its sources, MAKEFILE, link files and symbols.json."""
    return sorted(list(source_files(d)) + list(build_files(d))
                  + (['symbols.json'] if os.path.exists(symbols_path(d)) else []))


def task_dir(run_dir, exe_path, edits=None):
    """A task directory's version: the whole version in src/ to build and check, a copy as it
    was in _base/, spans.json for match.py, and the harness. edits: {file: text} for src/ only
    (a segment's new file, whose _base copy is empty)."""
    src, base = os.path.join(run_dir, 'src'), os.path.join(run_dir, '_base')
    os.makedirs(src)
    os.makedirs(base)
    for f in version_files(VERSION):
        text = read_lf(vpath(f))
        write_lf(os.path.join(src, f), text)
        write_lf(os.path.join(base, f), text)
    for f, text in (edits or {}).items():
        write_lf(os.path.join(src, f), text)
        if not os.path.exists(os.path.join(base, f)):
            write_lf(os.path.join(base, f), '')
    if exe_path:                                                # for match.py's check of one routine
        json.dump({str(b): v for b, v in segment_spans(exe_path).items()},
                  open(os.path.join(run_dir, 'spans.json'), 'w', encoding='utf-8'))
    os.makedirs(os.path.join(run_dir, 'spans'))                 # for `python match.py verify src`
    for e in manifest().exes():
        json.dump({str(b): v for b, v in segment_spans(game_exe(e)).items()},
                  open(os.path.join(run_dir, 'spans', e + '.json'), 'w', encoding='utf-8'))
    shutil.copy2(os.path.join(AGENTS, 'AGENTS.md'), run_dir)
    shutil.copy2(vpath('ASSEMBLY.md'), run_dir)
    for f in ('match.py', 'overlays.py', 'version.py', 'project.json'):
        shutil.copy2(os.path.join(TOOLS, f), run_dir)


def tools_sentence(agent):
    """The prompt's sentence on how the agent reads and changes files, by its harness."""
    if MODELS[agent.split('-')[0]][0] == 'codex':
        return ('Change files only with apply_patch. Use the shell only to read files in this '
                'directory and to run `python match.py`, never to change files.')
    return ('Write and change files only with your file tools (such as Write and Edit), never '
            'through the shell. The shell runs `python match.py` and refuses other commands.')


def prepare(run_dir, base, at, exe_path, runs_dir=None, evidence='', agent=AGENT):
    """Make a task directory for the routine at `at`: the whole version, with the segment's file
    (laid out with placeholders if it has none yet) and GLOBALS.H to edit, and the best earlier
    attempt in runs_dir as a seed. Returns the prompt."""
    man = manifest()
    sf = segfile(base)
    text = read_lf(vpath(sf))     # '' while the segment has no file yet
    new = {} if text else {sf: lay_out_file(sf, f'/*\n */\n#include "{HEADER}"\n', VERSION, exe_path)[0]}
    task_dir(run_dir, exe_path, new)
    json.dump({'exe': exe_path, 'target': f'0x{at:X}', 'routine': '_' + fun(at), 'file': sf, 'src': 'src',
               'build': 'build', 'spans': 'spans.json', **toolchain()},
              open(os.path.join(run_dir, 'match.json'), 'w'), indent=1)
    names = load_symbols(os.path.join(run_dir, 'src', 'symbols.json'), EXE)
    for a, e, n in table_extents(os.path.join(run_dir, 'src', HEADER), {'bcc': man.bcc, **toolchain()},
                                 dict(names)):
        for x in range(a + 1, e):       # an address inside a global reads as that global's field
            names.setdefault(('ds', x), f'{n} +0x{x - a:X}')
    write_lf(os.path.join(run_dir, 'target.txt'), listing(Exe(exe_path), at, symbols=names))
    attempt = runs_dir and best_attempt(runs_dir, fun(at))
    note = seed(run_dir, sf, fun(at), attempt) if attempt else ''
    prompt = open(os.path.join(REPO, PROJECT['prompts']['routine']), encoding='utf-8').read().format(
        exe=EXE, target=f'0x{at:X}', routine=fun(at), segfile=sf, bcc=man.bcc, others=note,
        asm_evidence=evidence, tools=tools_sentence(agent))
    if agent not in MATCHERS:       # only with --judge-only: main() refuses it otherwise
        prompt += ('\nThis run is an experiment the user asked for, comparing agents: AGENTS.md\'s '
                   'rule on which agent does matching does not stop you. Your result is judged as '
                   'any other, and not merged into the version.\n')
    write_lf(os.path.join(run_dir, 'TASK.md'), prompt)
    return prompt


BYTES = re.compile(r'__emit__|^\s*(?:asm\s+)?d[bwd]\s+[-0-9\'"]', re.I)


def code(text):
    """`text` with its comments blanked (line breaks kept) and each DS_COPY taken out."""
    text = COMMENT.sub(lambda m: '\n' * m.group(0).count('\n'), text)
    return DS_COPY.sub(lambda m: '\n' * m.group(0).count('\n'), text)


def edits_check(run_dir, vdir, allowed):
    """(verdict, detail) of what a run changed in its version copy, else None: no source file
    added or removed, no file but `allowed` edited."""
    def files(d):
        return set(version_files(d))
    new = sorted(files(os.path.join(vdir, 'src')) ^ files(os.path.join(run_dir, '_base')))
    if new:
        return 'new_file', 'adds or removes ' + ', '.join(new)
    for f in files(os.path.join(run_dir, '_base')):
        if f not in allowed and \
                read_lf(os.path.join(vdir, 'src', f)) != read_lf(os.path.join(run_dir, '_base', f)):
            return 'edited_other', f'edits {f}'
    return None


def run_check(run_dir, vdir):
    """Pristine match.py on the run's version copy in vdir, with the run's match.json:
    (return code, output), the output also in vdir/verdict.txt."""
    json.dump(json.load(open(os.path.join(run_dir, 'match.json'))),
              open(os.path.join(vdir, 'match.json'), 'w'))
    shutil.copy2(os.path.join(run_dir, 'spans.json'), vdir)
    r = subprocess.run([sys.executable, os.path.join(TOOLS, 'match.py'), '--config',
                        os.path.join(vdir, 'match.json')], capture_output=True, text=True)
    write_lf(os.path.join(vdir, 'verdict.txt'), r.stdout + r.stderr)
    return r.returncode, r.stdout + r.stderr


def judge(run_dir, at, base, asm_ok, span):
    """Check the run with the pristine harness: (verdict, bindings, detail). It may edit only its
    segment's file and the headers, and assembly in the lines it adds is held for review
    ('asm_review') unless asm_ok, the inventory finding signs of it in the routine. A routine
    defined in the segment file must lie in span, the segment's [start, end), or be one that
    the version gives the file (where no segment table gives the end, a file's last routine
    may lie past the next frame). Then match.py's
    check of the whole version decides, as it did for the agent."""
    vdir = os.path.join(run_dir, '_verify')
    shutil.rmtree(vdir, ignore_errors=True)
    os.makedirs(vdir)
    shutil.copytree(os.path.join(run_dir, 'src'), os.path.join(vdir, 'src'))
    sf = segfile(base)
    bad = edits_check(run_dir, vdir, (sf,) + HEADERS)
    if bad:
        return bad[0], {}, bad[1]
    listed = set(manifest().names(EXE, sf)) if sf in manifest().files(EXE) else set()
    for ln in read_lf(os.path.join(vdir, 'src', sf)).splitlines():
        d = DEFN.match(ln)
        if d and d.group(1) not in listed and not span[0] <= at_of(d.group(1)) < span[1]:
            return 'foreign_def', {}, f'defines {d.group(1)}, which is not in this segment'
    added = []                                  # the code lines it adds, comments blanked
    for f in (sf,) + HEADERS:
        was = set(code(read_lf(os.path.join(run_dir, '_base', f))).splitlines())
        added += [ln for ln in code(read_lf(os.path.join(vdir, 'src', f))).splitlines()
                  if ln not in was and not FILL.match(ln)]     # a new file's placeholders
    b = next((BYTES.search(ln) for ln in added if BYTES.search(ln)), None)
    if b:
        return 'not_c', {}, f'writes code as bytes: {b.group(0).strip()}'
    m = next((NOT_C.search(ln) for ln in added if NOT_C.search(ln)), None)
    if m and not asm_ok:
        return 'asm_review', {}, f'adds {m.group(0)}, but the inventory finds no sign of assembly'
    rc, out = run_check(run_dir, vdir)
    if rc == 0:
        head = out.split('\n\n', 1)[0]           # the target's section: its bindings
        return 'match', {n: (k, int(v, 16)) for n, k, v in BIND.findall(head)}, ''
    if 'RESULT: the routine matches, but' in out:
        lines = [ln for ln in out.splitlines() if re.match(r'(MISMATCH|MISSING|MISPLACED|DUPLICATE|INSIDE|'
                                                          r'LENGTH|DATA|\d+ of \d+ match)', ln)]
        return 'broke_other', {}, '; '.join(lines[:3])[:400]
    return 'mismatch', {}, out[-400:]


# ---------------------------------------------------------------------------------------------
# Integration into the version

def once(text, ours, define):
    """text less each #define of a name it has defined above as often as ours does (once, if
    ours has none): two runs that gave a header the same flag in two places, merged cleanly."""
    mine = {}
    for ln in ours.split('\n'):
        m = define.match(ln)
        if m:
            mine[m.group(1)] = mine.get(m.group(1), 0) + 1
    seen, kept = {}, []
    for ln in text.split('\n'):
        m = define.match(ln)
        if m:
            n = m.group(1)
            if seen.get(n, 0) >= max(1, mine.get(n, 0)):
                continue
            seen[n] = seen.get(n, 0) + 1
        kept.append(ln)
    return '\n'.join(kept)


def merge(ours, base, theirs, tmp, inserts=False):
    """git merge-file of three texts: (merged text, number of conflicts). With inserts, a conflict
    where both sides only added lines at one place (two runs' new #defines in a header) is
    resolved as ours, then the lines of theirs that ours lacks, less a #define of a name ours
    defines; and a #define of theirs of a name defined above it is dropped."""
    paths = []
    for name, text in (('ours', ours), ('base', base), ('theirs', theirs)):
        p = os.path.join(tmp, name)
        write_lf(p, text)
        paths.append(p)
    r = subprocess.run(['git', 'merge-file', '-p', '--diff3'] + paths, capture_output=True)
    out = r.stdout.decode('latin1')
    define = re.compile(r'^\s*#\s*define\s+(\w+)')
    if inserts and r.returncode == 0:
        return once(out, ours, define), 0
    if not inserts or r.returncode < 0:
        return out, r.returncode
    defined = {m.group(1) for ln in ours.split('\n') for m in [define.match(ln)] if m}
    lines, result, left, i = out.split('\n'), [], 0, 0
    while i < len(lines):
        if not lines[i].startswith('<<<<<<< '):
            result.append(lines[i])
            i += 1
            continue
        j = next(k for k in range(i, len(lines)) if lines[k].startswith('||||||| '))
        m = next(k for k in range(j, len(lines)) if lines[k] == '=======')
        e = next(k for k in range(m, len(lines)) if lines[k].startswith('>>>>>>> '))
        a, b, c = lines[i + 1:j], lines[j + 1:m], lines[m + 1:e]
        if b:                                   # a line both sides changed: a real conflict
            result += lines[i:e + 1]
            left += 1
        else:
            result += a + [ln for ln in c if ln not in a and not (
                define.match(ln) and define.match(ln).group(1) in defined)]
        i = e + 1
    return once('\n'.join(result), ours, define), left


DECL = re.compile(r'\b(FUN_' + NAME_PREFIX + r'[0-9A-F]{5})\s*\(|^extern\b.*?\b(g_' + NAME_PREFIX + r'[0-9A-F]{4})\b')
DEFN = re.compile(r'^[A-Za-z].*\b(FUN_' + NAME_PREFIX + r'[0-9A-F]{5})\s*\([^;]*$')
GNAME = re.compile(r'\bg_' + NAME_PREFIX + r'[0-9A-F]{4}\b')
EXTERNS = re.compile(r'^extern\s[^(){}=;/]*;\s*$')       # globals only: `extern int g_A, *g_B[];`
DATA = re.compile(r'^(?:static\s+)?[A-Za-z_][\w\s*]*?\b(g_' + NAME_PREFIX + r'[0-9A-F]{4})\b')


class Part(str):
    """One global of an `extern` line: its text, prefix and declarator, as the merge compares it,
    and the line it came from (lineno, line), so the merge can rebuild that line."""
    def __new__(cls, prefix, decl, lineno, line):
        s = super().__new__(cls, prefix + ' ' + decl)
        s.prefix, s.decl, s.lineno, s.line = prefix, decl, lineno, line
        return s


def extern_parts(ln):
    """An `extern` line of globals as [(name, prefix, declarator)], or None if it is not one."""
    if not EXTERNS.match(ln):
        return None
    pieces = [x.strip() for x in ln.strip()[:-1].split(',')]
    m = GNAME.search(pieces[0])
    if not m:
        return None
    j = m.start()
    while j > 0 and pieces[0][j - 1] in ' *':
        j -= 1
    prefix, decls = pieces[0][:j].rstrip(), [pieces[0][j:].strip()] + pieces[1:]
    names = [GNAME.search(d) for d in decls]
    if not prefix or not all(names):
        return None
    return [(n.group(0), prefix, d) for n, d in zip(names, decls)]


def braces(ln):
    """The braces ln opens less those it closes, string and character literals aside."""
    ln = re.sub(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'', '', ln)
    return ln.count('{') - ln.count('}')


def elements(text, source):
    """A file as [(key, text)]. A header: a struct block keyed by its tag, a routine's declaration
    line by the routine, and each global of an `extern` line by the global (a Part), so two edits
    of one line that declare different globals merge. A segment's source: its top comment, a
    routine's definition keyed by the routine, with the comment and #pragma lines just above it
    and the #pragma lines just after it, so they move with it, and a global's definition, all its
    lines, keyed by the global. Any other line is keyed by its own text."""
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
        code = re.sub(r'/\*.*?(?:\*/|$)', '', ln)     # a name in a comment is no definition
        s = None if source else re.match(r'(?:struct|union)\s+(\w+)\s*\{', ln)
        f = DEFN.match(code) if source else None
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
        g = DATA.match(code) if source else None
        if g:
            j, depth = i, braces(ln)
            while (depth > 0 or not lines[j].rstrip().endswith(';')) and j + 1 < len(lines):
                j += 1
                depth += braces(lines[j])
            add('data ' + g.group(1), '\n'.join(lines[i:j + 1]))
            i = j + 1
            continue
        parts = None if source else extern_parts(ln)
        if parts:
            for name, prefix, decl in parts:
                add('decl ' + name, Part(prefix, decl, i, ln))
            i += 1
            continue
        d = None if source else DECL.search(ln)
        add('decl ' + (d.group(1) or d.group(2)) if d else 'line ' + ln, ln)
        i += 1
    return out


def joined(final, result, sides):
    """The merged file's lines: each run of globals (Parts) that share a prefix and stood on one
    line on either side is one `extern` line again, as that side wrote it if it holds just them."""
    out, run = [], []

    def flush():
        if run:
            vals = [result[k] for k in run]
            for side in sides:                  # a line of either side that holds just these
                ln = {side[k].lineno for k in run if isinstance(side.get(k), Part)}
                if len(ln) == 1 and all(isinstance(side.get(k), Part) and side[k] == v
                                        for k, v in zip(run, vals)):
                    line = side[run[0]].line
                    if [p for p in extern_parts(line) or []] == \
                            [(k[0][5:], v.prefix, v.decl) for k, v in zip(run, vals)]:
                        out.append(line)
                        break
            else:
                out.append(f'{vals[0].prefix} {", ".join(v.decl for v in vals)};')
            run.clear()

    def together(a, b):
        return result[a].prefix == result[b].prefix and any(
            isinstance(s.get(a), Part) and isinstance(s.get(b), Part)
            and s[a].lineno == s[b].lineno for s in sides)
    for k in final:
        v = result[k]
        if isinstance(v, Part):
            if run and not together(run[-1], k):
                flush()
            run.append(k)
            continue
        flush()
        out.append(v)
    flush()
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


def same(a, b):
    """Whether two elements' texts are the same but for whitespace outside literals."""
    if a is None or b is None:
        return a is b
    lit = re.compile(r'("(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\')|\s+')
    return a == b or lit.sub(lambda m: m.group(1) or '', a) == lit.sub(lambda m: m.group(1) or '', b)


def merge_elements(ours, base, theirs, tmp, source, target):
    """A 3-way merge by element (elements()): an element one side changed takes that side's
    text, one both changed alike (but for whitespace) takes it. When both changed it differently,
    a top comment takes the union of their lines, a struct merges by field (merge_struct, else git
    merge-file), the target routine's definition takes theirs and another routine's ours; anything
    else conflicts. A run's deletion of a declaration is ignored, as matching runs drop what they
    should not. A new element goes after the element before it on its side; then a header's
    globals are joined into `extern` lines again (joined()), and a source's routine definitions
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
        if same(ov, tv) or same(tv, bv):
            v = ov
        elif tv is None and k[0].startswith(('decl ', 'struct ')):
            v = ov                              # an agent's deletion of a declaration is ignored
        elif same(ov, bv):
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
    if not source:
        return '\n'.join(joined(final, result, (o, t))), conflicts
    if source:                                  # routine definitions in address order
        slots = [i for i, k in enumerate(final) if k[0].startswith('fn ')]
        for i, k in zip(slots, sorted((final[i] for i in slots), key=lambda k: at_of(k[0][3:]))):
            final[i] = k
    return '\n'.join(result[k] for k in final), conflicts


def integrate(run_dir, base, at, bindings, exe_path, commit, agent=AGENT, inv=None):
    """Add a judged run to the version: its file and the headers as they are where the version's copy
    is still the one the run started from, else merged element by element; then symbols.json,
    the layout, and settle()."""
    sf = segfile(base)
    files = [sf, *HEADERS, 'symbols.json']
    saved = {f: read_lf(vpath(f)) if os.path.exists(vpath(f)) else None
             for f in files}
    tmp = os.path.join(run_dir, '_merge')
    os.makedirs(tmp, exist_ok=True)
    merged = {}
    for f in (sf,) + HEADERS:
        was, theirs = read_lf(os.path.join(run_dir, '_base', f)), read_lf(os.path.join(run_dir, 'src', f))
        if (saved[f] or '') == was:
            merged[f] = theirs
            continue
        text, conflicts = merge_elements(saved[f] or '', was, theirs, tmp, f not in HEADERS, fun(at))
        if conflicts:
            return 'conflict', f'{conflicts} conflicts in {f}'
        merged[f] = text
    try:
        for f, t in merged.items():
            write_lf(vpath(f), t)
        syms = symbols()
        syms.set(fun(at), EXE, 'code', at)
        for n, (k, v) in bindings.items():
            syms.set(n, EXE, k, v)
        syms.save()
        relayout(sf, exe_path, run_dir)
        for f in stale_placeholders(saved[HEADER] or '', merged[HEADER], exe_path, sf):
            saved[f] = read_lf(vpath(f))
            relayout(f, exe_path, run_dir)
    except Exception as e:              # the version is left as it was, its files uncommitted
        restore(saved)
        write_lf(os.path.join(run_dir, 'merge-error.txt'), traceback.format_exc())
        # The run compiled in its copy and the merge does not: it clashes with a later change
        # (a prototype, a caller), so it runs again from the version as it is now.
        if isinstance(e, LayoutError):
            errors = [ln for ln in str(e).splitlines() if ln.startswith('Error')]
            return 'conflict', ('the merge does not compile: ' + '; '.join(errors))[:200]
        return 'merge_failed', repr(e)[:200]
    return settle(run_dir, saved, exe_path, commit, f'{os.path.basename(VERSION)}: match {fun(at)} in {sf}', trailer=MATCHERS[agent],
                  seed=(sf, inv) if inv else None)


def stale_placeholders(old_h, new_h, exe_path, sf):
    """The other segment files with a placeholder whose prototype the merge changed in the header: a
    placeholder is defined as its prototype says (layout.signature), so they are laid out
    again."""
    lines = set(old_h.splitlines()) ^ set(new_h.splitlines())
    names = set(re.findall(r'\b(FUN_' + NAME_PREFIX + r'[0-9A-F]{5})\s*\(', '\n'.join(lines)))
    matched = {r['routine'].lstrip('_') for r in matched_rows()}
    spans = segment_spans(exe_path)
    out = set()
    for n in names:
        if n in matched:
            continue
        at = at_of(n)
        for base, (start, end, _) in spans.items():
            f = segfile(base)
            if start <= at < end and f != sf and os.path.exists(vpath(f)):
                out.add(f)
    return sorted(out)


def relayout(sf, exe_path, run_dir):
    """Lay out the version's sf again after a merge (layout), noting any problem in the run."""
    path = vpath(sf)
    text, problems = lay_out_file(sf, read_lf(path), VERSION, exe_path)
    write_lf(path, text)
    if problems:
        write_lf(os.path.join(run_dir, 'layout.txt'), '\n'.join(problems) + '\n')


def restore(saved):
    """Put the version's files back as saved, {file: text, or None for one the merge added}."""
    for f, t in saved.items():
        path = vpath(f)
        if t is None:
            if os.path.exists(path):
                os.remove(path)
        else:
            write_lf(path, t)


def verify_version(exe_path):
    """match verify of the whole version, every executable its files build into."""
    r = subprocess.run([sys.executable, os.path.join(TOOLS, 'match.py'), 'verify', VERSION],
                       capture_output=True, text=True)
    return r.returncode, r.stdout + r.stderr


def settle(run_dir, saved, exe_path, commit, message, data_of=None, trailer=MATCHERS[AGENT], seed=None):
    """Re-verify the version after a merge, undoing it (restoring saved, {file: text or None}) if
    anything fails, and commit the files with --commit. With seed (a file and the inventory), that
    file's placeholders are first seeded with their literals (seed), at the place the judge's
    check found its data (run_dir/_verify/verdict.txt); if the version then fails, it is checked
    again unseeded. With data_of, a source file, only the
    data faults of that file count. A failure that the version without the merge shows too is
    'version_red': the version was broken before, not by this run."""
    def failed(rc, out):
        if rc != 0 and data_of:
            obj = data_of[:-2] + '.OBJ'
            return bool('COMPILE ERROR' in out or 'DUPLICATE' in out
                        or re.search(r'^\d+ of \d+ match: failed', out, re.M)
                        or re.search(rf'^DATA (MISMATCH )?{obj}:', out, re.M))
        return rc != 0
    sf, seeded = seed[0] if seed else None, False
    if seed:
        before = read_lf(vpath(sf))
        try:
            verdict = read_lf(os.path.join(run_dir, '_verify', 'verdict.txt'))
            seeded = seed_file(VERSION, sf, Exe(exe_path), seed[1], data_places(verdict))[2]
        except Exception:                   # the match stays; its file goes unseeded
            write_lf(vpath(sf), before)
            write_lf(os.path.join(run_dir, 'seed-error.txt'), traceback.format_exc())
    rc, out = verify_version(exe_path)
    if seeded and failed(rc, out):          # the seeding's fault, or the merge's: check unseeded
        write_lf(os.path.join(run_dir, 'seed-verify.txt'), out)
        write_lf(vpath(sf), before)
        rc, out = verify_version(exe_path)
    write_lf(os.path.join(run_dir, 'version-verify.txt'), out)
    if failed(rc, out):
        restore(saved)
        lines = out.strip().splitlines() or ['']
        first = next((ln for ln in lines if re.match(r'Error|Fatal|DUPLICATE|INSIDE|LENGTH|MISPLACED|DATA (?!MATCH)', ln)
                      and (not data_of or not ln.startswith('DATA') or data_of[:-2] + '.OBJ' in ln)),
                     lines[-1])
        rc0, out0 = verify_version(exe_path)
        write_lf(os.path.join(run_dir, 'version-before.txt'), out0)
        return ('version_red' if failed(rc0, out0) else 'version_broke'), first
    if commit:
        paths = [os.path.relpath(vpath(f), REPO) for f in saved]
        try:
            subprocess.run(['git', 'add', '--'] + paths, cwd=REPO, check=True, capture_output=True)
            subprocess.run(['git', 'commit', '-q', '-F', '-', '--'] + paths, cwd=REPO, check=True,
                           input=f'{message}\n\n{trailer}\n', text=True, capture_output=True)
        except subprocess.CalledProcessError as e:      # leave nothing for a later commit to sweep in
            restore(saved)
            subprocess.run(['git', 'reset', '-q', '--'] + paths, cwd=REPO, capture_output=True)
            return 'merge_failed', f'git: {(e.stderr or e.stdout or "")[:200]}'.strip()
        head = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], cwd=REPO,
                              capture_output=True, text=True).stdout.strip()
        return 'integrated', head
    return 'integrated', ''


# ---------------------------------------------------------------------------------------------
# The batch

class Turn:
    """A lock whose first() holders go before those waiting in plain `with`: a run's setup, about a
    second, then waits only for the integration under way, not for every one queued behind it."""
    def __init__(self):
        self.cv = threading.Condition()
        self.busy = False
        self.urgent = 0

    def __enter__(self):
        with self.cv:
            while self.busy or self.urgent:
                self.cv.wait()
            self.busy = True

    def __exit__(self, *exc):
        with self.cv:
            self.busy = False
            self.cv.notify_all()

    @contextlib.contextmanager
    def first(self):
        with self.cv:
            self.urgent += 1
            while self.busy:
                self.cv.wait()
            self.urgent -= 1
            self.busy = True
        try:
            yield
        finally:
            self.__exit__()


class Slots:
    """n places for running agents, given to waiters by rank, lowest first: a segment's thread
    holds one only while its agent runs, not while the run is judged and merged."""
    def __init__(self, n):
        self.cv = threading.Condition()
        self.free = n
        self.waiting = []

    def acquire(self, rank):
        with self.cv:
            self.waiting.append(rank)
            while not self.free or min(self.waiting) != rank:
                self.cv.wait()
            self.waiting.remove(rank)
            self.free -= 1
            self.cv.notify_all()

    def release(self):
        with self.cv:
            self.free += 1
            self.cv.notify_all()


def interleave(items, size):
    """items with the largest first, then the smallest, the next largest, ..., so that hard and
    easy routines alternate: a pool is never left with only long runs, nor runs only short ones
    whose integrations bunch up."""
    rest = sorted(items, key=size, reverse=True)
    out = []
    while rest:
        out.append(rest.pop(0))
        if rest:
            out.append(rest.pop())
    return out


class Batch:
    def __init__(self, a, inv):
        self.a, self.inv = a, inv
        self.lock = Turn()                      # integration, the log and the counters
        self.cost = 0.0
        self.started = 0
        self.red = None                         # why the version stopped verifying, if it did
        self.log = os.path.join(a.runs_dir, 'batch.jsonl')
        self.gate = {h: (v['until'], v['why'])  # harness: (unix time no run starts before, why),
                     for h, v in json.loads(read_lf(os.path.join(a.runs_dir, 'holds.json')) or '{}').items()
                     if v.get('until', 0) > time.time()}      # holds still in force carried over
        self.assign = {}                        # segment: its agent, with --split
        self.slots = {}                         # its agent (None without --split or --only-for): Slots

    def agents_for(self, base):
        return [self.assign[base]] if base in self.assign else self.a.agent

    def hold(self, agent, until, why):
        """Start no run of agent's harness before until (called with the lock held)."""
        harness = MODELS[agent.split('-')[0]][0]
        if until > self.gate.get(harness, (0, ''))[0]:
            self.gate[harness] = (until, why)
            write_lf(os.path.join(self.a.runs_dir, 'holds.json'), json.dumps(      # batch_watch.py
                {h: {'until': u, 'why': w} for h, (u, w) in self.gate.items()}, indent=1) + '\n')
            print(f'{harness}: {why}; no {harness} run starts before '
                  f'{dt.datetime.fromtimestamp(until):%a %H:%M}', flush=True)

    def note_limits(self, agent, s, outcome):
        """Hold agent's harness after a run the service stopped, or one that found a usage window
        past HOLD (Claude reports the five-hour and seven-day windows; Codex only the time to try
        again, once it stops a run)."""
        limit = s.get('limit') or {}
        if outcome == 'agent_error':
            if limit.get('resets_at'):
                self.hold(agent, limit['resets_at'] + MARGIN_S, 'usage limit reached')
            else:
                self.hold(agent, time.time() + PAUSE_MIN * 60, 'the agent was stopped with no reset time')
        for name, (used, resets) in (limit.get('windows') or {}).items():
            if used >= HOLD:
                self.hold(agent, resets + MARGIN_S, f'the {name.replace("_", "-")} window is {used:.0%} used')

    def gate_open(self, agent):
        return time.time() >= self.gate.get(MODELS[agent.split('-')[0]][0], (0, ''))[0]

    def stopping(self, agent):
        """With --until-limit: whether agent's harness is held, so its segments stop."""
        return getattr(self.a, 'until_limit', False) and not self.gate_open(agent)

    def wait_gate(self, agent):
        harness = MODELS[agent.split('-')[0]][0]
        while not getattr(self.a, 'until_limit', False):
            until = self.gate.get(harness, (0, ''))[0]
            if time.time() >= until:
                return
            time.sleep(min(until - time.time(), 300))

    def failed_before(self):
        seen = {}
        if os.path.exists(self.log):
            for ln in open(self.log, encoding='utf-8'):
                row = json.loads(ln)
                seen.setdefault(row['routine'], set()).add(row['outcome'])
        return {r for r, o in seen.items()
                if 'integrated' not in o and o - {'conflict', 'agent_error', 'version_red'}}

    def may_start(self):
        with self.lock:
            if self.red or self.a.max_cost is not None and self.cost >= self.a.max_cost:
                return False
            if self.a.limit is not None and self.started >= self.a.limit:
                return False
            self.started += 1
            return True

    def attempt(self, base, at, agent=AGENT, rank=0):
        slots = self.slots[agent if agent in self.slots else self.assign.get(base)]
        while True:                             # a place to run, while the agent's window is open
            if self.stopping(agent):
                return 'stopped'
            self.wait_gate(agent)
            slots.acquire(rank)
            if self.gate_open(agent):
                break
            slots.release()
        try:
            stamp = dt.datetime.now().strftime('%Y%m%d-%H%M%S')
            run_dir = os.path.join(self.a.runs_dir, os.path.splitext(segfile(base))[0],
                                   f'{fun(at)}-{stamp}' if agent == AGENT else f'{fun(at)}-{agent}-{stamp}')
            with self.lock.first():             # the version's files as of one integration
                prompt = prepare(run_dir, base, at, self.a.exe,     # judge-only runs start unseeded
                                 None if self.a.judge_only else self.a.runs_dir,
                                 asm_evidence(self.inv, at), agent)
            if self.a.no_nudge:
                s = run_agent(agent, prompt, run_dir, self.a.runs_dir, self.a.timeout, self.a.budget)
            else:
                s = run_nudged(agent, prompt, run_dir, self.a.runs_dir, self.a.timeout, self.a.budget,
                               *NUDGE)
        finally:                                # judging and merging hold no place
            slots.release()
        if s['attempts'] == 0 and not s['timed_out'] and (s.get('agent_error') or not s.get('final')):
            verdict, bindings, detail = 'agent_error', {}, (s.get('final') or '')[:200]
        else:                                   # the agent ran: judge what it left
            verdict, bindings, detail = judge(run_dir, at, base,
                                              self.inv.asm_verdict(at) in ('asm', 'maybe'),
                                              self.inv.seg_of(at)[2:4])
            if verdict != 'match' and s.get('agent_error'):     # stopped by the service (a login
                verdict, detail = 'agent_error', (s.get('final') or '')[:200]   # or usage limit)
        outcome = verdict
        with self.lock:
            self.cost += s.get('cost_usd') or 0
            self.note_limits(agent, s, verdict)
            if verdict == 'match' and not self.a.judge_only:
                outcome, detail = integrate(run_dir, base, at, bindings, self.a.exe, self.a.commit, agent,
                                            self.inv)
                if outcome == 'version_red':
                    self.red = detail
                    print(f'The version no longer verifies, without this run either ({detail}); '
                          f'no more agents start. Fix it, then run again.', flush=True)
            row = {'routine': fun(at), 'agent': agent, 'segment': segfile(base), 'started': stamp,
                   'run_dir': run_dir,
                   'outcome': outcome, 'detail': detail, 'cost_usd': s.get('cost_usd'),
                   'wall_s': s['wall_s'], 'timed_out': s['timed_out'], 'compiles': s['attempts'],
                   'final': s.get('final'), 'agent_error': s.get('agent_error'),
                   'nudges': s.get('nudges', 0)}
            with open(self.log, 'a', encoding='utf-8') as f:
                f.write(json.dumps(row) + '\n')
            cost = s.get('cost_usd')
            print(f"{fun(at)} ({segfile(base)}) {agent}: {outcome} {detail}  "
                  + (f"after {s['nudges']} nudges  " if s.get('nudges') else '')
                  + f"${cost if cost is None else round(cost, 2)}  {s['wall_s']:.0f}s  "
                  f"total ${self.cost:.2f}", flush=True)
        return outcome

    def segment(self, base, todo, rank=0, agent=None):
        """Run the segment's routines in turn; agent: the one --only-for gave them to."""
        requeued, pauses = set(), 0
        todo = [(at, ag) for at in todo for ag in ([agent] if agent else self.agents_for(base))]
        while todo:
            at, agent = todo.pop(0)
            self.wait_gate(agent)
            if self.stopping(agent) or not self.may_start():
                return
            try:
                outcome = self.attempt(base, at, agent, rank)
            except Exception as e:      # one broken attempt does not stop the segment
                print(f'{fun(at)}: driver error {e!r}', flush=True)
                continue
            if outcome == 'stopped':
                return
            if outcome == 'agent_error':        # stopped by the service: again after the gate
                pauses += 1
                if pauses > MAX_PAUSES:
                    print(f'{segfile(base)}: stopped after {MAX_PAUSES} agent errors in a row', flush=True)
                    return
                todo.insert(0, (at, agent))
                continue
            pauses = 0
            if outcome == 'conflict' and at not in requeued:
                requeued.add(at)
                todo.append((at, agent))


# ---------------------------------------------------------------------------------------------
# Integrating runs a batch did not: stopped before their turn to merge, or held for review

RUN_NAME = re.compile(r'^(FUN_' + NAME_PREFIX + r'[0-9A-F]+)-(?:([a-z]+-[a-z]+)-)?(\d{8}-\d{6})$')


def run_summary(run_dir, agent):
    """What the driver logs of a finished run, read back from its transcripts and checks."""
    harness, model = MODELS[agent.split('-')[0]]
    prices = json.load(open(os.path.join(BENCH, 'prices.json'), encoding='utf-8'))['usd_per_mtok']
    rounds = sorted(f for f in os.listdir(run_dir) if re.match(r'transcript(-nudge\d+)?\.jsonl$', f))
    cost, final, err = 0.0, None, None
    for f in rounds:
        lines = []
        for ln in open(os.path.join(run_dir, f), encoding='utf-8'):
            with contextlib.suppress(ValueError):
                lines.append(json.loads(ln))
        info = parse_claude(lines) if harness == 'claude' else parse_codex(lines, model, prices)
        cost += info.get('cost_usd') or 0
        final, err = info.get('final') or final, info.get('agent_error')
    checks = sum(sum(1 for x in open(os.path.join(run_dir, f), encoding='utf-8') if x.strip())
                 for f in os.listdir(run_dir) if re.match(r'attempts(-nudge\d+)?\.jsonl$', f))
    return {'cost_usd': round(cost, 6), 'final': final and final[-300:], 'agent_error': err,
            'compiles': checks, 'nudges': len(rounds) - 1}


def integrate_runs(a, inv):
    """Judge each run directory as the batch would have and integrate it if it matches, logging
    it in batch.jsonl; with --asm-ok, assembly the inventory finds no sign of is accepted (the
    user has reviewed it). Runs whose routine has matched since are skipped."""
    log = os.path.join(a.runs_dir, 'batch.jsonl')
    for d in a.dirs:
        run_dir = os.path.abspath(d)
        m = RUN_NAME.match(os.path.basename(os.path.normpath(run_dir)))
        if not m:
            print(f'{d}: not a run directory (FUN_X-[agent-]YYYYMMDD-HHMMSS)')
            continue
        name, agent, stamp = m.group(1), m.group(2) or AGENT, m.group(3)
        at = at_of(name)
        if agent not in MATCHERS:
            print(f'{name}: run by {agent}, whose matches AGENTS.md does not accept')
            continue
        if at not in inv.routines:
            print(f'{name}: not a routine the inventory finds')
            continue
        if f'0x{at:X}' in {r['target'] for r in matched_rows()}:
            print(f'{name}: matched already')
            continue
        base = inv.seg_of(at)[1]
        s = run_summary(run_dir, agent)
        verdict, bindings, detail = judge(run_dir, at, base,
                                          a.asm_ok or inv.asm_verdict(at) in ('asm', 'maybe'),
                                          inv.seg_of(at)[2:4])
        outcome = verdict
        if verdict == 'match':
            outcome, detail = integrate(run_dir, base, at, bindings, a.exe, a.commit, agent, inv)
        with open(log, 'a', encoding='utf-8') as f:
            f.write(json.dumps({'routine': name, 'agent': agent, 'segment': segfile(base),
                                'started': stamp, 'run_dir': run_dir, 'outcome': outcome,
                                'detail': detail, 'cost_usd': s['cost_usd'], 'wall_s': None,
                                'timed_out': False, 'compiles': s['compiles'], 'final': s['final'],
                                'agent_error': s['agent_error'], 'nudges': s['nudges']}) + '\n')
        print(f'{name} ({segfile(base)}) {agent}: {outcome} {detail}', flush=True)
        if outcome == 'version_red':
            print('The version no longer verifies, without this run either; stopping.')
            return 1
    return 0


# ---------------------------------------------------------------------------------------------
# Data repair: one agent per source file whose initialized data differs from the executable's

DATA_LINE = re.compile(r'^DATA (?:MISMATCH )?(\S+\.OBJ): (\d+) bytes(?:, which its routines place| at)'
                       r'(?: at)? (.*?)(?:, \d+ problems)?$')


def data_faults(exe_path):
    """{source file: (its verify lines, size, [ds offsets its routines place _DATA at])} for the
    files verify finds data faults in."""
    r = subprocess.run([sys.executable, os.path.join(TOOLS, 'match.py'), 'verify', VERSION,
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


def data_listing(exe, inv, sf, size, at, rows):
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
    matched = {int(r['target'], 0) for r in rows if r['file'] == sf}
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
        man, rows = manifest(), matched_rows()
        task_dir(run_dir, a.exe)
    json.dump({'exe': a.exe, 'src': 'src', 'build': 'build', 'spans': 'spans.json', **toolchain()},
              open(os.path.join(run_dir, 'match.json'), 'w'), indent=1)
    names = [r['routine'].lstrip('_') for r in rows if r['file'] == sf]
    exe = Exe(a.exe)
    write_lf(os.path.join(run_dir, 'data.txt'),
             'What `match.py verify` finds:\n' + '\n'.join(block) + '\n\n'
             + data_listing(exe, inv, sf, size, at, rows))
    prompt = open(os.path.join(REPO, PROJECT['prompts']['data']), encoding='utf-8').read().format(
        exe=EXE, segfile=sf, bcc=man.bcc, names=', '.join(names), tools=tools_sentence(AGENT))
    write_lf(os.path.join(run_dir, 'TASK.md'), prompt)
    s = run_agent(AGENT, prompt, run_dir, a.runs_dir, a.timeout, None)
    verdict, detail = judge_repair(run_dir, sf)
    with lock:
        outcome = verdict
        if verdict == 'match':
            saved = {f: read_lf(vpath(f)) for f in (sf,) + HEADERS}
            tmp = os.path.join(run_dir, '_merge')
            os.makedirs(tmp, exist_ok=True)
            merged, conflicts = {}, 0
            for f in saved:
                was, theirs = read_lf(os.path.join(run_dir, '_base', f)), read_lf(os.path.join(run_dir, 'src', f))
                if saved[f] == was:
                    merged[f] = theirs
                    continue
                merged[f], c = merge_elements(saved[f], was, theirs, tmp, f not in HEADERS, '')
                conflicts += c
            if conflicts:
                outcome, detail = 'conflict', f'{conflicts} conflicts'
            else:
                for f, text in merged.items():
                    write_lf(vpath(f), text)
                relayout(sf, a.exe, run_dir)
                outcome, detail = settle(run_dir, saved, a.exe, a.commit,
                                         f'{os.path.basename(VERSION)}: correct the initialized data of {sf}', sf)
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


def judge_repair(run_dir, sf):
    """A repair counts when it edits only its file and the headers, adds no assembly or code as bytes,
    and the pristine harness finds the file's routines matching, code and data. Faults of other
    files that the version had before do not count against it."""
    vdir = os.path.join(run_dir, '_verify')
    shutil.rmtree(vdir, ignore_errors=True)
    os.makedirs(vdir)
    shutil.copytree(os.path.join(run_dir, 'src'), os.path.join(vdir, 'src'))
    bad = edits_check(run_dir, vdir, (sf,) + HEADERS)
    if bad:
        return bad
    added = []
    for f in (sf,) + HEADERS:
        old = set(read_lf(os.path.join(run_dir, '_base', f)).splitlines())
        added += [ln for ln in read_lf(os.path.join(vdir, 'src', f)).splitlines() if ln not in old]
    bad = next((m for ln in added for m in (BYTES.search(ln), NOT_C.search(ln)) if m), None)
    if bad:
        return 'not_c', f'adds {bad.group(0).strip()}'
    rc, out = run_check(run_dir, vdir)
    obj = sf[:-2] + '.OBJ'
    if 'COMPILE ERROR' in out or re.search(r'^\d+ of \d+ match: failed', out, re.M) \
            or re.search(rf'^(DATA|LENGTH) .*{obj}', out, re.M):
        first = next((ln for ln in out.splitlines() if re.match(r'COMPILE|MISMATCH|MISSING|MISPLACED|'
                                                                 r'DUPLICATE|DATA|LENGTH', ln)), '')
        return 'mismatch', first[:200]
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

# ---------------------------------------------------------------------------------------------
# Sweeps over the matched source: one agent per subject, its prompt by kind (project.json's
# prompts), its changes judged by verifying the whole version. A subjects file is a JSON list of
# {"name": ..., and any of:
#   "match": a regex over contorted's candidates ("KIND FILE:LINE: TEXT"), listed for it,
#   "files": the version's files it may change (default every source file, both headers and
#            symbols.json; [] none),
#   "note": a line of guidance}.
# names_data, names_code, readable: the agent also writes names.txt, `OLD NEW` pairs for
# rename.py, which the judge and the merge apply after its other changes. names_code,
# readable, control_flow: a second agent (the prompt KIND_review) then reviews the run's changes
# in its directory, from changes.diff, and the judge checks the result.
# bug_test: the agent tests its files' BUG: notes in the running game (bugtest.py), those no CP
# 1.60 patch fixes but any that a subject's "skip" gives the start of, or else just those, fixed
# or not, that its "only" gives the start of, and writes results.json;
# the review, by a second agent, runs only where a note was found wrong.
# Subjects that share a file (the headers and symbols.json aside) never run at once, since the
# merge goes line by line; a subject whose merge conflicts runs once more. With --max-used, no
# agent starts while a usage window the last run reported is past that fraction: it waits for
# the window's reset, and the sweep ends instead if that is more than MAX_WAIT_H away.

SWEEPS = ('uncontort', 'asm_hw', 'asm_game', 'names_data', 'names_code', 'readable', 'control_flow',
          'spell_names', 'bug_review', 'cp_bugs', 'bug_test')
ASM_SWEEPS = ('asm_hw', 'asm_game')             # those that may change assembly
NAMING = ('names_data', 'names_code', 'readable')
REVIEWED = ('names_code', 'readable', 'control_flow')
VERDICTS = ('confirmed', 'wrong', 'untestable')  # a bug_test run's of a note
SHARED = (HEADER, TYPES, 'symbols.json')        # files any subject may edit, merged without a guard
MAX_WAIT_H = 12


def test_notes(subject):
    """The notes a bug_test subject is to test: ['FILE:LINE ROUTINE: TEXT']."""
    skip, only = tuple(subject.get('skip', [])), tuple(subject.get('only', []))
    return [f'{f}:{line} {routine}: {text}' for f in subject['files']
            for line, routine, text in bugtest.file_notes(vpath(f), bool(only))
            if not text.startswith(skip or '\0') and text.startswith(only or '')]


def test_tally(run_dir):
    """How many notes a bug_test run gave each verdict, and how many it was given."""
    try:
        results = json.load(open(os.path.join(run_dir, 'results.json'), encoding='utf-8'))
        got = [r.get('verdict') for r in results.values()]
    except (OSError, ValueError, AttributeError):
        got = []
    return {**{v: got.count(v) for v in VERDICTS},
            'notes': len(read_lf(os.path.join(run_dir, 'notes.txt')).split('\n\n')) - 1}


def judge_tests(run_dir):
    """What keeps a bug_test run from counting, or None: a note without a verdict, a verdict
    without the log it names, a change that is not to a comment, or a note found wrong and none
    changed."""
    try:
        results = json.load(open(os.path.join(run_dir, 'results.json'), encoding='utf-8'))
        for k in range(1, test_tally(run_dir)['notes'] + 1):
            r = results.get(str(k)) or {}
            if r.get('verdict') not in VERDICTS:
                return 'no_result', f'note {k} has no verdict'
            log = os.path.normpath(os.path.join(run_dir, r.get('test') or '.'))
            if r['verdict'] != 'untestable' and not (os.path.isfile(log) and os.path.dirname(log)
                                                     == os.path.normpath(os.path.join(run_dir, 'logs'))):
                return 'no_result', f'note {k}: no log {r.get("test")}'
    except (OSError, ValueError, AttributeError) as e:
        return 'no_result', f'results.json: {e}'[:200]
    src, base, changed = os.path.join(run_dir, 'src'), os.path.join(run_dir, '_base'), False
    for f in version_files(base):
        a, b = read_lf(os.path.join(base, f)), read_lf(os.path.join(src, f))
        changed |= a != b
        note = ASM_NOTE if f.upper().endswith('.ASM') else COMMENT
        if a != b and note.sub(' ', a).split() != note.sub(' ', b).split():
            return 'edited_code', f'changes code in {f}'
    if test_tally(run_dir)['wrong'] and not changed:
        return 'no_result', 'notes found wrong, none corrected'
    return None


def subject_rows(subject, version=VERSION):
    """The candidates of a subject in a version directory: ['KIND FILE:LINE: TEXT']."""
    if not subject.get('match'):
        return []
    pat = re.compile(subject['match'])
    rows = [f'{k} {f}:{i}: {t}' for k, found in contorted.candidates(version).items()
            for f, i, t in found]
    return [r for r in rows if pat.search(r)]


class VersionLock:
    """A lock on the version's directory, held across processes (two sweeps at once): a file
    beside it that one holder creates and removes. A file left by a holder that died is taken
    over after STALE_S."""
    STALE_S = 3 * 3600

    def __init__(self):
        self.path, self.inner = os.path.join(AGENTS, NAME + '.lock'), threading.Lock()

    def __enter__(self):
        self.inner.acquire()
        while True:
            try:
                os.close(os.open(self.path, os.O_CREAT | os.O_EXCL | os.O_WRONLY))
                return self
            except FileExistsError:
                try:
                    if time.time() - os.path.getmtime(self.path) > self.STALE_S:
                        os.remove(self.path)
                except OSError:
                    pass
                time.sleep(5)

    def __exit__(self, *exc):
        os.remove(self.path)
        self.inner.release()


def sweep_one(a, lock, kind, subject, agent):
    stamp = dt.datetime.now().strftime('%Y%m%d-%H%M%S')
    name = re.sub(r'\W+', '_', subject['name'])
    run_dir = os.path.join(a.runs_dir, kind, f'{name}-{agent}-{stamp}')
    with lock:                                  # the version's files as of one integration
        task_dir(run_dir, a.exe)
        rows = subject_rows(subject)
    shutil.copy2(SETTINGS, run_dir)
    if os.path.exists(os.path.join(AGENTS, 'GLOSSARY.md')):
        shutil.copy2(os.path.join(AGENTS, 'GLOSSARY.md'), run_dir)
    if kind in NAMING:                          # the agent tries its names with the renamer
        shutil.copy2(os.path.join(AGENTS, 'rename.py'), run_dir)
        shutil.copy2(os.path.join(TOOLS, 'match.py'), run_dir)
    if kind == 'bug_test':
        for f in ('bugtest.py', 'bugtest'):
            p = os.path.join(AGENTS, f)
            (shutil.copytree if os.path.isdir(p) else shutil.copy2)(p, os.path.join(run_dir, f))
        shutil.copy2(os.path.join(TOOLS, 'link.py'), run_dir)
        write_lf(os.path.join(run_dir, 'notes.txt'),
                 ''.join(f'{k}. {n}\n\n' for k, n in enumerate(test_notes(subject), 1)))
    if kind == 'uncontort':
        kinds = contorted.__doc__.split('Kinds:\n')[1]
        write_lf(os.path.join(run_dir, 'candidates.txt'), '\n'.join(rows) + '\n\nKinds:\n' + kinds)
    files = subject.get('files')
    prompt = open(os.path.join(REPO, PROJECT['prompts'][kind]), encoding='utf-8').read().format(
        subject=subject['name'], files=', '.join(f'`src/{f}`' for f in files or []) or 'any',
        note=subject.get('note', ''), tools=tools_sentence(agent))
    write_lf(os.path.join(run_dir, 'TASK.md'), prompt)
    s = run_agent(agent, prompt, run_dir, a.runs_dir, a.timeout, None)
    if s.get('agent_error') and not s['attempts']:
        verdict, detail = 'agent_error', (s.get('final') or '')[:200]
    else:
        verdict, detail = judge_sweep(run_dir, kind, files)
    if (kind in REVIEWED or kind == 'bug_test' and test_tally(run_dir)['wrong']) and verdict == 'pass' and not (s.get('final') or '').startswith('GIVE UP'):
        write_lf(os.path.join(run_dir, 'changes.diff'), run_diff(run_dir))
        review = open(os.path.join(REPO, PROJECT['prompts'][kind + '_review']),
                      encoding='utf-8').read().format(
            subject=subject['name'], files=', '.join(f'`src/{f}`' for f in files or []) or 'any',
            note=subject.get('note', ''), tools=tools_sentence(agent))
        write_lf(os.path.join(run_dir, 'REVIEW.md'), review)
        r = run_agent(agent, review, run_dir, a.runs_dir, a.timeout, None, suffix='_review')
        s['cost_usd'] = (s.get('cost_usd') or 0) + (r.get('cost_usd') or 0)
        s['wall_s'] += r['wall_s']
        s['final'] = (s.get('final') or '') + ' | REVIEW: ' + (r.get('final') or '')
        if r.get('agent_error') and not r['attempts']:
            verdict, detail = 'agent_error', 'review: ' + (r.get('final') or '')[:200]
            s['agent_error'], s['limit'] = r.get('agent_error'), r.get('limit')
        else:
            verdict, detail = judge_sweep(run_dir, kind, files)
    left = len(subject_rows(subject, os.path.join(run_dir, 'src'))) if rows else 0
    with lock:
        outcome = verdict
        if verdict == 'pass' and not a.judge_only:
            outcome, detail = integrate_all(run_dir, a.exe, a.commit, agent,
                                            f'{os.path.basename(VERSION)}: {kind.replace("_", "-")} '
                                            f'{subject["name"]}', kind)
        row = {'kind': kind, 'subject': subject['name'], 'agent': agent, 'started': stamp,
               'run_dir': run_dir, 'outcome': outcome, 'detail': detail, 'candidates': len(rows),
               'left': left, 'cost_usd': s.get('cost_usd'), 'wall_s': s['wall_s'],
               'timed_out': s['timed_out'], 'final': s.get('final'),
               'agent_error': s.get('agent_error'), 'limit': s.get('limit'),
               **({'tests': test_tally(run_dir)} if kind == 'bug_test' else {})}
        with open(os.path.join(a.runs_dir, f'{kind}.jsonl'), 'a', encoding='utf-8') as f:
            f.write(json.dumps(row) + '\n')
        cost = s.get('cost_usd')
        print(f"{dt.datetime.now():%H:%M} {subject['name']}: {outcome} {detail}"
              + (f'  {len(rows)} -> {left} candidates' if rows else '')
              + (f"  {row['tests']}" if 'tests' in row else '')
              + f"  ${cost if cost is None else round(cost, 2)}  {s['wall_s']:.0f}s", flush=True)
    return row


def sweep_integrate(a):
    """Integrate judged sweep runs again (a judge-only run, or one whose merge failed because the
    version had moved on), each logged in KIND.jsonl as its run was, with the new outcome."""
    log = os.path.join(a.runs_dir, f'{a.kind}.jsonl')
    rows = {}
    for ln in open(log, encoding='utf-8'):
        r = json.loads(ln)
        rows[os.path.normcase(os.path.normpath(r['run_dir']))] = r
    with VersionLock():
        for d in a.dirs:
            r = rows.get(os.path.normcase(os.path.normpath(d)))
            if r is None:
                print(f'{d}: not in {log}', flush=True)
                continue
            outcome, detail = integrate_all(d, a.exe, a.commit, r['agent'],
                                            f'{os.path.basename(VERSION)}: {a.kind.replace("_", "-")} '
                                            f'{r["subject"]}', a.kind)
            r = dict(r, outcome=outcome, detail=detail, replayed=dt.datetime.now().strftime('%Y%m%d-%H%M%S'))
            with open(log, 'a', encoding='utf-8') as f:
                f.write(json.dumps(r) + '\n')
            print(f"{dt.datetime.now():%H:%M} {r['subject']}: {outcome} {detail}", flush=True)
    return 0


def run_diff(run_dir):
    """A unified diff of what a run changed in its version copy, and its names.txt."""
    src, base = os.path.join(run_dir, 'src'), os.path.join(run_dir, '_base')
    out = []
    for f in version_files(base):
        a, b = read_lf(os.path.join(base, f)), read_lf(os.path.join(src, f))
        if a != b:
            out += difflib.unified_diff(a.splitlines(), b.splitlines(), f'_base/{f}', f'src/{f}',
                                        lineterm='', n=4)
    names = os.path.join(run_dir, 'names.txt')
    if os.path.exists(names):
        out += ['', '# names.txt', read_lf(names)]
    return '\n'.join(out) + '\n'


def apply_names(run_dir, version):
    """rename.py with the run's names.txt on version, which it writes only if the result
    verifies: (ok, its output). No names.txt, or an empty one, is nothing to do."""
    path = os.path.join(run_dir, 'names.txt')
    if not os.path.exists(path) or not open(path, encoding='utf-8').read().split():
        return True, ''
    r = subprocess.run([sys.executable, os.path.join(AGENTS, 'rename.py'), '--from', path,
                        '--version', version], capture_output=True, text=True)
    return r.returncode == 0, (r.stdout + r.stderr).strip()


def judge_sweep(run_dir, kind, files=None):
    """A run counts when it adds and removes no file, changes only its files (default every
    source file, both headers and symbols.json), adds no assembly or code as bytes to C (an
    ASM_SWEEPS run may change its assembly), and the pristine harness verifies its whole version,
    with a naming run's names.txt applied."""
    src, base = os.path.join(run_dir, 'src'), os.path.join(run_dir, '_base')
    allowed = tuple(files) if files is not None else tuple(
        f for f in version_files(base) if f.upper() != 'MAKEFILE' and not f.upper().endswith('.LNK'))
    vdir = os.path.join(run_dir, '_verify')
    shutil.rmtree(vdir, ignore_errors=True)
    os.makedirs(vdir)
    shutil.copytree(src, os.path.join(vdir, 'src'))
    bad = edits_check(run_dir, vdir, allowed)
    if bad:
        return bad
    added = []
    for f in allowed:
        if f.upper().endswith(('.C', '.H')) and os.path.exists(os.path.join(base, f)):
            old = set(read_lf(os.path.join(base, f)).splitlines())
            added += [ln for ln in read_lf(os.path.join(src, f)).splitlines() if ln not in old]
    if kind in REVIEWED:                        # code moves and its names change: count instead
        for f in allowed:
            if f.upper().endswith(('.C', '.H')) and os.path.exists(os.path.join(base, f)):
                def n(t):
                    return sum(1 for ln in t.splitlines() if BYTES.search(ln) or NOT_C.search(ln))
                if n(read_lf(os.path.join(src, f))) > n(read_lf(os.path.join(base, f))):
                    return 'not_c', f'adds assembly lines to {f}'
    else:
        bad = None if kind in ASM_SWEEPS else next(
            (m for ln in added for m in (BYTES.search(ln), NOT_C.search(ln)) if m), None)
        if bad:
            return 'not_c', f'adds {bad.group(0).strip()}'
    if kind in NAMING and os.path.exists(os.path.join(run_dir, 'names.txt')) and \
            open(os.path.join(run_dir, 'names.txt'), encoding='utf-8').read().split():
        ok, out = apply_names(run_dir, os.path.join(vdir, 'src'))      # rename verifies
        write_lf(os.path.join(vdir, 'names.txt'), out + '\n')
        return ('pass', '') if ok else ('bad_names', out.splitlines()[-1][:200] if out else '')
    r = subprocess.run([sys.executable, os.path.join(TOOLS, 'match.py'), 'verify',
                        os.path.join(vdir, 'src')], capture_output=True, text=True)
    write_lf(os.path.join(vdir, 'verdict.txt'), r.stdout + r.stderr)
    if kind == 'bug_test' and not r.returncode:
        return judge_tests(run_dir) or ('pass', '')
    if r.returncode:
        first = next((ln for ln in (r.stdout + r.stderr).splitlines() if re.match(
            r'Error|Fatal|COMPILE|MISMATCH|MISSING|MISPLACED|DUPLICATE|INSIDE|DATA (?!MATCH)|LENGTH', ln)), '')
        return 'mismatch', first[:200]
    return 'pass', ''


def merge_symbols(ours, base, theirs):
    """A 3-way merge of symbols.json texts by name: (text, conflicts)."""
    o, b, t = (json.loads(x) if x else {} for x in (ours, base, theirs))
    out, conflicts = dict(o), 0
    for n in set(b) | set(t):
        if b.get(n) == t.get(n):
            continue                            # theirs left it alone
        if o.get(n) != b.get(n) and o.get(n) != t.get(n):
            conflicts += 1
        elif n in t:
            out[n] = t[n]
        else:
            out.pop(n, None)
    s = Symbols()
    s.names = out
    return s.text(), conflicts


def integrate_all(run_dir, exe_path, commit, agent, message, kind=''):
    """Add every file a judged run changed to the version: as it is where the version's copy is
    still the one the run started from, else merged: line by line (git merge-file), symbols.json
    by name, an assembly include by merge_include; then a naming run's names.txt, and the
    overview of routines and bugs (overview) and the assembly's records (structs) made
    again."""
    src, base = os.path.join(run_dir, 'src'), os.path.join(run_dir, '_base')
    changed = [f for f in version_files(base) if read_lf(os.path.join(src, f)) != read_lf(os.path.join(base, f))]
    nf = os.path.join(run_dir, 'names.txt')
    names = kind in NAMING and os.path.exists(nf) and any(
        ln.split('#')[0].strip() for ln in open(nf, encoding='utf-8'))
    if not changed and not names:
        return 'no_change', ''
    docs = [f for f in os.listdir(VERSION) if f.lower().endswith('.md')]   # rename renames there too
    saved = {f: read_lf(vpath(f)) for f in (version_files(VERSION) + docs if names else changed)}
    tmp = os.path.join(run_dir, '_merge')
    os.makedirs(tmp, exist_ok=True)
    merged, conflicts = {}, 0
    for f in changed:
        was, theirs = read_lf(os.path.join(base, f)), read_lf(os.path.join(src, f))
        if saved[f] == was:
            merged[f] = theirs
            continue
        if f == 'symbols.json':
            merged[f], c = merge_symbols(saved[f], was, theirs)
        elif f.upper().endswith('.INC'):
            merged[f], c = merge_include(saved[f], was, theirs), 0
        else:                                   # a sweep moves no routine: lines merge exactly
            merged[f], c = merge(saved[f] + '\n', was + '\n', theirs + '\n', tmp,
                                 inserts=f.upper().endswith('.H'))
            merged[f] = merged[f][:-1] if merged[f].endswith('\n') else merged[f]
            c = c if c >= 0 else 1
        conflicts += c
    if conflicts:
        return 'conflict', f'{conflicts} conflicts'
    for f, text in merged.items():
        write_lf(vpath(f), text)
    if names:
        ok, out = apply_names(run_dir, VERSION)
        if not ok:
            write_lf(os.path.join(run_dir, 'integrate_names.txt'), out + '\n')
            restore(saved)
            return 'bad_names', out.splitlines()[-1][:200] if out else ''
    made = {**overview.outputs(VERSION), **structs.outputs(VERSION)}
    for name, text in made.items():         # the overview and the assembly's records follow the source
        ov = vpath(name)
        saved.setdefault(name, read_lf(ov) if os.path.exists(ov) else None)
        write_lf(ov, text)
    return settle(run_dir, saved, exe_path, commit, message, trailer=SWEEPERS[agent])


def merge_include(ours, base, theirs):
    """An assembly include file both sides added to (HARDWARE.INC): ours, with each line theirs
    added after the line before it there, unless it defines (EQU) a name ours already has."""
    def name(ln):
        m = re.match(r'\s*(\w+)\s+EQU\b', ln, re.I)
        return m and m.group(1).upper()
    out, old = ours.split('\n'), set(base.split('\n'))
    have = {name(ln) for ln in out} - {None}
    prev = None
    for ln in theirs.split('\n'):
        if ln not in old and ln not in out and name(ln) not in have:
            at = out.index(prev) + 1 if prev in out else len(out)
            out.insert(at, ln)
            have.add(name(ln))
        prev = ln
    return '\n'.join(out)


def sweep(a):
    """Run a.kind's agent on each subject, a.jobs at once, never two that share a file but
    SHARED. A run the service stops for a usage limit is retried once the window resets; no run
    starts while one waits, or while a window is past --max-used."""
    subjects = json.load(open(a.subjects, encoding='utf-8'))
    if a.only:
        subjects = [s for s in subjects if s['name'] in a.only.split(',')]
    for s in subjects:
        print(f"{s['name']}: {len(subject_rows(s))} candidates" if s.get('match') else
              f"{s['name']}: {len(test_notes(s))} notes" if a.kind == 'bug_test' else s['name'],
              flush=True)
    if a.plan:
        return 0
    agents = a.agent.split(',')
    if any(x not in SWEEPERS for x in agents):
        sys.exit(f'agents a sweep accepts: {", ".join(SWEEPERS)}')
    ensure_python(a.runs_dir)
    lock, cv = VersionLock(), threading.Condition()
    pending = list(enumerate(subjects))         # (k, subject), in order
    tries = {k: 0 for k, _ in pending}
    busy = {}                                   # k: the files its run holds (None: every file)
    state = {'hold': 0.0, 'limit': None, 'stop': False, 'cost': 0.0}

    def held(s):
        f = s.get('files')
        return None if f is None else {x.upper() for x in f} - {x.upper() for x in SHARED}

    def clashes(f):
        return any(g is None or f is None or f & g for g in busy.values())

    def past_cap():
        """The time the sweep may start a run again for --max-used (0: now), or None: stop."""
        if not a.max_used or not state['limit']:
            return 0
        waits = [w[1] for w in (state['limit'].get('windows') or {}).values()
                 if w and w[0] is not None and w[0] >= a.max_used]
        if not waits:
            return 0
        until = max(x or time.time() + PAUSE_MIN * 60 for x in waits)
        return None if until - time.time() > MAX_WAIT_H * 3600 else until + MARGIN_S

    def take():
        with cv:
            while True:
                if state['stop'] or not pending:
                    return None
                until = past_cap()
                if until is None:
                    state['stop'] = True
                    print(f'{dt.datetime.now():%H:%M} usage past {a.max_used:.0%}: no more runs start',
                          flush=True)
                    cv.notify_all()
                    return None
                wait = max(state['hold'], until) - time.time()
                if wait > 0:
                    cv.wait(min(wait, 60))
                    continue
                for n, (k, s) in enumerate(pending):
                    if not clashes(held(s)):
                        del pending[n]
                        busy[k] = held(s)
                        return k, s
                cv.wait(60)

    def worker():
        while True:
            got = take()
            if got is None:
                return
            k, s = got
            try:
                row = sweep_one(a, lock, a.kind, s, agents[k % len(agents)])
            except Exception:
                traceback.print_exc()
                row = {'outcome': 'crash'}
            with cv:
                del busy[k]
                state['cost'] += row.get('cost_usd') or 0
                if row.get('limit'):
                    state['limit'] = row['limit']
                if row['outcome'] == 'agent_error':
                    resets = (row.get('limit') or {}).get('resets_at') or time.time() + PAUSE_MIN * 60
                    state['hold'] = max(state['hold'], resets + MARGIN_S)
                    print(f'{dt.datetime.now():%H:%M} usage limit: no run starts before '
                          f'{dt.datetime.fromtimestamp(state["hold"]):%H:%M}', flush=True)
                    pending.insert(0, (k, s))
                elif row['outcome'] == 'conflict' and tries[k] == 0:
                    tries[k] += 1
                    pending.append((k, s))
                cv.notify_all()

    threads = [threading.Thread(target=worker) for _ in range(a.jobs)]
    for th in threads:
        th.start()
    for th in threads:
        th.join()
    print(f"spent ${state['cost']:.2f}" + (f'; not run: {", ".join(s["name"] for _, s in pending)}'
                                           if pending else ''))
    return 0


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    for name in ('plan', 'run'):
        p = sub.add_parser(name)
        p.add_argument('segs')
        p.add_argument('--only', help='comma list of FUN_ names to restrict the work to')
        p.add_argument('--exe', help="the game's executable to work on (default: the one whose letter SEGS or the routine names give)")
        p.add_argument('--runs-dir', default=DEFAULT_RUNS)
        p.add_argument('--retry-failed', action='store_true')
    r = sub.choices['run']
    r.add_argument('--jobs', type=int, default=1, help='segments at once')
    r.add_argument('--limit', type=int, help='agents to start in all')
    r.add_argument('--max-cost', type=float, help='USD; no agent starts past it')
    r.add_argument('--budget', type=float, help='USD cap per agent (default: none)')
    r.add_argument('--timeout', type=float, default=60, help='minutes per agent')
    r.add_argument('--commit', action='store_true', help='commit each integrated routine')
    r.add_argument('--agent', default=AGENT,
                   help=f'comma list of run_bench.py configs, each run on every routine (default {AGENT})')
    r.add_argument('--split', action='store_true',
                   help='give each segment one of the --agent list, in turn in the order SEGS lists them; '
                        'each agent runs up to --jobs segments at once')
    r.add_argument('--judge-only', action='store_true', help='judge the runs, integrate none')
    r.add_argument('--no-nudge', action='store_true',
                   help='do not resume an agent that gives up early (NUDGE)')
    for p in (sub.choices['plan'], r):
        p.add_argument('--only-for', action='append', metavar='AGENT=FUN_X,...',
                       help='give these routines to this agent, in place of --only and --agent; '
                            'once per agent, each with --jobs places of its own')
    r.add_argument('--until-limit', action='store_true',
                   help='once an agent is held (its usage limit), start no more of its runs, '
                        'integrate those done, and end')
    for name in ('repair', 'repair-plan'):
        p = sub.add_parser(name)
        p.add_argument('--files', help='comma list of source files (S8B3D0) to restrict it to')
        p.add_argument('--exe', help="the game's executable to work on (default: the one whose letter SEGS or the routine names give)")
        p.add_argument('--runs-dir', default=DEFAULT_RUNS)
        p.add_argument('--jobs', type=int, default=4)
        p.add_argument('--timeout', type=float, default=60, help='minutes per agent')
        p.add_argument('--commit', action='store_true', help='commit each repaired file')
    for name in ('sweep',):
        p = sub.add_parser(name)
        p.add_argument('kind', choices=SWEEPS)
        p.add_argument('subjects', help='a JSON list of subjects (see SWEEPS)')
        p.add_argument('--plan', action='store_true', help='list the subjects, run nothing')
        p.add_argument('--only', help='comma list of subject names to restrict it to')
        p.add_argument('--exe', help="unused: a sweep's checks cover every executable")
        p.add_argument('--runs-dir', default=DEFAULT_RUNS)
        p.add_argument('--jobs', type=int, default=2)
        p.add_argument('--agent', default=AGENT, help='comma list of agents, given to subjects in turn')
        p.add_argument('--max-cost', type=float, help='USD; no agent starts past it')
        p.add_argument('--timeout', type=float, default=60, help='minutes per agent')
        p.add_argument('--commit', action='store_true', help='commit each integrated subject')
        p.add_argument('--judge-only', action='store_true',
                       help='judge each run and keep it, integrating none (to compare agents)')
        p.add_argument('--max-used', type=float,
                       help='a fraction of a usage window (0.9): no agent starts while one is past it')
    p = sub.add_parser('sweep-integrate')
    p.add_argument('kind', choices=SWEEPS)
    p.add_argument('dirs', nargs='+', help='run directories of the kind, judged')
    p.add_argument('--exe', help="unused: a sweep's checks cover every executable")
    p.add_argument('--runs-dir', default=DEFAULT_RUNS)
    p.add_argument('--commit', action='store_true', help='commit each integrated run')
    p = sub.add_parser('prepare')
    p.add_argument('routine')
    p.add_argument('dir')
    p.add_argument('--exe', help="the game's executable to work on (default: the one whose letter SEGS or the routine names give)")
    p.add_argument('--runs-dir', default=DEFAULT_RUNS, help='where earlier attempts are logged')
    p = sub.add_parser('integrate')
    p.add_argument('dirs', nargs='+', help='run directories')
    p.add_argument('--exe', help="the game's executable to work on (default: the one whose letter SEGS or the routine names give)")
    p.add_argument('--runs-dir', default=DEFAULT_RUNS, help='where batch.jsonl is')
    p.add_argument('--commit', action='store_true', help='commit each integrated routine')
    p.add_argument('--asm-ok', action='store_true',
                   help='accept assembly the inventory finds no sign of (the user reviewed it)')
    a = ap.parse_args()
    global EXE
    if not a.exe:                               # the executable SEGS's letters or a routine's name give
        named = [x.strip().upper() for x in getattr(a, 'segs', '').split(',') if x.strip()] + \
                [re.sub('^FUN_', '', x.strip().upper()) for x in (getattr(a, 'routine', '') or '').split(',') if x.strip()]
        letters = {x[0] for x in named if x[0] in EXE_OF}
        if len(letters) == 1:
            a.exe = EXE_OF[letters.pop()]
        elif a.cmd not in ('sweep', 'sweep-integrate'):
            sys.exit(f'--exe: which executable ({", ".join(PREFIX)}); SEGS and the names do not say')
    a.exe = a.exe and game_exe(a.exe)
    EXE = a.exe and exe_name(a.exe)
    if getattr(a, 'only_for', None):
        if a.only or getattr(a, 'split', False):
            sys.exit('--only-for takes the place of --only and --split')
        a.only_for = {ag: n.split(',') for ag, n in (x.split('=', 1) for x in a.only_for)}
        a.agent = ','.join(a.only_for)
        if a.cmd == 'run' and a.judge_only or any(x not in MATCHERS for x in a.only_for):
            sys.exit(f'--only-for gives routines to agents AGENTS.md accepts ({", ".join(MATCHERS)}) '
                     f'and integrates their runs')
    if a.cmd == 'run':
        a.agent = a.agent.split(',')
        if not a.judge_only and not a.only_for and (len(a.agent) > 1 and not a.split
                                 or any(x not in MATCHERS for x in a.agent)):
            sys.exit(f'Without --judge-only, run agents AGENTS.md accepts ({", ".join(MATCHERS)}), '
                     f'and several only with --split')
    if a.cmd in ('repair', 'repair-plan'):
        return repair(a)
    if a.cmd == 'sweep':
        return sweep(a)
    if a.cmd == 'sweep-integrate':
        return sweep_integrate(a)

    inv = Inventory(a.exe)
    inv.run()
    if a.cmd == 'prepare':
        at = at_of(a.routine)
        if at not in inv.routines:
            sys.exit(f'{a.routine}: not a routine the inventory finds')
        prepare(a.dir, inv.seg_of(at)[1], at, a.exe, a.runs_dir, asm_evidence(inv, at))
        print('prepared', a.dir)
        return 0
    if a.cmd == 'integrate':
        rc, out = verify_version(a.exe)
        if rc != 0:
            sys.exit('The version does not verify, so no run could be judged fairly; fix it first.')
        return integrate_runs(a, inv)
    matched = {int(r['target'], 0) for r in matched_rows()}
    def ats(names):
        return {at_of(n) for n in names}
    # {agent (None: --agent's, by segment): its routines}
    only = {ag: ats(n) for ag, n in a.only_for.items()} if a.only_for \
        else {None: ats(a.only.split(',')) if a.only else None}
    os.makedirs(a.runs_dir, exist_ok=True)
    batch = Batch(a, inv) if a.cmd == 'run' else None
    skip = set() if a.retry_failed or not os.path.exists(os.path.join(a.runs_dir, 'batch.jsonl')) \
        else (batch or Batch(a, inv)).failed_before()
    work = {}                           # (segment, agent from --only-for or None): routines
    for base in segments(inv, a.segs):
        for ag, mine in only.items():
            todo = [at for at in queue(inv, base, matched)
                    if (mine is None or at in mine) and fun(at) not in skip]
            if todo:
                work[base, ag] = todo
    if a.cmd == 'plan':
        for (base, ag), todo in work.items():
            size = sum(inv.routines[at]['end'] - at for at in todo)
            print(f'{segfile(base)}{" " + ag if ag else ""}: {len(todo)} routines, {size} bytes: '
                  + ' '.join(fun(at) for at in todo))
        print(f'{sum(len(t) for t in work.values())} routines in {len(work)} segments'
              + (f'; {len(skip)} skipped after failed attempts' if skip else ''))
        return 0
    rc, out = verify_version(a.exe)
    if rc != 0:
        sys.exit('The version does not verify, so no run could be judged fairly; fix it first '
                 '(batch.py repair for data faults):\n' + '\n'.join(
                     ln for ln in out.splitlines() if not re.match(r'==|MATCH|  _|DATA MATCH', ln))[-2000:])
    ensure_python(a.runs_dir)
    codex = any(MODELS[c.split('-')[0]][0] == 'codex' for c in a.agent)
    if codex:
        codex_home(a.runs_dir)
    if a.split:
        listed = segments(inv, a.segs)          # by the place in SEGS, a skipped segment included
        batch.assign = {base: a.agent[listed.index(base) % len(a.agent)] for base, _ in work}
    write_lf(os.path.join(a.runs_dir, 'holds.json'), json.dumps(   # this batch's usage holds:
        {h: {'until': u, 'why': w} for h, (u, w) in batch.gate.items()}, indent=1) + '\n')  # those in force
    write_lf(os.path.join(a.runs_dir, 'plan.json'), json.dumps({       # for batch_watch.py
        'started': dt.datetime.now().strftime('%Y%m%d-%H%M%S'), 'agents': a.agent, 'jobs': a.jobs,
        'routines': [{'routine': fun(at), 'segment': segfile(base), 'bytes': inv.routines[at]['end'] - at,
                      'agent': ag or ','.join(batch.agents_for(base))}
                     for (base, ag), todo in work.items() for at in todo]}, indent=1) + '\n')
    groups = {}                         # with --split or --only-for, each agent its own pool: one
    for (base, ag), todo in work.items():   # held at its usage limit does not hold up the others
        groups.setdefault(ag or batch.assign.get(base), []).append((base, todo, ag))
    jobs = []                           # (segment, routines, rank in its agent's order, agent)
    for k, items in groups.items():
        batch.slots[k] = Slots(a.jobs)
        items = interleave(items, lambda kv: sum(inv.routines[at]['end'] - at for at in kv[1]))
        jobs += [(base, todo, rank, ag) for rank, (base, todo, ag) in enumerate(items)]
    with cf.ThreadPoolExecutor(max(1, len(jobs))) as ex:    # a thread per segment; Slots bounds
        list(ex.map(lambda job: batch.segment(*job), jobs))   # the agents running at once
    print(f'spent ${batch.cost:.2f}' + (' (Codex runs priced at list prices)' if codex else ''))
    if codex and codex_login_refreshed(a.runs_dir):
        print('Codex refreshed the copied login, which may have retired your own: run `codex login` '
              'if Codex asks you to sign in again.')
    return 0


if __name__ == '__main__':
    sys.exit(main())
