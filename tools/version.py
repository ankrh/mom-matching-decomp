"""Where a version's source files lie, its build as the MAKEFILE and link files give it, and its
symbols.json, for the tools.

A version directory (the repository's root, project.json's `root`) holds its source in a tree
(project.json's `source`, src/): the headers, the MAKEFILE and each executable's link response
file (WIZARDS.LNK) at its top, each .C and .ASM file in the folder of the executables that build
it, engine/ for several, else the one's name in lower case (magic/ for MAGIC.EXE), or in a
subfolder of that folder at any depth. Source file names are unique in a version, so the tools
name a file by its bare name and find it with version_path(); a task directory's src/ holds the
same files flat.

symbols.json gives each name its address in each executable that holds it (AGENTS.md: Names):

    {"FUN_02CC8": {"WIZARDS.EXE": "0x2CC8", "MAGIC.EXE": "0x2A31"},
     "g_206C": {"WIZARDS.EXE": "ds:0x206C"}, ...}

code by file offset, data by DS offset; a C name's leading underscore is not part of it. It lies
beside project.json in tools/, and at the top of a task directory's flat copy.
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
    raise SystemExit('no project.json beside version.py or at the repository\'s root')


ROOT, PROJECT = _project()
EXES = tuple(PROJECT['executables'])                # each alike: the tools prefer none
PREFIX = {e: x['prefix'] for e, x in PROJECT['executables'].items()}   # its names' and files' letter
VERSION = os.path.normpath(os.path.join(ROOT, PROJECT.get('root', '.')))  # the version directory
NAME = PROJECT['version']                           # the version's name, such as mom131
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
SOURCES = ('.c', '.h', '.asm', '.inc', '.mac')
UNITS = ('.c', '.asm')                              # those that compile; the rest are headers


def symbols_path(d):
    """The symbols.json of version directory d: tools/'s for the version, else d's own."""
    if os.path.normcase(os.path.abspath(d)) == os.path.normcase(VERSION):
        return os.path.join(ROOT, 'symbols.json')
    return os.path.join(d, 'symbols.json')


def build_files(d):
    """{name: path} of version directory d's MAKEFILE and link response files."""
    root = source_root(d)
    return {f: os.path.join(root, f) for f in sorted(os.listdir(root))
            if f.upper() == 'MAKEFILE' or f.upper().endswith('.LNK')}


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
    folder of the executables whose link files name it, else of exe. symbols.json is
    symbols_path()'s, the MAKEFILE and link files are at the tree's top, and any other file
    (the documents) is at d's top."""
    if name == 'symbols.json':
        return symbols_path(d)
    if name.upper() == 'MAKEFILE' or name.upper().endswith('.LNK'):
        return os.path.join(source_root(d), name)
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
        raise SystemExit(f'{name}: no link file names it, and no executable was given')
    return os.path.join(root, folder(exes), name)


def misplaced(d):
    """[(path, where it goes)] of the .C and .ASM files of version directory d that are not in
    the folder of the executables whose link files name them, or below it."""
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


def make_problems(d):
    """[problem] of version directory d's MAKEFILE against its source and link files: each .C and
    .ASM file needs the rule `STEM.OBJ: its path`, and each executable's <STEM>_OBJS the objects
    its link file names, in its order."""
    root = source_root(d)
    if root == d:
        return []
    make = open(os.path.join(root, 'MAKEFILE'), encoding='latin1').read().replace('\r', '')
    make = re.sub(r'\\\n', ' ', make)
    out = []
    rules = dict(re.findall(r'^(\w+)\.OBJ:\s*(\S+)', make, re.M | re.I))
    rules = {k.upper(): v for k, v in rules.items()}
    for f, path in source_files(d).items():
        if f.lower().endswith(UNITS):
            want = os.path.relpath(path, root).replace(os.sep, '\\')
            got = rules.pop(os.path.splitext(f)[0].upper(), None)
            if got is None or got.upper() != want.upper():
                out.append(f'{f}: the MAKEFILE builds it from {got}, not {want}' if got else
                           f'{f}: the MAKEFILE has no rule for it')
    out += [f'{s}.OBJ: the MAKEFILE builds it from {p}, which is no source file' for s, p in rules.items()]
    man = Manifest(d)
    for e in EXES:
        stem = os.path.splitext(e)[0]
        m = re.search(r'^' + stem + r'_OBJS\s*=(.*)$', make, re.M | re.I)
        objs = [o.upper() for o in (m.group(1).split() if m else [])]
        want = [os.path.splitext(f)[0].upper() + '.OBJ' for f in man.files(e)]
        if man.files(e) and objs != want:
            out.append(f'{stem}_OBJS: not the objects {stem}.LNK links, in its order')
    return out


def place(d):
    """Move each misplaced() file of version directory d to its folder; returns the moves."""
    moves = misplaced(d)
    for path, want in moves:
        os.makedirs(os.path.dirname(want), exist_ok=True)
        os.replace(path, want)
    return moves


def exe_name(path):
    """The executable a path names, as project.json and symbols.json key it."""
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
    """A version's build, as its source tree gives it: the MAKEFILE's compiler and assembler
    options, each executable's object files in its link response file (WIZARDS.LNK and so on),
    and each source file's routines, which are those it defines that symbols.json gives a code
    address in the executable, in address order."""

    def __init__(self, d):
        self.dir = d
        root = source_root(d)
        make = open(os.path.join(root, 'MAKEFILE'), encoding='latin1').read().replace('\r', '')
        self.macros = dict(re.findall(r'^(\w+)\s*=[ \t]*(.*?)[ \t]*$', make, re.M))
        self.bcc, self.tasm = self.macro('CFLAGS'), self.macro('AFLAGS') or None
        # {file: the options its own rule gives after $(AS), before those of every assembly file}
        self.own = {os.path.basename(p.replace('\\', '/')).upper(): o.strip() for p, o in
                    re.findall(r'^\w+\.OBJ:[ \t]*(\S+\.ASM)\n\t\$\(AS\)((?: +/\S+)+) ', make, re.M | re.I)}
        self.dates = {}                         # {exe: (month, day, year)} its link sets DOS's date to
        for e in EXES:
            m = re.search(r'^' + re.escape(e) + r':[^\n]*\n((?:\t[^\n]*\n)*)', make + '\n', re.M | re.I)
            date = m and re.search(r'^\tdate (\d+)/(\d+)/(\d+)', m.group(1), re.M | re.I)
            if date:
                self.dates[e] = tuple(int(x) for x in date.groups())
        units = {os.path.splitext(f)[0].upper(): f for f in source_files(d) if f.lower().endswith(UNITS)}
        self._files = {}
        for exe in EXES:
            path = self.link_file(exe)
            text = open(path, encoding='latin1').read() if os.path.exists(path) else ''
            objs = re.findall(r'^\s*(?:\S*\\)?(\w+)\.OBJ\b', text.split('\n\n')[0], re.M | re.I)
            self._files[exe] = [units[o.upper()] for o in objs if o.upper() in units]
        self._syms, self._defs = None, {}

    def macro(self, name, **given):
        """The MAKEFILE's macro name, its $(X) expanded, given's values taking the place of its own."""
        value = given[name] if name in given else self.macros.get(name, '')
        return re.sub(r'\$\((\w+)\)', lambda m: self.macro(m.group(1), **given), value)

    def options(self):
        """The compiler's and assembler's options, as match.py's builds take them."""
        return {'bcc': self.bcc, 'tasm': self.tasm, 'tasm_own': self.own}

    def link_file(self, exe):
        """The path of exe's link response file."""
        return os.path.join(source_root(self.dir), os.path.splitext(exe)[0] + '.LNK')

    def symbols(self):
        if self._syms is None:
            self._syms = Symbols(symbols_path(self.dir))
        return self._syms

    def exes(self):
        """The executables any file builds into."""
        return [e for e in EXES if self._files[e]]

    def files(self, exe):
        """The source files that build into exe, in link order."""
        return list(self._files[exe])

    def defined(self, file):
        """The routines a source file defines, by name, in the order it defines them."""
        if file not in self._defs:
            text = open(version_path(self.dir, file), encoding='latin1').read()
            if file.lower().endswith('.asm'):
                # a PROC, or a code LABEL; a PROC holding a code label is left out, its code
                # past the label being the label's (verify checks the rest as its file's gaps)
                names, proc = [], None
                for m in re.finditer(r'^_?(\w+)\s+(PROC|LABEL\s+(?:NEAR|FAR)|ENDP)\b', text, re.M | re.I):
                    kind = m.group(2).upper()
                    if kind == 'PROC':
                        proc = m.group(1)
                        names.append(proc)
                    elif kind == 'ENDP':
                        proc = None
                    else:
                        if proc in names:
                            names.remove(proc)
                        names.append(m.group(1))
            else:
                text = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)
                names = []
                for m in re.finditer(r'^[A-Za-z_][^;{}()#=\n]*?\b(\w+)\s*\(', text, re.M):
                    depth, i = 1, m.end()
                    while depth and i < len(text):
                        depth += {'(': 1, ')': -1}.get(text[i], 0)
                        i += 1
                    rest = text[i:].lstrip()
                    if rest.startswith('{'):
                        names.append(m.group(1))
            self._defs[file] = names
        return self._defs[file]

    def names(self, exe, file=None):
        """The routines of file (else of every file) built into exe, in address order."""
        syms, out = self.symbols(), []
        for f in ([file] if file else self._files[exe]):
            if f not in self._files[exe]:
                continue
            at = [(syms.address(n, exe), n) for n in self.defined(f)]
            out += [n for a, n in sorted((a, n) for a, n in at if a and a[0] == 'code')]
        return out

    def routines(self, exe, symbols=None):
        """[{'file', 'routine' (the C public), 'target' ("0x...")}] of exe, by address."""
        syms = symbols or self.symbols()
        out = [{'file': f, 'routine': '_' + n, 'target': f'0x{syms.address(n, exe)[1]:X}'}
               for f in self._files[exe] for n in self.names(exe, f)]
        return sorted(out, key=lambda r: int(r['target'], 0))

    def file_segments(self, exe, symbols, spans):
        """{file: its segment's start} of the files that build into exe, by the segment (spans:
        {start: (start, end, ...)}) their routines lie in, in the order of their first routines: a
        file is found by its routines, not by its name. A segment may hold several files."""
        out = {}
        for r in self.routines(exe, symbols):
            at = int(r['target'], 0)
            base = next((b for b, (s, e, *_x) in spans.items() if s <= at < e), None)
            if base is not None:
                out.setdefault(r['file'], base)
        return out
