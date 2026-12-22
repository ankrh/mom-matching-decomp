"""Instrument: runs AI coding agents on a matching-reconstruction task and records whether each
reached a byte match and at what token cost; read by scoreboard.py and the user.

    run_bench.py list                                   configurations and tasks
    run_bench.py prepare TASK DIR                       make one task directory, run no agent
    run_bench.py run TASK[,TASK...] CONFIG[,CONFIG...] [--reps N] [--jobs N] [--timeout MIN]
                     [--first-timeout MIN] [--budget USD]

A task names an engine in tasks.json: `mom131` (Borland C++ 3.1 against WIZARDS.EXE,
match_dos.py), whose harness is copied into the run as match.py. A CONFIG is MODEL-EFFORT, e.g. opus-high or sol-low; `all` expands to every model at every effort
in EFFORTS. FIRST+SECOND, e.g. haiku-low+opus-high, is a cascade (run_one); its cleanup prompt is
the engine's cleanup_prompt. Each run gets a fresh directory under --runs-dir with the prompt, the target listing,
an empty src/ and the harness. The agent starts there with no user or project instructions:
Claude Code with CLAUDE.md loading off, Codex in its workspace-write sandbox with its own Codex
home (codex_home). After the agent stops, the runner compiles src/ again with its own copies of
the harness and config, so only that verdict counts. Results append to results.jsonl beside
this file.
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
import time
import uuid

HERE = os.path.dirname(os.path.abspath(__file__))
MATCHING = os.path.dirname(HERE)
TOOLS = os.path.dirname(MATCHING)
REPO = os.path.dirname(TOOLS)
RESULTS = os.path.join(HERE, 'results.jsonl')
DEFAULT_RUNS = os.path.join(os.path.dirname(REPO), 'matching-bench-runs')

MODELS = {
    'haiku': ('claude', 'claude-haiku-5-5'),
    'sonnet': ('claude', 'claude-sonnet-5-5'),
    'opus': ('claude', 'claude-opus-5-5'),
    'opus56': ('claude', 'claude-opus-5-6'),
    'fable': ('claude', 'claude-fable-5-2'),
    'luna': ('codex', 'gpt-6-luna'),
    'terra': ('codex', 'gpt-6.1-terra'),
    'sol': ('codex', 'gpt-6.2-sol'),
    'astra': ('codex', 'gpt-6.3-astra'),
}
EFFORTS = ['low', 'medium', 'high', 'xhigh', 'max']
# Text in a transcript that shows the agent reached the project's own reconstructions.
LEAK = re.compile(re.escape(os.path.basename(os.path.dirname(os.path.dirname(os.path.dirname(
    os.path.abspath(__file__)))))) + r'[\\/]')
# Source that writes machine code instead of C; a DOS run that uses it does not count.
NOT_C = re.compile(r'\b(asm|_asm|__asm|__emit__|_(?:[ABCD][XHL]|SI|DI|BP|SP|[CDES]S|FLAGS))\b'
                   r'|#\s*pragma\s+inline')
# Text that shows the agent read the user's global instructions (Codex's global AGENTS.md asks it to).
GLOBAL_READ = re.compile(r'\.claude[\\/]+CLAUDE\.md', re.I)
# Text that shows a connector or MCP server reached the agent.
CONNECTOR = re.compile(r'\bconnector\b|"mcp__|OAuth', re.I)


def load_tasks():
    return json.load(open(os.path.join(HERE, 'tasks.json'), encoding='utf-8'))


def ensure_python(runs_dir):
    """A copy of this Python, stdlib and capstone only, where the agents can run it: Codex's
    elevated Windows sandbox account may not execute a Python installed in the user's profile."""
    dst = os.path.join(runs_dir, '_python')
    if os.path.exists(os.path.join(dst, 'python.exe')):
        return dst
    src = os.path.dirname(sys.executable)
    os.makedirs(dst, exist_ok=True)
    for f in os.listdir(src):
        if os.path.isfile(os.path.join(src, f)) and f.lower().endswith(('.exe', '.dll', '._pth', '.zip')):
            shutil.copy2(os.path.join(src, f), dst)
    shutil.copytree(os.path.join(src, 'DLLs'), os.path.join(dst, 'DLLs'))
    shutil.copytree(os.path.join(src, 'Lib'), os.path.join(dst, 'Lib'), ignore=shutil.ignore_patterns(
        'site-packages', 'test', 'tests', 'idlelib', 'tkinter', 'turtledemo', '__pycache__', 'ensurepip'))
    import capstone
    shutil.copytree(os.path.dirname(capstone.__file__), os.path.join(dst, 'Lib', 'site-packages', 'capstone'),
                    ignore=shutil.ignore_patterns('__pycache__'))
    return dst


USER_CODEX_HOME = os.environ.get('CODEX_HOME') or os.path.join(os.path.expanduser('~'), '.codex')


def codex_home(runs_dir):
    """A Codex home holding only a fresh copy of the user's login and a bare config, so Codex
    runs load no global AGENTS.md, plugins or MCP servers. Codex may refresh the copied login;
    `codex_login_refreshed` reports that, since a refresh can retire the user's own token."""
    home = os.path.join(runs_dir, '_codex_home')
    os.makedirs(home, exist_ok=True)
    shutil.copy2(os.path.join(USER_CODEX_HOME, 'auth.json'), os.path.join(home, 'auth.json'))
    with open(os.path.join(home, 'config.toml'), 'w', encoding='utf-8') as f:
        # The elevated sandbox needs the setup kept in the user's own home; without a [windows]
        # setting Codex rejects every command. The unelevated one confines writes to the run.
        f.write('service_tier = "default"\n\n[windows]\nsandbox = "unelevated"\n')
    return home


def codex_login_refreshed(runs_dir):
    def token(path):
        return json.load(open(path, encoding='utf-8')).get('tokens', {}).get('refresh_token')
    copy = os.path.join(runs_dir, '_codex_home', 'auth.json')
    return os.path.exists(copy) and token(copy) != token(os.path.join(USER_CODEX_HOME, 'auth.json'))


def engine(tasks, task):
    return tasks['engines'][tasks['tasks'][task]['engine']]


def match_config(tasks, task):
    t, e = tasks['tasks'][task], engine(tasks, task)
    sys.path[:0] = [MATCHING, TOOLS]
    import match_dos  # noqa: E402
    return {'exe': match_dos.game_exe(e['exe']), 'target': t['target'], 'routine': '_' + t['routine'],
            'bcc': t.get('bcc', e['bcc']), 'src': 'src', 'build': 'build', **match_dos.toolchain()}


def target_listing(tasks, task):
    sys.path[:0] = [MATCHING, TOOLS]
    t, e = tasks['tasks'][task], engine(tasks, task)
    import match_dos  # noqa: E402
    return match_dos.listing(match_dos.Exe(match_dos.game_exe(e['exe'])), int(t['target'], 0))


def prepare(task, run_dir):
    tasks = load_tasks()
    t, e = tasks['tasks'][task], engine(tasks, task)
    cfg = match_config(tasks, task)
    os.makedirs(os.path.join(run_dir, 'src'), exist_ok=True)
    shutil.copy(os.path.join(MATCHING, e['script']), os.path.join(run_dir, 'match.py'))
    for h in e['helpers']:
        shutil.copy(os.path.join(TOOLS, h), run_dir)
    json.dump(cfg, open(os.path.join(run_dir, 'match.json'), 'w', encoding='utf-8'), indent=1)
    open(os.path.join(run_dir, 'target.txt'), 'w', encoding='utf-8').write(target_listing(tasks, task))
    prompt = open(os.path.join(HERE, e['prompt']), encoding='utf-8').read().format(
        **t, switches=cfg.get('switches', cfg.get('bcc')))
    open(os.path.join(run_dir, 'TASK.md'), 'w', encoding='utf-8').write(prompt)
    return prompt


def expand(spec):
    out = []
    for c in spec.split(','):
        if c == 'all':
            out += [f'{m}-{e}' for m in MODELS for e in EFFORTS]
            continue
        parts = c.split('+')
        for part in parts:
            m, _, e = part.partition('-')
            if m not in MODELS or e not in EFFORTS + ['ultra'] or len(parts) > 2:
                sys.exit(f'unknown config {c!r}: MODEL-EFFORT, or FIRST+SECOND for a cascade, '
                         f'with MODEL in {list(MODELS)}, EFFORT in {EFFORTS}')
        out.append(c)
    return out


def claude_cmd(model, effort, prompt, budget, session=None):
    """session: None for a run that saves no session; ('new', id) or ('resume', id) to save one
    or continue it."""
    keep = {None: ['--no-session-persistence'], 'new': ['--session-id'],
            'resume': ['--resume']}[session and session[0]] + ([session[1]] if session else [])
    return ['claude', '-p', prompt, '--model', model, '--effort', effort,
            '--output-format', 'stream-json', '--verbose'] + keep + [
            '--setting-sources', 'project', '--tools', 'Bash,Read,Write,Edit,Glob,Grep',
            '--allowedTools', 'Bash(python match.py)', 'Bash(python match.py *)',
            'Bash(python rename_dos.py *)',
            'Read', 'Write', 'Edit', 'Glob', 'Grep',
            '--permission-mode', 'dontAsk',
            '--strict-mcp-config', '--mcp-config', '{"mcpServers":{}}'] + \
        (['--max-budget-usd', str(budget)] if budget is not None else [])


def codex_launcher():
    """node.exe and codex.js of the npm-installed Codex on PATH, so no shell parses arguments."""
    for d in os.environ.get('PATH', '').split(os.pathsep):
        js = os.path.join(d, 'node_modules', '@openai', 'codex', 'bin', 'codex.js')
        if os.path.exists(js):
            node = os.path.join(d, 'node.exe')
            return [node if os.path.exists(node) else 'node', js]
    sys.exit('no npm-installed codex (node_modules/@openai/codex) found on PATH')


def codex_cmd(model, effort, run_dir, session=None):
    """The prompt goes on stdin (`-`). session: as claude_cmd's; Codex names a new session itself."""
    if session and session[0] == 'resume':
        return codex_launcher() + ['exec', 'resume', '--skip-git-repo-check', '--json',
                '-c', 'sandbox_mode="workspace-write"', '-c', 'approval_policy="never"',
                '-m', model, '-c', f'model_reasoning_effort="{effort}"', session[1], '-']
    return codex_launcher() + ['exec', '--skip-git-repo-check', '--json'] + \
        ([] if session else ['--ephemeral']) + [
            '-s', 'workspace-write', '-c', 'approval_policy="never"', '-C', run_dir,
            '-m', model, '-c', f'model_reasoning_effort="{effort}"', '-']


def claude_limit(lines):
    """From Claude's last rate_limit_event: {'windows': {name: (utilization 0..1, unix time it
    resets)} for the five-hour and seven-day windows, 'resets_at': when the window that refused
    the run resets, if one did}."""
    ev = next((e['rate_limit_info'] for e in reversed(lines) if e.get('type') == 'rate_limit_event'
               and isinstance(e.get('rate_limit_info'), dict)), None)
    if not ev:
        return {}
    windows = ev.get('unifiedWindows') or {}
    refused = [w.get('resetsAt') for w in windows.values()
               if w.get('resetsAt') and not str(w.get('status', 'allowed')).startswith('allowed')]
    if not refused and not str(ev.get('status', 'allowed')).startswith('allowed') and ev.get('resetsAt'):
        refused = [ev['resetsAt']]
    return {'windows': {k: (w.get('utilization'), w.get('resetsAt')) for k, w in windows.items()
                        if isinstance(w, dict) and w.get('utilization') is not None and w.get('resetsAt')},
            'resets_at': max(refused) if refused else None}


TRY_AGAIN = re.compile(r'try again (?:at|after) ([^."]+?(?:AM|PM|am|pm))', re.I)


def codex_resets_at(message, now=None):
    """The unix time in Codex's 'try again at 10:18 AM' (or 'at Dec 21st, 2026 10:18 AM'), or None."""
    m = TRY_AGAIN.search(message or '')
    if not m:
        return None
    text = re.sub(r'(\d)(st|nd|rd|th)\b', r'\1', m.group(1).strip())
    now = now or dt.datetime.now()
    for fmt in ('%I:%M %p', '%b %d, %Y %I:%M %p', '%b %d, %Y, %I:%M %p', '%b %d %I:%M %p',
                '%b %d, %I:%M %p'):
        try:
            t = dt.datetime.strptime(text, fmt)
        except ValueError:
            continue
        if fmt == '%I:%M %p':
            t = now.replace(hour=t.hour, minute=t.minute, second=0, microsecond=0)
            if t < now - dt.timedelta(minutes=1):
                t += dt.timedelta(days=1)
        elif '%Y' not in fmt:
            t = t.replace(year=now.year)
        return t.timestamp()
    return None


def parse_claude(lines):
    res = next((e for e in reversed(lines) if e.get('type') == 'result'), None)
    if not res:
        limit = claude_limit(lines)
        return {'limit': limit} if limit else {}
    u = {'input': 0, 'cached': 0, 'cache_write': 0, 'output': 0, 'reasoning': 0}
    for mu in (res.get('modelUsage') or {}).values():
        u['input'] += mu.get('inputTokens', 0)
        u['cached'] += mu.get('cacheReadInputTokens', 0)
        u['cache_write'] += mu.get('cacheCreationInputTokens', 0)
        u['output'] += mu.get('outputTokens', 0)
        u['reasoning'] += mu.get('thinkingTokens', 0)
    # Claude reports uncached input apart from cache reads and writes; count all prompt tokens.
    u['input'] += u['cached'] + u['cache_write']
    return {'usage': u, 'cost_usd': res.get('total_cost_usd'), 'turns': res.get('num_turns'),
            'final': res.get('result'), 'agent_error': res.get('is_error') or None,
            'models_used': sorted(res.get('modelUsage') or {}), 'limit': claude_limit(lines)}


def parse_codex(lines, model, prices):
    u = {'input': 0, 'cached': 0, 'cache_write': 0, 'output': 0, 'reasoning': 0}
    final, turns, err, limit = None, 0, None, {}
    for e in lines:
        if e.get('type') == 'turn.completed':
            x = e.get('usage', {})
            u['input'] += x.get('input_tokens', 0)
            u['cached'] += x.get('cached_input_tokens', 0)
            u['cache_write'] += x.get('cache_write_input_tokens', 0)
            u['output'] += x.get('output_tokens', 0)
            u['reasoning'] += x.get('reasoning_output_tokens', 0)
        elif e.get('type') == 'item.completed':
            it = e.get('item', {})
            if it.get('type') == 'agent_message':
                final = it.get('text')
            elif it.get('type') == 'command_execution':
                turns += 1
        elif e.get('type') in ('error', 'turn.failed'):
            err = json.dumps(e)[:300]
            at = codex_resets_at(e.get('message') or (e.get('error') or {}).get('message'))
            if at:
                limit = {'resets_at': at}
    p = prices.get(model)
    cost = None
    if p:
        cost = ((u['input'] - u['cached']) * p['input'] + u['cached'] * p['cached']
                + u['output'] * p['output']) / 1e6
    return {'usage': u, 'cost_usd': cost, 'turns': turns, 'final': final, 'agent_error': err,
            'models_used': [model], 'limit': limit}


def agent_cmd(config, prompt, run_dir, runs_dir, budget, session=None):
    """The command, environment additions and stdin that run CONFIG on PROMPT in RUN_DIR."""
    name, effort = config.split('-', 1)
    harness, model = MODELS[name]
    if harness == 'claude':
        # No MCP servers and no claude.ai connectors: the runs reach nothing but their directory.
        return (claude_cmd(model, effort, prompt, budget, session),
                {'CLAUDE_CODE_DISABLE_CLAUDE_MDS': '1', 'CLAUDE_CODE_DISABLE_AUTO_MEMORY': '1',
                 'ENABLE_CLAUDEAI_MCP_SERVERS': 'false'}, '')
    return codex_cmd(model, effort, run_dir, session), {'CODEX_HOME': os.path.join(runs_dir, '_codex_home')}, prompt


def run_agent(config, prompt, run_dir, runs_dir, timeout_min, budget, suffix='', session=None):
    """Run one agent in RUN_DIR; its transcript goes to transcript{suffix}.jsonl. session: as
    claude_cmd's; the session's id is returned as session_id."""
    name, effort = config.split('-', 1)
    harness, model = MODELS[name]
    if session == 'new':
        session = ('new', str(uuid.uuid4()))
    cmd, extra, stdin = agent_cmd(config, prompt, run_dir, runs_dir, budget, session)
    env = dict(os.environ, PATH=ensure_python(runs_dir) + os.pathsep + os.environ['PATH'], **extra)
    t0 = time.time()
    timed_out = False
    tpath = os.path.join(run_dir, f'transcript{suffix}.jsonl')
    with open(tpath, 'w', encoding='utf-8') as out, \
            open(os.path.join(run_dir, f'stderr{suffix}.txt'), 'w', encoding='utf-8') as err:
        try:
            subprocess.run(cmd, cwd=run_dir, env=env, stdout=out, stderr=err, input=stdin,
                           timeout=timeout_min * 60, encoding='utf-8')
        except subprocess.TimeoutExpired:
            timed_out = True
    wall = time.time() - t0
    raw = open(tpath, encoding='utf-8').read()
    lines = []
    for ln in raw.splitlines():
        try:
            lines.append(json.loads(ln))
        except ValueError:
            pass
    prices = json.load(open(os.path.join(HERE, 'prices.json'), encoding='utf-8'))['usd_per_mtok']
    info = parse_claude(lines) if harness == 'claude' else parse_codex(lines, model, prices)
    ap = os.path.join(run_dir, 'attempts.jsonl')
    attempts = 0
    if os.path.exists(ap):
        attempts = sum(1 for x in open(ap, encoding='utf-8') if x.strip())
        if suffix and not session:
            os.replace(ap, os.path.join(run_dir, f'attempts{suffix}.jsonl'))
    sid = next((e.get('session_id') or e.get('thread_id') for e in lines
                if e.get('type') == 'thread.started' or e.get('subtype') == 'init'), None)
    if isinstance(info.get('final'), str):
        info['gave_up'] = info['final'].lstrip(' *`').upper().startswith('GIVE UP')
        info['final'] = info['final'][-300:]
    return {'config': config, 'harness': harness, 'model': model, 'effort': effort,
            'wall_s': round(wall, 1), 'timed_out': timed_out, 'attempts': attempts,
            'leak': bool(LEAK.search(raw)), 'read_global': bool(GLOBAL_READ.search(raw)),
            'connector_seen': bool(CONNECTOR.search(raw)), 'session_id': sid, **info}


NUDGE = ('You gave up after {checks} checks and {minutes:.0f} minutes. Keep going: a routine like '
         'this one usually matches only after several rounds of small changes. Read the diff of '
         'your last check, change one thing at a time, and run `python match.py` after each '
         'change. Do not give up before at least {min_checks} checks and {min_minutes} minutes of '
         'work in all; then reply as the task says.')


def run_nudged(config, prompt, run_dir, runs_dir, timeout_min, budget, min_checks, min_minutes,
               max_nudges):
    """run_agent(), resumed with NUDGE up to max_nudges times while the agent gives up (its answer
    starts GIVE UP) before
    min_checks checks or min_minutes minutes. timeout_min bounds all rounds together. Returns
    run_agent's summary over all rounds, with the number of nudges."""
    total = run_agent(config, prompt, run_dir, runs_dir, timeout_min, budget, session='new')
    total['nudges'] = 0
    for k in range(1, max_nudges + 1):
        minutes = total['wall_s'] / 60
        if not total.get('gave_up') or total['timed_out'] or total.get('agent_error') \
                or not total.get('session_id') \
                or (total['attempts'] >= min_checks and minutes >= min_minutes) \
                or timeout_min - minutes < 1:
            break
        s = run_agent(config, NUDGE.format(checks=total['attempts'], minutes=minutes,
                                           min_checks=min_checks, min_minutes=min_minutes),
                      run_dir, runs_dir, timeout_min - minutes, budget, suffix=f'-nudge{k}',
                      session=('resume', total['session_id']))
        for key in ('wall_s',):
            total[key] = round(total[key] + s[key], 1)
        for key in ('cost_usd', 'turns'):
            if s.get(key) is not None:
                total[key] = (total.get(key) or 0) + s[key]
        for key in ('usage',):
            if s.get(key):
                total[key] = {u: total.get(key, {}).get(u, 0) + v for u, v in s[key].items()}
        for key in ('attempts', 'timed_out', 'final', 'agent_error', 'gave_up', 'limit'):
            total[key] = s.get(key) if key != 'final' or s.get(key) else total.get(key)
        total['leak'] |= s['leak']
        total['read_global'] |= s['read_global']
        total['connector_seen'] |= s['connector_seen']
        total['nudges'] = k
    return total


def quality(src_dir):
    """Counts of forms that may mark a source written only to match; reported, never judged."""
    txt = ''
    for root, _dirs, files in os.walk(src_dir):
        for f in files:
            if f.lower().endswith(('.c', '.h')):
                txt += open(os.path.join(root, f), encoding='latin1').read()
    code = re.sub(r'/\*.*?\*/|//[^\n]*', '', txt, flags=re.S)
    return {
        'lines': sum(1 for ln in code.splitlines() if ln.strip()),
        'goto': len(re.findall(r'\bgoto\b', code)),
        'casts': len(re.findall(r'\(\s*(?:(?:unsigned|signed|const)\s+)*(?:char|int|long|struct\s+\w+)'
                                r'\s*(?:far\s*|near\s*)?\**\s*\)', code)),
        'register': len(re.findall(r'\bregister\b', code)),
        'plus_minus': len(re.findall(r'\+=\s*-', code)),
        'big_hex': len(re.findall(r'\b0[xX][0-9A-Fa-f]{4,}\b', code)),
        'comments': len(re.findall(r'/\*|//', txt)),
    }


def run_one(task, config, rep, runs_dir, timeout_min, budget, results=RESULTS, first_timeout=10):
    """CONFIG is MODEL-EFFORT, or FIRST+SECOND for a cascade: FIRST reconstructs within
    FIRST_TIMEOUT minutes; if it matches SECOND cleans the source up, otherwise SECOND starts
    afresh. A cleanup that loses the match is undone."""
    stamp = dt.datetime.now().strftime('%Y%m%d-%H%M%S')
    run_dir = os.path.join(runs_dir, task, f'{config.replace("+", "_then_")}-r{rep}-{stamp}')
    prompt = prepare(task, run_dir)
    tasks = load_tasks()
    row = {'task': task, 'config': config, 'rep': rep, 'started': stamp, 'run_dir': run_dir}
    if '+' not in config:
        s = run_agent(config, prompt, run_dir, runs_dir, timeout_min, budget)
        verdict = verify(task, run_dir)
        row.update(s, match=verdict == 'match', verdict=verdict)
    else:
        first, second = config.split('+')
        s1 = run_agent(first, prompt, run_dir, runs_dir, first_timeout, budget, '-1')
        v1 = verify(task, run_dir)
        s1['verdict'] = v1
        src, src1 = os.path.join(run_dir, 'src'), os.path.join(run_dir, 'src-1')
        shutil.copytree(src, src1)
        if v1 == 'match':
            s1['quality'] = quality(src1)
            cleanup = open(os.path.join(HERE, engine(tasks, task)['cleanup_prompt']), encoding='utf-8').read()
            s2 = run_agent(second, cleanup, run_dir, runs_dir, timeout_min, budget, '-2')
            s2['role'] = 'cleanup'
            v2 = verify(task, run_dir)
            s2['verdict'] = v2
            if v2 != 'match':
                shutil.rmtree(src)
                shutil.copytree(src1, src)
                verdict = verify(task, run_dir)
            else:
                verdict = v2
            s2['kept'] = v2 == 'match'
        else:
            shutil.rmtree(src)
            os.makedirs(src)
            s2 = run_agent(second, prompt, run_dir, runs_dir, timeout_min, budget, '-2')
            s2['role'] = 'fresh'
            verdict = s2['verdict'] = verify(task, run_dir)
        stages = [s1, s2]
        costs = [s.get('cost_usd') for s in stages]
        usage = {k: sum(s.get('usage', {}).get(k, 0) for s in stages)
                 for k in ('input', 'cached', 'cache_write', 'output', 'reasoning')}
        row.update(harness='+'.join(s['harness'] for s in stages), model='+'.join(s['model'] for s in stages),
                   effort='+'.join(s['effort'] for s in stages),
                   wall_s=round(sum(s['wall_s'] for s in stages), 1),
                   timed_out=s2['timed_out'], attempts=sum(s['attempts'] for s in stages),
                   leak=any(s['leak'] for s in stages), read_global=any(s['read_global'] for s in stages),
                   connector_seen=any(s['connector_seen'] for s in stages),
                   usage=usage, cost_usd=None if None in costs else sum(costs),
                   turns=sum(s.get('turns') or 0 for s in stages), final=s2.get('final'),
                   agent_error=s2.get('agent_error'),
                   models_used=sorted({m for s in stages for m in s.get('models_used', [])}),
                   match=verdict == 'match', verdict=verdict, stages=stages)
    if row['match']:
        row['quality'] = quality(os.path.join(run_dir, 'src'))
    with open(results, 'a', encoding='utf-8') as f:
        f.write(json.dumps(row) + '\n')
    return row


def verify(task, run_dir):
    """Compile the agent's src/ with pristine harness copies in a separate directory."""
    vdir = os.path.join(run_dir, '_verify')
    shutil.rmtree(vdir, ignore_errors=True)
    os.makedirs(vdir)
    if os.path.isdir(os.path.join(run_dir, 'src')):
        shutil.copytree(os.path.join(run_dir, 'src'), os.path.join(vdir, 'src'))
    else:
        return 'no_source'
    tasks = load_tasks()
    cfg = match_config(tasks, task)
    if tasks['tasks'][task]['engine'] == 'mom131':
        for root, _dirs, files in os.walk(os.path.join(vdir, 'src')):
            for f in files:
                m = NOT_C.search(open(os.path.join(root, f), encoding='latin1').read())
                if m:
                    open(os.path.join(vdir, 'verdict.txt'), 'w', encoding='utf-8').write(
                        f'not C: {f} uses {m.group(0)}\n')
                    return 'not_c'
    json.dump(cfg, open(os.path.join(vdir, 'match.json'), 'w', encoding='utf-8'))
    r = subprocess.run([sys.executable, os.path.join(MATCHING, engine(tasks, task)['script']),
                        '--config', os.path.join(vdir, 'match.json')], capture_output=True, text=True)
    open(os.path.join(vdir, 'verdict.txt'), 'w', encoding='utf-8').write(r.stdout + r.stderr)
    return {0: 'match', 1: 'mismatch', 2: 'compile_error', 3: 'missing'}.get(r.returncode, 'error')


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest='cmd', required=True)
    sub.add_parser('list')
    p = sub.add_parser('prepare')
    p.add_argument('task')
    p.add_argument('dir')
    r = sub.add_parser('run')
    r.add_argument('task')
    r.add_argument('configs')
    r.add_argument('--reps', type=int, default=1)
    r.add_argument('--jobs', type=int, default=2)
    r.add_argument('--timeout', type=float, default=45, help='minutes per run')
    r.add_argument('--first-timeout', type=float, default=10, help="minutes for a cascade's first agent")
    r.add_argument('--budget', type=float, default=5, help='USD cap per Claude agent')
    r.add_argument('--runs-dir', default=DEFAULT_RUNS)
    r.add_argument('--results', default=RESULTS, help='JSONL file the rows append to')
    a = ap.parse_args()
    if a.cmd == 'list':
        print('tasks:', ', '.join(load_tasks()['tasks']))
        print('models:', ', '.join(f'{k} ({v[1]})' for k, v in MODELS.items()))
        print('efforts:', ', '.join(EFFORTS))
        return
    if a.cmd == 'prepare':
        prepare(a.task, a.dir)
        print('prepared', a.dir)
        return
    tasks = a.task.split(',')
    for t in tasks:
        if t not in load_tasks()['tasks']:
            sys.exit(f'unknown task {t}')
    ensure_python(a.runs_dir)   # once, before the threads
    jobs = [(t, c, rep) for rep in range(1, a.reps + 1) for t in tasks for c in expand(a.configs)]
    uses_codex = any(MODELS[p.split('-')[0]][0] == 'codex' for _t, c, _rep in jobs for p in c.split('+'))
    if uses_codex:
        codex_home(a.runs_dir)
    with cf.ThreadPoolExecutor(a.jobs) as ex:
        futs = {ex.submit(run_one, t, c, rep, a.runs_dir, a.timeout, a.budget, a.results,
                          a.first_timeout): (t, c, rep)
                for t, c, rep in jobs}
        for f in cf.as_completed(futs):
            t, c, rep = futs[f]
            try:
                row = f.result()
                cost = row.get('cost_usd')
                stages = ''.join(f" [{s.get('role', 'first')}: {s['verdict']}]" for s in row.get('stages', []))
                print(f"{t} {c} r{rep}: {row['verdict']}{stages}  ${cost if cost is None else round(cost, 3)}  "
                      f"{row['attempts']} compiles  {row['wall_s']:.0f}s"
                      + ('  LEAK' if row['leak'] else '') + ('  TIMEOUT' if row['timed_out'] else '')
                      + ('  CONNECTOR' if row['connector_seen'] else ''),
                      flush=True)
            except Exception as e:  # one failed run does not stop the others
                print(f'{t} {c} r{rep}: runner error {e!r}', flush=True)
    if uses_codex and codex_login_refreshed(a.runs_dir):
        print('NOTE: Codex refreshed the copied login during this batch. If your own Codex now asks '
              'you to sign in, sign in again.', flush=True)


if __name__ == '__main__':
    main()
