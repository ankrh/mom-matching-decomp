"""Instrument: counts the placeholder names (AGENTS.md: Names) left in a version, in all and in each
source file; read by the user and by agents tracking the naming passes.

    placeholders.py [--version DIR] [--all]     --all lists files with none left too

The version's counts: routines and globals in symbols.json, record types and their fields in the
types header. A file's: the distinct placeholder names it uses, routines (FUN_), globals (g_),
record types (s_) and field names (f_, whatever their records), and whether its own name is a
segment's placeholder name.
"""
import argparse
import os
import re
import sys

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from version import (symbols_path, FILE_PREFIX, NAME_PREFIX, TYPES, VERSION, Symbols, source_files,  # noqa: E402
                         version_path)

KINDS = {'routines': re.compile(r'(?<!\w)FUN_' + NAME_PREFIX + r'[0-9A-F]{5}(?!\w)'),
         'globals': re.compile(r'(?<!\w)g_' + NAME_PREFIX + r'[0-9A-F]{4}(?!\w)'),
         'types': re.compile(r'(?<!\w)s_' + NAME_PREFIX + r'[0-9A-F]{4}(?!\w)'),
         'fields': re.compile(r'(?<!\w)f_[0-9A-F]+(?!\w)')}
FILE = re.compile(FILE_PREFIX + r'[0-9A-F]{5}\.(?:C|ASM)$', re.I)


def fields(types_h):
    """[(struct, field)] of the types header's placeholder field names."""
    out = []
    for m in re.finditer(r'\bstruct\s+(\w+)\s*\{', types_h):
        depth, i = 0, m.end() - 1
        while True:
            depth += types_h[i] == '{'
            depth -= types_h[i] == '}'
            if not depth:
                break
            i += 1
        body = re.sub(r'/\*.*?\*/', ' ', types_h[m.end():i], flags=re.S)
        out += [(m.group(1), f) for f in dict.fromkeys(KINDS['fields'].findall(body))]
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--version', default=VERSION)
    ap.add_argument('--all', action='store_true')
    a = ap.parse_args()
    names = Symbols(symbols_path(a.version)).names
    code = [n for n, w in names.items() if not any(v.startswith('ds:') for v in w.values())]
    data = [n for n in names if n not in code]
    types_h = open(version_path(a.version, TYPES), encoding='latin1').read()
    tags = re.findall(r'\bstruct\s+(\w+)\s*\{', types_h)
    fs = fields(types_h)
    srcs = [f for f in source_files(a.version) if f.upper().endswith(('.C', '.ASM', '.H'))]
    print(f'routines {sum(bool(KINDS["routines"].fullmatch(n)) for n in code)} of {len(code)}, '
          f'globals {sum(bool(KINDS["globals"].fullmatch(n)) for n in data)} of {len(data)}, '
          f'types {sum(bool(KINDS["types"].fullmatch(n)) for n in tags)} of {len(tags)}, '
          f'fields {len(fs)}, '
          f'files {sum(bool(FILE.match(f)) for f in srcs)} of {len(srcs)} still have placeholder names')
    print(f'{"file":14}' + ''.join(f'{k:>10}' for k in KINDS))
    for f in srcs:
        text = re.sub(r'/\*.*?\*/', ' ', open(version_path(a.version, f), encoding='latin1').read(),
                      flags=re.S)
        counts = [len(set(p.findall(text))) for p in KINDS.values()]
        if a.all or any(counts) or FILE.match(f):
            print(f'{f + (" *" if FILE.match(f) else ""):14}' + ''.join(f'{c:>10}' for c in counts))
    print('* the file\'s own name is a placeholder')


if __name__ == '__main__':
    main()
