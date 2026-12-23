"""A version's matches.json and symbols.json, and where its source files lie, for the tools.

A version directory holds its source in a tree (project.json's `source`, src/): the headers at its
top, each .C and .ASM file in the folder of the executables that build it, engine/ for several,
else the one's name in lower case (magic/ for MAGIC.EXE), or in a subfolder of that folder at
any depth. Source file names are unique in a version, so
the tools name a file by its bare name and find it with version_path(); a task directory's src/
holds the same files flat.

symbols.json gives each name its address in each executable that holds it (AGENTS.md: Names):

    {"FUN_02CC8": {"WIZARDS.EXE": "0x2CC8", "MAGIC.EXE": "0x2A31"},
     "g_206C": {"WIZARDS.EXE": "ds:0x206C"}, ...}

code by file offset, data by DS offset; a C name's leading underscore is not part of it.
matches.json gives the build options and, per executable, the files that build into it with
their matched routines by name, each at the address symbols.json gives it there:

    {"bcc": "-mm -d -a -Y", "tasm": "/ml",
     "WIZARDS.EXE": {"S068C0.C": ["main", "FUN_06CCF", ...], ...}, "MAGIC.EXE": {}, ...}
"""
import json
import os
import re


def _project():
    """The project's project.json: beside this file (a task directory), else at the repository's
    root, two folders up."""
    here = os.path.dirname(os.path.abspath(__file__))
    for d in (here, os.path.dirname(os.path.dirname(here))):
        path = os.path.join(d, 'project.json')
        if os.path.exists(path):
            return d, json.load(open(path, encoding='utf-8'))
    raise SystemExit('no project.json beside version_dos.py or at the repository\'s root')


ROOT, PROJECT = _project()
EXES = tuple(PROJECT['executables'])                # each alike: the tools prefer none
PREFIX = {e: x['prefix'] for e, x in PROJECT['executables'].items()}   # its names' and files' letter
VERSION = os.path.join(ROOT, PROJECT['version'])    # the version directory the tools default to
HEADER = PROJECT['headers']['declarations']         # every file includes it
TYPES = PROJECT['headers']['types']                 # the record layouts, which HEADER includes first
ENV = PROJECT['env_prefix']                         # of the environment variables the tools read
if any(not re.fullmatch('[G-Z]', p) for p in PREFIX.values()) or len(set(PREFIX.values())) < len(PREFIX):
    raise SystemExit("project.json: each executable's prefix is its own letter from G to Z")
EXE_OF = {p: e for e, p in PREFIX.items()}           # the executable a prefix letter names
# In a regex: a placeholder's letter. A name may lack one (an older version's names), and a
# placeholder may be named by any executable that holds what it names (AGENTS.md: Names).
NAME_PREFIX = '(?:' + '|'.join(re.escape(p) for p in PREFIX.values()) + ')?'
FILE_PREFIX = '(?:' + '|'.join(re.escape(p) for p in PREFIX.values()) + ')'
WIDTH = 100
SOURCE_DIR = PROJECT['source']['dir']               # a version's source tree, in its directory
SHARED_DIR = PROJECT['source']['shared']            # its folder of files built into several exes
SOURCES = ('.c', '.h', '.asm', '.inc')
UNITS = ('.c', '.asm')                              # those that compile; the rest are headers


def source_root(d):
    """The top of version directory d's source tree: d/SOURCE_DIR, else d itself, a flat copy
    of the source such as a task directory's src/."""
    root = os.path.join(d, SOURCE_DIR)
    return root if os.path.isdir(root) else d


def folder(exes):
    """The folder of a source tree that holds a .C or .ASM file built into exes."""
    return SHARED_DIR if len(exes) > 1 else os.path.splitext(exes[0])[0].lower()


def _folders():
    return [''] + [SHARED_DIR] + [folder([e]) for e in EXES]


def source_files(d):
    """{name: path} of every source file (SOURCES) of version directory d, by name: at the top of
    its source tree and anywhere below its program folders (_folders)."""
    root = source_root(d)
    out, seen = {}, set()
    def walk(here, deep):
        for f in sorted(os.listdir(here)) if os.path.isdir(here) else []:
            path = os.path.join(here, f)
            if deep and os.path.isdir(path):
                walk(path, deep)
            elif f.lower().endswith(SOURCES) and os.path.isfile(path):
                if f.upper() in seen:
                    raise SystemExit(f'{d}: two source files named {f}')
                seen.add(f.upper())
                out[f] = path
    walk(root, False)
    if root != d:
        for sub in _folders()[1:]:
            walk(os.path.join(root, sub), True)
    return dict(sorted(out.items()))


_found = {}                                         # {source root: {NAME: path}}, as last walked


def version_path(d, name, exe=None):
    """The path in version directory d of the file named name. A source file is where it is in
    d's source tree, or else where it goes: a header at the tree's top, a .C or .ASM file in the
    folder of the executables matches.json builds it into, else of exe. Any other file
    (matches.json, symbols.json, the documents) is at d's top."""
    if not name.lower().endswith(SOURCES):
        return os.path.join(d, name)
    root = source_root(d)
    if root == d:
        return os.path.join(d, name)
    have = _found.get(root, {})
    if not os.path.exists(have.get(name.upper(), '')):    # moved, added or not yet looked for
        have = _found[root] = {f.upper(): p for f, p in source_files(d).items()}
    if name.upper() in have:
        return have[name.upper()]
    if not name.lower().endswith(UNITS):
        return os.path.join(root, name)
    exes = [e for e in EXES if name in Manifest(d).files(e)] or ([exe_name(exe)] if exe else [])
    if not exes:
        raise SystemExit(f'{name}: matches.json lists it for no executable, and none was given')
    return os.path.join(root, folder(exes), name)


def misplaced(d):
    """[(path, where it goes)] of the .C and .ASM files of version directory d that are not in
    the folder of the executables matches.json builds them into, or below it."""
    root = source_root(d)
    if root == d:
        return []
    man = Manifest(d)
    out = []
    for f, path in source_files(d).items():
        exes = [e for e in EXES if f in man.files(e)]
        if f.lower().endswith(UNITS) and exes:
            home = os.path.normcase(os.path.join(root, folder(exes)))
            if not os.path.normcase(path).startswith(home + os.sep):
                out.append((path, os.path.join(root, folder(exes), f)))
    return out


def place(d):
    """Move each misplaced() file of version directory d to its folder; returns the moves."""
    moves = misplaced(d)
    for path, want in moves:
        os.makedirs(os.path.dirname(want), exist_ok=True)
        os.replace(path, want)
    return moves


def exe_name(path):
    """The executable a path names, as matches.json and symbols.json key it."""
    name = os.path.basename(path).upper()
    if name not in EXES:
        raise SystemExit(f'{path}: not one of the executables ({", ".join(EXES)})')
    return name


def fun_name(exe, at):
    return f'FUN_{PREFIX[exe]}{at:05X}'


def data_name(exe, off):
    return f'g_{PREFIX[exe]}{off:04X}'


def file_stem(exe, base):
    """The source file named for the segment at file offset base of exe, without extension."""
    return f'{PREFIX[exe]}{base:05X}'


def _parse(addr):
    return ('ds', int(addr[3:], 0)) if addr.startswith('ds:') else ('code', int(addr, 0))


def _format(kind, value):
    return f'ds:0x{value:X}' if kind == 'ds' else f'0x{value:X}'


class Symbols:
    def __init__(self, path=None):
        self.path = path
        self.names = json.load(open(path, encoding='utf-8')) if path and os.path.exists(path) else {}

    def of(self, exe):
        """{(kind, address): name} for exe; kind is 'code' (file offset) or 'ds'."""
        return {_parse(w[exe]): n for n, w in self.names.items() if exe in w}

    def address(self, name, exe):
        w = self.names.get(name, {}).get(exe)
        return _parse(w) if w else None

    def set(self, name, exe, kind, value):
        """Give name its address in exe, taking that address from any other name there."""
        for other in [n for n, w in self.names.items() if w.get(exe) == _format(kind, value)]:
            if other != name:
                del self.names[other][exe]
                if not self.names[other]:
                    del self.names[other]
        self.names.setdefault(name, {})[exe] = _format(kind, value)

    def text(self):
        def key(item):
            w = item[1]
            exe = next(e for e in EXES if e in w)
            kind, value = _parse(w[exe])
            return EXES.index(exe), kind == 'ds', value
        rows = [f'  {json.dumps(n)}: {{' + ', '.join(f'"{e}": "{w[e]}"' for e in EXES if e in w) + '}'
                for n, w in sorted(self.names.items(), key=key)]
        return '{\n' + ',\n'.join(rows) + '\n}\n'

    def save(self, path=None):
        open(path or self.path, 'w', encoding='utf-8', newline='\n').write(self.text())


class Manifest:
    def __init__(self, d, data=None):
        """The matches.json of directory d, or data in its place (saved there by save())."""
        self.dir = d
        self.data = data if data is not None else \
            json.load(open(os.path.join(d, 'matches.json'), encoding='utf-8'))
        for exe in EXES:
            self.data.setdefault(exe, {})

    @property
    def bcc(self):
        return self.data['bcc']

    @property
    def tasm(self):
        return self.data.get('tasm')

    def exes(self):
        """The executables any file builds into."""
        return [e for e in EXES if self.data[e]]

    def files(self, exe):
        return list(self.data[exe])

    def names(self, exe, file=None):
        return [n for f, ns in self.data[exe].items() if file in (None, f) for n in ns]

    def routines(self, exe, symbols):
        """[{'file', 'routine' (the C public), 'target' ("0x...")}] of exe, by address."""
        out = []
        for f, ns in self.data[exe].items():
            for n in ns:
                a = symbols.address(n, exe)
                if a is None or a[0] != 'code':
                    raise SystemExit(f'matches.json: {n} ({f}) has no code address in {exe} in symbols.json')
                out.append({'file': f, 'routine': '_' + n, 'target': f'0x{a[1]:X}'})
        return sorted(out, key=lambda r: int(r['target'], 0))

    def file_segments(self, exe, symbols, spans):
        """{file: its segment's start} of the files matches.json lists for exe, by the segment
        (spans: {start: (start, end, ...)}) their matched routines lie in, in the order of their
        first routines: a file is found by its routines, not by its name, which a file named for
        what it holds does not give. A segment may hold several files."""
        out = {}
        for r in self.routines(exe, symbols):
            at = int(r['target'], 0)
            base = next((b for b, (s, e, *_x) in spans.items() if s <= at < e), None)
            if base is not None:
                out.setdefault(r['file'], base)
        return out

    def add(self, exe, file, name, symbols):
        """List name as a matched routine of file in exe, in address order."""
        ns = self.data[exe].setdefault(file, [])
        if name not in ns:
            ns.append(name)
        ns.sort(key=lambda n: symbols.address(n, exe)[1])

    def text(self):
        lines = ['{'] + [f'  {json.dumps(k)}: {json.dumps(v)},' for k, v in self.data.items()
                         if k not in EXES]
        for i, exe in enumerate(EXES):
            end = ',' if i < len(EXES) - 1 else ''
            files = self.data[exe]
            if not files:
                lines.append(f'  "{exe}": {{}}{end}')
                continue
            lines.append(f'  "{exe}": {{')
            for j, (f, ns) in enumerate(sorted(files.items())):
                row, rows = f'    "{f}": [', []
                for k, n in enumerate(ns):
                    item = json.dumps(n) + (', ' if k < len(ns) - 1 else '')
                    if len(row) + len(item.rstrip()) > WIDTH:
                        rows.append(row.rstrip())
                        row = '      '
                    row += item
                rows.append(row + ']' + (',' if j < len(files) - 1 else ''))
                lines += rows
            lines.append('  }' + end)
        return '\n'.join(lines) + '\n}\n'

    def save(self, d=None):
        open(os.path.join(d or self.dir, 'matches.json'), 'w', encoding='utf-8',
             newline='\n').write(self.text())
