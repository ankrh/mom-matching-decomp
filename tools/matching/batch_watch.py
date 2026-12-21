"""Instrument: a window that shows a matching batch's progress live, for the user to watch.

    batch_watch.py [--runs-dir DIR]

It only reads what batch_dos.py writes to --runs-dir: plan.json (the batch's routines), holds.json
(until when an agent waits for its usage window), each run's directory (its checks in
attempts.jsonl, its nudge rounds) and batch.jsonl (each finished run).
Without plan.json it shows the runs of the last six hours. Clicking a column's header sorts the
rows by it, numbers as numbers and empty cells last; clicking it again reverses the order.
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

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from batch_dos import DEFAULT_RUNS, MODELS  # noqa: E402
from version_dos import FILE_PREFIX  # noqa: E402

REFRESH_MS = 3000
STAMP = re.compile(r'(\d{8}-\d{6})$')
COLUMNS = [('routine', 'Routine', 100), ('agent', 'Agent', 80), ('bytes', 'Bytes', 60), ('state', 'State', 150),
           ('time', 'Time', 70), ('checks', 'Checks', 60), ('last', 'Last check', 220),
           ('best', 'Best in place', 110),
           ('cost', 'List cost', 75)]


NUMBER = re.compile(r'-?\d+(\.\d+)?')


def sort_key(value):
    """A cell's place in a sort: (empty last, number or text)."""
    text = str(value)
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
    for d in (d for d in glob.glob(os.path.join(runs_dir, '*', 'FUN_*'))     # any executable's
              if re.match(FILE_PREFIX, os.path.basename(os.path.dirname(d)))):  # segment folder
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
    for name in order:
        d = latest.get(name)
        n_bytes = size.get(name) or (length(d) if d else None)
        if d is None:
            rows.append(((name, agent_of.get(name, ''), n_bytes or '', wait_text(agent_of.get(name)),
                          '', '', '', '', ''), 'waiting'))
            tally['waiting'] += 1
            continue
        n, last, best = checks(d)
        r = done.get(os.path.normcase(os.path.normpath(d)))
        if r and r['outcome'] == 'agent_error':     # stopped by the service: it runs again
            tally['waiting'] += 1                   # once the usage window resets
            held = wait_text(r.get('agent'))
            rows.append(((name, r.get('agent', ''), n_bytes or '',
                          'waiting to run again' if held == 'waiting' else held.replace('waiting', 'held'),
                          '', '', '', '', ''), 'waiting'))
        elif r:
            ok = r['outcome'] in ('integrated', 'match')
            tally['matched' if ok else 'failed'] += 1
            spent += r.get('cost_usd') or 0
            state = r['outcome'].replace('_', ' ') + (f", {r['nudges']} nudge{'s' if r['nudges'] > 1 else ''}" if r.get('nudges') else '')
            secs = r.get('wall_s') or 0
            cost = f"${r['cost_usd']:.2f}" if r.get('cost_usd') is not None else ''
            rows.append(((name, r.get('agent', ''), n_bytes or '', state, f'{secs / 60:.1f} min', n, last, best, cost),
                         'matched' if ok else 'failed'))
        else:
            nudges = len(glob.glob(os.path.join(d, 'transcript-nudge*.jsonl')))
            secs = (dt.datetime.now() - when(STAMP.search(d).group(1))).total_seconds()
            idle = time.time() - max((os.path.getmtime(p) for p in glob.glob(os.path.join(d, '*'))),
                                     default=time.time())
            state = 'running' + (f', nudge {nudges}' if nudges else '') \
                + (f', quiet {idle / 60:.0f} min' if idle > 300 else '')
            tally['running'] += 1
            rows.append(((name, agent_of.get(name, ''), n_bytes or '', state, f'{secs / 60:.1f} min', n, last, best, ''),
                         'running'))
    heading = (f"Batch started {since:%H:%M}" + (f", agent {', '.join(plan['agents'])}" if plan else
                                                  ' (no plan.json: runs of the last six hours)'))
    for h, v in sorted(holds.items()):
        heading += f"; {h.capitalize()} waits until {dt.datetime.fromtimestamp(v['until']):%a %H:%M} ({v['why']})"
    totals = (f"{tally['matched']} matched, {tally['failed']} failed, {tally['running']} running, "
              f"{tally['waiting']} waiting; spent ${spent:.2f} at list prices")
    return heading, rows, totals


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    p.add_argument('--runs-dir', default=DEFAULT_RUNS)
    a = p.parse_args()
    if not os.path.isdir(a.runs_dir):
        sys.exit(f'{a.runs_dir}: no such directory')

    root = tk.Tk()
    root.title('Matching batch')
    head = ttk.Label(root, font=('Segoe UI', 10, 'bold'))
    head.pack(anchor='w', padx=8, pady=(8, 4))
    tree = ttk.Treeview(root, columns=[c[0] for c in COLUMNS], show='headings', height=14)
    order = {'key': None, 'reverse': False}     # None: the plan's order

    def sort_by(key):
        order['reverse'] = not order['reverse'] if order['key'] == key else False
        order['key'] = key
        for k, title, _w in COLUMNS:
            arrow = (' \u25bc' if order['reverse'] else ' \u25b2') if k == key else ''
            tree.heading(k, text=title + arrow)
        refresh(again=False)

    for key, title, width in COLUMNS:
        tree.heading(key, text=title, command=lambda k=key: sort_by(k))
        tree.column(key, width=width, anchor='w')
    for tag, colour in (('matched', '#d7f5d7'), ('failed', '#f8d7d7'), ('running', '#fff3c4'),
                        ('waiting', '#ffffff')):
        tree.tag_configure(tag, background=colour)
    tree.pack(fill='both', expand=True, padx=8)
    foot = ttk.Label(root)
    foot.pack(anchor='w', padx=8, pady=(4, 8))

    def refresh(again=True):
        try:
            heading, rows, totals = snapshot(a.runs_dir)
        except Exception as e:              # a file caught mid-write: try again next time
            foot.config(text=f'read error: {e!r}')
        else:
            if order['key']:
                i = [c[0] for c in COLUMNS].index(order['key'])
                rows.sort(key=lambda r: sort_key(r[0][i]), reverse=order['reverse'])
                if order['reverse']:        # empty cells last either way
                    rows.sort(key=lambda r: sort_key(r[0][i])[0] == 2)
            head.config(text=heading)
            top = tree.yview()[0]
            tree.delete(*tree.get_children())
            for values, tag in rows:
                tree.insert('', 'end', values=values, tags=(tag,))
            tree.yview_moveto(top)
            foot.config(text=f'{totals}   (updated {dt.datetime.now():%H:%M:%S})')
        if again:
            root.after(REFRESH_MS, refresh)

    refresh()
    root.mainloop()


if __name__ == '__main__':
    main()
