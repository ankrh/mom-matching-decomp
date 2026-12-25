"""Instrument: a window that shows a matching batch's or a sweep's progress live, for the user to
watch.

    batch_watch.py [--runs-dir DIR]
    batch_watch.py --sweep KIND SUBJECTS.json [SUBJECTS.json ...] [--runs-dir DIR]

It only reads what batch.py writes to --runs-dir: plan.json (the batch's routines), holds.json
(until when an agent waits for its usage window), each run's directory (its checks in
attempts.jsonl, its nudge rounds) and batch.jsonl (each finished run).
Without plan.json it shows the runs of the last six hours. With --sweep it shows instead the
subjects of the subjects files (batch.py sweep), each with the newest run of each agent: its
directory under --runs-dir/KIND and its row in KIND.jsonl, and each file's tally. The # column
is the order the runs are launched in; a running agent's detail is what it did last; a bug_test
sweep has a column of the notes tested so far, with their verdicts (each run's results.json).
Its second tab shows the subjects as a tree of who waits
on whom: a subject waits on each subject of an earlier subjects file that holds a routine it
calls, by the routines its note names; opening a subject shows the subjects it waits on, or with
callees first, the subjects waiting on it. Clicking a column's header sorts the rows by it, numbers as
numbers, states by how far along they are and empty cells last; clicking it again reverses the order.
"""
import argparse
import datetime as dt
import glob
import json
import os
import re
import sys
import time
import tkinter as tk
from tkinter import ttk

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from batch import DEFAULT_RUNS, MODELS  # noqa: E402
from version import EXES, fun_name  # noqa: E402

REFRESH_MS = 3000
WHEEL_ROWS = 4                              # rows one notch of the mouse wheel scrolls
STAMP = re.compile(r'(\d{8}-\d{6})$')
COLUMNS = [('order', '#', 40), ('routine', 'Routine', 100), ('agent', 'Agent', 80), ('bytes', 'Bytes', 60), ('state', 'State', 150),
           ('time', 'Time', 70), ('checks', 'Checks', 60), ('last', 'Last check', 220),
           ('best', 'Best in place', 110),
           ('cost', 'List cost', 75)]


SWEEP_COLUMNS = [('order', '#', 40), ('subject', 'Subject', 230), ('agent', 'Agent', 90), ('lines', 'Lines', 55),
                 ('state', 'State', 190), ('time', 'Time', 70), ('cost', 'List cost', 75),
                 ('detail', 'Detail', 380)]
TESTS_COLUMN = ('tests', 'Notes tested', 230)     # a bug_test sweep's, before Detail
RUN = re.compile(r'^(.*)-([a-z0-9]+-[a-z]+)-(\d{8}-\d{6})$')    # SUBJECT-AGENT-STAMP


NUMBER = re.compile(r'-?\d+(\.\d+)?')


STAGES = ['waiting', 'held', 'waiting to run again', 'starting', 'running', 'working', 'reviewing',
          'judging or merging']             # unfinished states, least done first; then failed, then done
DONE = ('matched', 'match', 'integrated', 'pass', 'no change')


def state_rank(text):
    """A state's place in a sort by completion: unfinished by stage, then failed, then done."""
    for i, stage in reversed(list(enumerate(STAGES))):
        if text.startswith(stage):
            return i
    return len(STAGES) + 1 if text.startswith(DONE) else len(STAGES)


def sort_key(value, column=None):
    """A cell's place in a sort: (empty last, number or text); a state by its completion."""
    text = str(value)
    if column == 'state' and text:
        return (0, state_rank(text), text.lower())
    m = NUMBER.search(text.replace('$', ''))
    if not text:
        return (2, 0, '')
    if m and (text[:1].isdigit() or text[:1] in '$-'):
        return (0, float(m.group(0)), '')
    return (1, 0, text.lower())


def when(stamp):
    return dt.datetime.strptime(stamp, '%Y%m%d-%H%M%S')


def read_json(path, default):
    try:
        with open(path, encoding='utf-8') as f:
            return json.load(f)
    except (OSError, ValueError):
        return default


def finished_rows(runs_dir):
    """{run directory: its batch.jsonl row}"""
    rows = {}
    try:
        with open(os.path.join(runs_dir, 'batch.jsonl'), encoding='utf-8') as f:
            for line in f:
                try:
                    r = json.loads(line)
                except ValueError:
                    continue                # a row being written
                rows[os.path.normcase(os.path.normpath(r['run_dir']))] = r
    except OSError:
        pass
    return rows


def checks(run_dir):
    """(number of checks, the last one's result as text, the best share of the target's instructions
    in place as text): the share rises as a routine nears its match, where the count of
    differing bytes jumps with every shift"""
    n, last, best = 0, '', None
    try:
        with open(os.path.join(run_dir, 'attempts.jsonl'), encoding='utf-8') as f:
            for line in f:
                try:
                    a = json.loads(line)
                except ValueError:
                    continue
                if a.get('result') == 'broke_other':
                    continue
                n += 1
                last = a.get('result', '?').replace('_', ' ')
                if a.get('insns'):
                    last += f", {a['same']} of {a['insns']} in place"
                    share = a['same'] / a['insns']
                    best = share if best is None else max(best, share)
                elif a.get('problems') is not None:
                    last += f", {a['problems']} problems"
                if a.get('result') == 'match':
                    best = 1.0
    except OSError:
        pass
    return n, last, '' if best is None else f'{best:.0%}'


def length(run_dir):
    try:
        with open(os.path.join(run_dir, 'target.txt'), encoding='utf-8') as f:
            m = re.search(r'length 0x([0-9A-F]+)', f.readline(), re.I)
            return int(m.group(1), 16) if m else None
    except OSError:
        return None


def snapshot(runs_dir):
    """(heading, [row values], totals line)"""
    plan = read_json(os.path.join(runs_dir, 'plan.json'), None)
    since = when(plan['started']) if plan else dt.datetime.now() - dt.timedelta(hours=6)
    latest = {}                             # routine: its newest run directory since the start
    for d in (d for d in glob.glob(os.path.join(runs_dir, '*', '*'))   # a segment folder's runs:
              if os.path.exists(os.path.join(d, 'match.json'))):           # a matching run has one
        m = STAMP.search(d)
        if m and when(m.group(1)) >= since - dt.timedelta(seconds=5):
            name = os.path.basename(d).split('-')[0]
            if name not in latest or m.group(1) > STAMP.search(latest[name]).group(1):
                latest[name] = d
    order = [r['routine'] for r in plan['routines']] if plan else sorted(latest)
    size = {r['routine']: r['bytes'] for r in plan['routines']} if plan else {}
    agent_of = {r['routine']: r.get('agent', '') for r in plan['routines']} if plan else {}
    done = finished_rows(runs_dir)
    holds = {h: v for h, v in read_json(os.path.join(runs_dir, 'holds.json'), {}).items()
             if v.get('until', 0) > time.time()}

    def wait_text(agent):           # a waiting routine's state: when its agent may start again
        h = holds.get(MODELS.get(agent.split('-')[0], ('',))[0]) if agent else None
        return f"waiting, from {dt.datetime.fromtimestamp(h['until']):%a %H:%M}" if h else 'waiting'
    rows, tally, spent = [], {'matched': 0, 'failed': 0, 'running': 0, 'waiting': 0}, 0.0
    for place, name in enumerate(order, 1):
        d = latest.get(name)
        n_bytes = size.get(name) or (length(d) if d else None)
        if d is None:
            rows.append(((place, name, agent_of.get(name, ''), n_bytes or '', wait_text(agent_of.get(name)),
                          '', '', '', '', ''), 'waiting'))
            tally['waiting'] += 1
            continue
        n, last, best = checks(d)
        r = done.get(os.path.normcase(os.path.normpath(d)))
        if r and r['outcome'] == 'agent_error':     # stopped by the service: it runs again
            tally['waiting'] += 1                   # once the usage window resets
            held = wait_text(r.get('agent'))
            rows.append(((place, name, r.get('agent', ''), n_bytes or '',
                          'waiting to run again' if held == 'waiting' else held.replace('waiting', 'held'),
                          '', '', '', '', ''), 'waiting'))
        elif r:
            ok = r['outcome'] in ('integrated', 'match')
            tally['matched' if ok else 'failed'] += 1
            spent += r.get('cost_usd') or 0
            state = r['outcome'].replace('_', ' ') + (f", {r['nudges']} nudge{'s' if r['nudges'] > 1 else ''}" if r.get('nudges') else '')
            secs = r.get('wall_s') or 0
            cost = f"${r['cost_usd']:.2f}" if r.get('cost_usd') is not None else ''
            rows.append(((place, name, r.get('agent', ''), n_bytes or '', state, f'{secs / 60:.1f} min', n, last, best, cost),
                         'matched' if ok else 'failed'))
        else:
            nudges = len(glob.glob(os.path.join(d, 'transcript-nudge*.jsonl')))
            secs = (dt.datetime.now() - when(STAMP.search(d).group(1))).total_seconds()
            idle = time.time() - max((os.path.getmtime(p) for p in glob.glob(os.path.join(d, '*'))),
                                     default=time.time())
            state = 'running' + (f', nudge {nudges}' if nudges else '') \
                + (f', quiet {idle / 60:.0f} min' if idle > 300 else '')
            tally['running'] += 1
            rows.append(((place, name, agent_of.get(name, ''), n_bytes or '', state, f'{secs / 60:.1f} min', n, last, best, ''),
                         'running'))
    heading = (f"Batch started {since:%H:%M}" + (f", agent {', '.join(plan['agents'])}" if plan else
                                                  ' (no plan.json: runs of the last six hours)'))
    for h, v in sorted(holds.items()):
        heading += f"; {h.capitalize()} waits until {dt.datetime.fromtimestamp(v['until']):%a %H:%M} ({v['why']})"
    totals = (f"{tally['matched']} matched, {tally['failed']} failed, {tally['running']} running, "
              f"{tally['waiting']} waiting; spent ${spent:.2f} at list prices")
    return heading, rows, totals, {}


def sweep_rows(runs_dir, kind):
    """{run directory: its KIND.jsonl row}"""
    rows = {}
    try:
        with open(os.path.join(runs_dir, f'{kind}.jsonl'), encoding='utf-8') as f:
            for line in f:
                try:
                    r = json.loads(line)
                except ValueError:
                    continue
                rows[os.path.normcase(os.path.normpath(r['run_dir']))] = r
    except OSError:
        pass
    return rows


def sweep_state(d):
    """What a sweep run without a log row is doing, from the files its directory has so far."""
    def mtime(name):
        p = os.path.join(d, name)
        return os.path.getmtime(p) if os.path.exists(p) else None
    review, first, judged = mtime('transcript_review.jsonl'), mtime('transcript.jsonl'), mtime('_verify')
    last_agent = review or first
    if judged and last_agent and judged >= last_agent:
        return 'judging or merging'
    if review:
        return 'reviewing'
    return 'working' if first else 'starting'


def activity(d):
    """What a running agent did last, by its transcript's end, and how long ago it wrote to it."""
    p = os.path.join(d, 'transcript_review.jsonl')
    p = p if os.path.exists(p) else os.path.join(d, 'transcript.jsonl')
    try:
        with open(p, 'rb') as f:
            f.seek(max(0, os.path.getsize(p) - 200000))
            lines = f.read().decode('utf-8', 'replace').splitlines()
        ago = max(0, dt.datetime.now().timestamp() - os.path.getmtime(p))
    except OSError:
        return ''
    for line in reversed(lines):
        try:
            e = json.loads(line)
        except ValueError:
            continue
        if e.get('subtype') == 'task_summary' and e.get('detail'):
            return f"{ago:.0f} s ago: {e['detail']}"[:200]
    return f'{ago:.0f} s ago'


def tests_of(d):
    """{verdict: notes} of a bug_test run so far, 'notes' being all it was given."""
    got = [r.get('verdict') for r in read_json(os.path.join(d, 'results.json'), {}).values()]
    try:
        n = len(open(os.path.join(d, 'notes.txt'), encoding='latin1').read().split('\n\n')) - 1
    except OSError:
        n = 0
    return {'notes': n, **{v: got.count(v) for v in ('confirmed', 'wrong', 'untestable')}}


def tests_text(t):
    done = {v: n for v, n in t.items() if v != 'notes' and n}
    return f"{sum(done.values())}/{t['notes']}" + (': ' if done else '') + \
        ', '.join(f'{n} {v}' for v, n in done.items())


def sweep_snapshot(runs_dir, kind, files):
    """(heading, [row values], totals line) of a sweep over the subjects files."""
    latest = {}                             # (subject's directory key, agent): newest run directory
    for d in glob.glob(os.path.join(runs_dir, kind, '*')):
        m = RUN.match(os.path.basename(d))
        if m:
            k = (m.group(1), m.group(2))
            if k not in latest or m.group(3) > RUN.match(os.path.basename(latest[k])).group(3):
                latest[k] = d
    by_key = {}
    for (key, agent), d in latest.items():
        by_key.setdefault(key, []).append((agent, d))
    done = sweep_rows(runs_dir, kind)
    rows, spent, per_file = [], 0.0, []
    tested = {'notes': 0, 'confirmed': 0, 'wrong': 0, 'untestable': 0}

    def tests(d=None):                      # the cell before a bug_test row's detail
        if kind != 'bug_test':
            return ()
        t = tests_of(d) if d else None
        for v, n in (t or {}).items():
            tested[v] += n
        return (tests_text(t) if t else '',)
    tally = {'integrated': 0, 'failed': 0, 'running': 0, 'waiting': 0, 'judged': 0}
    states = {}                             # subject: (its furthest run's state, its tag)
    place = 0
    for path in files:
        subjects = read_json(path, [])
        ft = {'integrated': 0, 'failed': 0, 'running': 0}
        for s in subjects:
            place += 1
            key = re.sub(r'\W+', '_', s['name'])
            runs = by_key.get(key, [])
            got = {}                        # what the subject's runs have come to: their row
            if not runs:
                rows.append(((place, s['name'], '', s.get('lines', ''), 'waiting', '', '', *tests(), ''), 'waiting'))
                tally['waiting'] += 1
                states[s['name']] = ('waiting', 'waiting')
                continue
            for agent, d in sorted(runs):
                r = done.get(os.path.normcase(os.path.normpath(d)))
                if r and r['outcome'] == 'agent_error':
                    rows.append(((place, s['name'], agent, s.get('lines', ''), 'waiting to run again', '', '', *tests(),
                                  (r.get('detail') or '')[:200]), 'waiting'))
                    got['waiting'] = rows[-1]
                elif r:
                    ok = r['outcome'] in ('integrated', 'no_change')
                    outcome = 'integrated' if ok else 'judged' if r['outcome'] == 'pass' else 'failed'
                    cost = float(r.get('cost_usd') or 0)
                    spent += cost
                    rows.append(((place, s['name'], agent, s.get('lines', ''), r['outcome'].replace('_', ' '),
                                  f"{float(r.get('wall_s') or 0) / 60:.1f} min", f'${cost:.2f}', *tests(d),
                                  (r.get('detail') or '')[:200]),
                                 'matched' if ok else 'judged' if r['outcome'] == 'pass' else 'failed'))
                    got[outcome] = rows[-1]
                else:
                    secs = (dt.datetime.now() - when(RUN.match(os.path.basename(d)).group(3))).total_seconds()
                    rows.append(((place, s['name'], agent, s.get('lines', ''), sweep_state(d),
                                  f'{secs / 60:.1f} min', '', *tests(d), activity(d)), 'running'))
                    got['running'] = rows[-1]
            # the subject counts once, by the furthest its runs got (a judge-only pass is not merged)
            best = next(x for x in ('integrated', 'running', 'waiting', 'failed', 'judged') if x in got)
            tally[best] += 1
            states[s['name']] = (got[best][0][4], got[best][1])
            ft[best] = ft.get(best, 0) + 1
        if ft['integrated'] or ft['failed'] or ft['running']:
            name = os.path.splitext(os.path.basename(path))[0]
            per_file.append(f"{name} {ft['integrated']}/{len(subjects)}"
                            + (f", {ft['failed']} failed" if ft['failed'] else '')
                            + (f", {ft['running']} running" if ft['running'] else ''))
    heading = f'{kind} sweep: ' + ('; '.join(per_file) if per_file else 'no run yet')
    totals = (f"{tally['integrated']} integrated, {tally['failed']} failed, {tally['running']} running, "
              f"{tally['waiting']} waiting" + (f", {tally['judged']} judged only" if tally['judged'] else '')
              + f"; spent ${spent:.2f} at list prices"
              + (f'; notes tested {tests_text(tested)}' if kind == 'bug_test' else ''))
    return heading, rows, totals, states


def subject_graph(files):
    """([(subject, its file's stem, its lines)] in launch order, {subject: the subjects it waits
    on}): those of earlier subjects files holding a routine it calls. A routine is known by its
    placeholder name, which a note names and symbols.json gives a named routine back."""
    import overview as o
    parts = o.gather(o.VERSION)
    syms = parts[-1]

    def key(name):
        if name.startswith('FUN_'):
            return name
        at = next(((e, syms.address(name, e)) for e in EXES if syms.address(name, e)), None)
        return fun_name(at[0], at[1][1]) if at else name
    calls = {key(n): {key(c) for c in cs} for n, cs in o.call_graph(parts).items()}
    subjects, place, home, holds = [], {}, {}, {}
    for i, path in enumerate(files):
        stem = os.path.splitext(os.path.basename(path))[0]
        for s in read_json(path, []):
            subjects.append((s['name'], stem, s.get('lines', '')))
            place[s['name']] = i
            holds[s['name']] = [key(x) for x in re.findall(r'`(\w+)`', s.get('note', ''))]
            for x in holds[s['name']]:
                home.setdefault(x, s['name'])
    waits = {n: {home[c] for x in holds[n] for c in calls.get(x, ())
                 if c in home and home[c] != n and place[home[c]] < place[n]} for n, *_ in subjects}
    return subjects, waits


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    p.add_argument('--runs-dir', default=DEFAULT_RUNS)
    p.add_argument('--sweep', nargs='+', metavar=('KIND', 'SUBJECTS'),
                   help='a sweep kind and its subjects files, instead of a matching batch')
    a = p.parse_args()
    if not os.path.isdir(a.runs_dir):
        sys.exit(f'{a.runs_dir}: no such directory')
    if a.sweep and len(a.sweep) < 2:
        sys.exit('--sweep KIND SUBJECTS.json [...]')
    for path in (a.sweep or [])[1:]:
        if not os.path.isfile(path):
            sys.exit(f'{path}: no such subjects file')
    columns = SWEEP_COLUMNS if a.sweep else COLUMNS
    if a.sweep and a.sweep[0] == 'bug_test':
        columns = columns[:-1] + [TESTS_COLUMN] + columns[-1:]

    def snap():
        return sweep_snapshot(a.runs_dir, a.sweep[0], a.sweep[1:]) if a.sweep else snapshot(a.runs_dir)

    root = tk.Tk()
    root.title(f'Sweep: {a.sweep[0]}' if a.sweep else 'Matching batch')
    head = ttk.Label(root, font=('Segoe UI', 10, 'bold'))
    head.pack(anchor='w', padx=8, pady=(8, 4))
    tabs = ttk.Notebook(root) if a.sweep else None
    turned = {'delta': 0}                   # wheel turn not yet scrolled: Windows counts 120 a notch

    def wheel(event):
        turned['delta'] += event.delta
        n = int(turned['delta'] * WHEEL_ROWS / 120)
        if n:
            turned['delta'] -= n * 120 / WHEEL_ROWS
            event.widget.yview_scroll(-n, 'units')
        return 'break'

    def scrolled(parent, cols, show):
        """A tree of rows coloured by state, with its scroll bar, packed into parent."""
        body = ttk.Frame(parent)
        t = ttk.Treeview(body, columns=[c[0] for c in cols], show=show, height=24)
        for key, title, width in cols:
            t.heading(key, text=title)
            t.column(key, width=width, anchor='w')
        for tag, colour in (('matched', '#d7f5d7'), ('failed', '#f8d7d7'), ('running', '#fff3c4'),
                            ('judged', '#d7e8fa'), ('waiting', '#ffffff')):
            t.tag_configure(tag, background=colour)
        body.pack(fill='both', expand=True, padx=8 if tabs is None else 0)
        bar = ttk.Scrollbar(body, orient='vertical', command=t.yview)
        t.configure(yscrollcommand=bar.set)
        bar.pack(side='right', fill='y')
        t.pack(side='left', fill='both', expand=True)
        t.bind('<MouseWheel>', wheel)
        return t

    runs = ttk.Frame(tabs) if tabs else root
    tree = scrolled(runs, columns, 'headings')
    order = {'key': None, 'reverse': False}     # None: the plan's order

    def sort_by(key):
        order['reverse'] = not order['reverse'] if order['key'] == key else False
        order['key'] = key
        for k, title, _w in columns:
            arrow = (' \u25bc' if order['reverse'] else ' \u25b2') if k == key else ''
            tree.heading(k, text=title + arrow)
        refresh(again=False)

    for key, title, _w in columns:
        tree.heading(key, command=lambda k=key: sort_by(k))
    graph = None
    if tabs:
        tabs.add(runs, text='Runs')
        deps = ttk.Frame(tabs)
        tabs.add(deps, text='Dependencies')
        tabs.pack(fill='both', expand=True, padx=8)
        graph = dependency_tab(deps, scrolled, a.sweep[1:])
    foot = ttk.Label(root)
    foot.pack(anchor='w', padx=8, pady=(4, 8))

    def refresh(again=True):
        try:
            heading, rows, totals, states = snap()
        except Exception as e:              # a file caught mid-write: try again next time
            foot.config(text=f'read error: {e!r}')
        else:
            if order['key']:
                i = [c[0] for c in columns].index(order['key'])
                rows.sort(key=lambda r: sort_key(r[0][i], order['key']), reverse=order['reverse'])
                if order['reverse']:        # empty cells last either way
                    rows.sort(key=lambda r: sort_key(r[0][i], order['key'])[0] == 2)
            head.config(text=heading)
            top = tree.yview()[0]
            tree.delete(*tree.get_children())
            for values, tag in rows:
                tree.insert('', 'end', values=values, tags=(tag,))
            tree.yview_moveto(top)
            if graph:
                graph(states)
            foot.config(text=f'{totals}   (updated {dt.datetime.now():%H:%M:%S})')
        if again:
            root.after(REFRESH_MS, refresh)

    refresh()
    root.mainloop()


TREE_COLUMNS = [('file', 'Subjects file', 100), ('lines', 'Lines', 55), ('state', 'State', 190),
                ('waits', 'Still waits on', 100), ('waited', 'Waited on by', 90)]


def dependency_tab(parent, scrolled, files):
    """Fills parent with the subjects' tree of who waits on whom; returns the function that
    shows the subjects' states, {subject: (state, tag)}, in it."""
    top = ttk.Frame(parent)
    top.pack(fill='x', pady=4)
    mode, hide = tk.StringVar(value='callers'), tk.BooleanVar(value=False)
    note = ttk.Label(parent)
    tree = scrolled(parent, TREE_COLUMNS, 'tree headings')
    tree.heading('#0', text='Subject')
    tree.column('#0', width=330)
    try:
        subjects, waits = subject_graph(files)
    except Exception as e:                  # the source caught mid-write: no tree this time
        note.config(text=f'could not read the call graph: {e!r}')
        note.pack(before=tree.master, anchor='w')
        return None
    place = {n: i for i, (n, *_r) in enumerate(subjects)}
    info = {n: (stem, lines) for n, stem, lines in subjects}
    waited = {n: set() for n in place}
    for n, ws in waits.items():
        for w in ws:
            waited[w].add(n)
    view = {'states': {}, 'built': None, 'open': set()}

    def done(n):
        return view['states'].get(n, ('', ''))[1] == 'matched'

    def shown(n):
        return not (hide.get() and done(n))

    def below(n):                           # what opening n shows
        return sorted((x for x in (waits if mode.get() == 'callers' else waited)[n] if shown(x)),
                      key=place.get)

    def values(n):
        state, tag = view['states'].get(n, ('waiting', 'waiting'))
        left = sum(not done(x) for x in waits[n])
        return ((info[n][0], info[n][1], state,
                 f'{left} of {len(waits[n])}' if waits[n] else '', len(waited[n]) or ''), tag)

    def add(parent_id, n):
        iid = f'{parent_id}|{n}' if parent_id else n
        vals, tag = values(n)
        tree.insert(parent_id, 'end', iid=iid, text=n, values=vals, tags=(tag,))
        if below(n):
            tree.insert(iid, 'end', iid=iid + '|', text='...')     # filled when opened

    def fill(iid):
        if tree.exists(iid + '|'):
            tree.delete(iid + '|')
            for x in below(iid.rsplit('|', 1)[-1]):
                add(iid, x)

    def opened(_event):
        iid = tree.focus()
        fill(iid)
        view['open'].add(iid)

    def closed(_event):
        view['open'].discard(tree.focus())
    tree.bind('<<TreeviewOpen>>', opened)
    tree.bind('<<TreeviewClose>>', closed)

    def build():
        at = tree.yview()[0]
        tree.delete(*tree.get_children())
        above = waited if mode.get() == 'callers' else waits
        for n in sorted(place, key=place.get):
            if shown(n) and not any(shown(x) for x in above[n]):
                add('', n)
        for iid in sorted(view['open'], key=lambda i: i.count('|')):
            if tree.exists(iid):
                fill(iid)
                tree.item(iid, open=True)
        tree.yview_moveto(at)

    def items(parent_id=''):
        for iid in tree.get_children(parent_id):
            yield iid
            yield from items(iid)

    def show(states):
        view['states'] = states
        key = (mode.get(), hide.get(), frozenset(n for n in place if shown(n)))
        if key != view['built']:
            view['built'] = key
            build()
            return
        for iid in items():
            if not iid.endswith('|'):
                vals, tag = values(iid.rsplit('|', 1)[-1])
                tree.item(iid, values=vals, tags=(tag,))

    def again():
        show(view['states'])
    for value, text in (('callers', 'Callers first: open a subject to see what it waits on'),
                        ('callees', 'Callees first: open a subject to see what waits on it')):
        ttk.Radiobutton(top, text=text, value=value, variable=mode, command=again).pack(side='left', padx=(0, 12))
    ttk.Checkbutton(top, text='Hide integrated subjects', variable=hide, command=again).pack(side='left')
    return show


if __name__ == '__main__':
    main()
