"""Instrument: ranks the configurations in results.jsonl by cost per byte-matching reconstruction;
read by the user.

    scoreboard.py [--task TASK] [--out scoreboard.md]

Cost per match is a configuration's total cost over all its runs divided by its matches, so the
runs that failed are paid for by the ones that matched. Runs whose transcript shows the agent
reached the project's own reconstructions (`leak`) or that have no cost are listed but not ranked.
"""
import argparse
import json
import os
import statistics
from collections import defaultdict

HERE = os.path.dirname(os.path.abspath(__file__))


def fmt_usd(x):
    return '-' if x is None else (f'${x:.4f}' if x < 0.1 else f'${x:.2f}')


def fmt_tok(x):
    return '-' if x is None else (f'{x / 1e6:.2f}M' if x >= 1e6 else f'{x / 1e3:.0f}k')


def fmt_n(x):
    return '-' if x is None else f'{x:.1f}'


def fmt_quality(q):
    if not q:
        return ''
    return (f"{q['lines']} lines, {q['goto']} goto, {q['casts']} casts, {q['big_hex']} long hex, "
            f"{q['register']} register, {q['plus_minus']} `+= -`")


def stage_note(s):
    note = f"{s.get('role', 'first')} {s['config']}: {s['verdict']} {fmt_usd(s.get('cost_usd'))}"
    if s.get('role') == 'cleanup' and not s.get('kept'):
        note += ' (undone)'
    if s.get('quality'):
        note += f" ({s['quality']['goto']} goto, {s['quality']['casts']} casts before)"
    return note


def board(rows, task):
    out = [f'## {task}', '']
    by = defaultdict(list)
    for r in rows:
        by[r['config']].append(r)
    ranked, unranked = [], []
    for cfg, rs in by.items():
        ok = [r for r in rs if not r['leak'] and r.get('cost_usd') is not None]
        if not ok:
            unranked.append((cfg, rs))
            continue
        cost = sum(r['cost_usd'] for r in ok)
        m = sum(r['match'] for r in ok)
        q = [r['quality'] for r in ok if r.get('quality')]
        ranked.append({
            'config': cfg, 'model': ok[0]['model'], 'effort': ok[0]['effort'], 'runs': len(ok),
            'matches': m, 'per_match': cost / m if m else None, 'per_run': cost / len(ok),
            'tok_in': statistics.mean(r['usage']['input'] for r in ok),
            'tok_out': statistics.mean(r['usage']['output'] for r in ok),
            'compiles': statistics.mean(r['attempts'] for r in ok),
            'wall': statistics.mean(r['wall_s'] for r in ok),
            'goto': statistics.mean(x['goto'] for x in q) if q else None,
            'casts': statistics.mean(x['casts'] for x in q) if q else None,
        })
    ranked.sort(key=lambda c: (c['per_match'] is None, c['per_match'] or c['per_run']))
    out += ['| # | Config | Model | Effort | Matches | Cost per match | Cost per run | '
            'Input tokens | Output tokens | Compiles | Minutes | goto | Casts |',
            '|---|---|---|---|---|---|---|---|---|---|---|---|---|']
    for i, c in enumerate(ranked, 1):
        out.append(f"| {i if c['matches'] else '-'} | {c['config']} | {c['model']} | {c['effort']} | "
                   f"{c['matches']}/{c['runs']} | {fmt_usd(c['per_match'])} | {fmt_usd(c['per_run'])} | "
                   f"{fmt_tok(c['tok_in'])} | {fmt_tok(c['tok_out'])} | {c['compiles']:.1f} | "
                   f"{c['wall'] / 60:.1f} | {fmt_n(c['goto'])} | {fmt_n(c['casts'])} |")
    out += ['', 'Token columns are means per run; input counts cached prompt tokens too. `goto` and Casts '
            "are means over the matched sources. A cascade's cost, compiles and minutes are its stages' sums.", '']
    if unranked:
        out += ['Not ranked: ' + '; '.join(
            f"{cfg} ({', '.join(sorted({'leak' if r['leak'] else 'no cost' for r in rs}))})"
            for cfg, rs in sorted(unranked)), '']
    out += ['### Runs', '', '| Config | Run | Verdict | Stages | Cost | Compiles | Minutes | Quality | Notes |',
            '|---|---|---|---|---|---|---|---|---|']
    for r in sorted(rows, key=lambda r: (r['config'], r['rep'], r['started'])):
        notes = ', '.join(n for n, on in (('leak', r['leak']), ('read global instructions', r.get('read_global')),
                                          ('timeout', r['timed_out']),
                                          ('connector', r.get('connector_seen')),
                                          ('agent error', r.get('agent_error'))) if on)
        stages = ', '.join(stage_note(s) for s in r.get('stages', []))
        out.append(f"| {r['config']} | {r['rep']} ({r['started']}) | {r['verdict']} | {stages} | "
                   f"{fmt_usd(r.get('cost_usd'))} | {r['attempts']} | {r['wall_s'] / 60:.1f} | "
                   f"{fmt_quality(r.get('quality'))} | {notes} |")
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--task')
    ap.add_argument('--out', default=os.path.join(HERE, 'scoreboard.md'))
    ap.add_argument('--results', default=os.path.join(HERE, 'results.jsonl'))
    a = ap.parse_args()
    path = a.results
    rows = [json.loads(x) for x in open(path, encoding='utf-8') if x.strip()] if os.path.exists(path) else []
    tasks = sorted({r['task'] for r in rows if not a.task or r['task'] == a.task})
    lines = ['# Matching-reconstruction scoreboard', '',
             'Generated by `tools/matching/bench/scoreboard.py` from `results.jsonl`. A match is the '
             "runner's own recompile of the agent's source. Codex costs are priced from `prices.json`.", '']
    for t in tasks:
        lines += board([r for r in rows if r['task'] == t], t)
    if not tasks:
        lines.append('No runs yet.')
    open(a.out, 'w', encoding='utf-8').write('\n'.join(lines) + '\n')
    print(f'wrote {a.out} ({len(rows)} runs)')


if __name__ == '__main__':
    main()
