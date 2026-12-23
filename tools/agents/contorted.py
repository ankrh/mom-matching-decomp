"""Instrument: lists the forms in a version's C source that were likely written only to make the
bytes match (TASKS.md: UNCONTORT), by kind and file; read by agents undoing them and by the user.
A candidate is a pattern, not a verdict: some are what the original's programmer wrote.

    contorted.py [--version DIR]               counts by kind and file
    contorted.py --list KIND [--version DIR]   each candidate of KIND: file, line, text

Kinds:
  bare       a statement that is a lone string or name (`"VORTEX";`, `unused;`): a string put in
             the pool, or a local kept in the frame, without code
  negative   a constant negative subscript: a table reached through a base inside another
  folded     a subscript written as a difference of constants (`f_43[0x5A - 0x43]`)
  pun        a global read through a cast of its address (`*(void far **)&g_E5CA`)
  recast     a name cast to a record type (`(struct s_00EE *)g_825C`); not a call's result, as
             an allocator's is
  offset     a global's address plus a byte count (`(char *)g_I1C06 + value * 30`)
  alias      two names for one address of an executable in symbols.json
  noted      a comment that names the compiler or the bytes as the reason for a form
"""
import argparse
import collections
import os
import re
import sys

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from version import symbols_path, VERSION, Symbols, source_files  # noqa: E402

G = r'[A-Za-z_]\w*'
KINDS = {
    'bare': re.compile(r'^\s+(?:"(?:\\.|[^"\\])*"|(?!(?:break|continue|return|default|else)\b)' + G
                       + r')\s*;\s*$'),
    'negative': re.compile(r'\[\s*-\s*\d'),
    'folded': re.compile(r'\[\s*(?:0x[0-9A-Fa-f]+|\d+)\s*-\s*(?:0x[0-9A-Fa-f]+|\d+)\s*\]'),
    'pun': re.compile(r'\*\s*\(\s*[^()]*\*\s*\)\s*&\s*' + G),
    'recast': re.compile(r'\(\s*struct\s+\w+\s*(?:far\s*|near\s*)?\*\s*\)\s*&?\s*' + G + r'(?!\w|\s*\()'),
    'offset': re.compile(r'\(\s*(?:unsigned\s+)?char\s*(?:far\s*)?\*\s*\)\s*\(?\s*&?\s*' + G
                         + r'(?:\[[^]]*\])*\s*\)?\s*[-+]'),
    'noted': re.compile(r'/\*.*?\b(?:BCC|compiler|folds?|bytes match|without making code|frame)\b',
                        re.I),
}


def code_only(text):
    """text with its comments and the insides of its string literals blanked, lines kept, so that
    patterns see only code."""
    return re.sub(r'/\*.*?\*/|"(?:\\.|[^"\\\n])*"',
                  lambda m: re.sub(r'[^\n"]', ' ', m.group(0)) if m.group(0)[0] == '"'
                  else re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)


def candidates(version):
    """{kind: [(file, line number, text)]}"""
    out = collections.defaultdict(list)
    for f, path in source_files(version).items():
        if not f.upper().endswith('.C'):
            continue
        text = open(path, encoding='latin1').read()
        for i, (line, code) in enumerate(zip(text.splitlines(), code_only(text).splitlines()), 1):
            for k, pat in KINDS.items():
                if pat.search(line if k in ('noted', 'bare') else code):
                    out[k].append((f, i, line.strip()))
    syms = Symbols(symbols_path(version)).names
    at = collections.defaultdict(list)
    for n, w in syms.items():
        for e, a in w.items():
            at[(e, a)].append(n)
    for (e, a), ns in sorted(at.items()):
        if len(ns) > 1:
            out['alias'].append(('symbols.json', 0, f'{e} {a}: ' + ', '.join(ns)))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--version', default=VERSION)
    ap.add_argument('--list', metavar='KIND', choices=list(KINDS) + ['alias'])
    a = ap.parse_args()
    found = candidates(a.version)
    if a.list:
        for f, i, text in found[a.list]:
            print(f'{f}:{i}: {text[:150]}')
        return
    kinds = list(KINDS) + ['alias']
    print('  '.join(f'{k} {len(found[k])}' for k in kinds))
    files = sorted({f for k in kinds for f, _i, _t in found[k]})
    print(f'{"file":14}' + ''.join(f'{k:>9}' for k in kinds))
    for f in files:
        print(f'{f:14}' + ''.join(f'{sum(x[0] == f for x in found[k]):>9}' for k in kinds))


if __name__ == '__main__':
    main()
