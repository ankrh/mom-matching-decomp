"""Gives a version's data to the source files that own it.

    datagen_dos.py plan|try|apply|name [FILE...] [--bss] [--version DIR] [--exe EXE]

plan builds the version as `match_dos.py verify` does, maps DGROUP as data_dos.py does, and
gives each run of initialized data that no file yet accounts for to the files that own it: of
the files no other executable builds, those from the run's neighbour before to its neighbour
after in the link order, each taking the globals it references, in link order; a run nothing
references goes to the file whose data starts where it ends, as its first variables (the file
before ends with its string literals), else to the file whose data ends where it starts. The link order
is the one the files' data shows: of the files matches.json lists for the executable, by the
address of their code there, the first resident file (WIZARDS.EXE's S068C0), the overlaid files,
then the other resident files.

try writes each owning C file's data (or each FILE's) in memory, compiles it and checks it
against the executable; apply also writes the files that match, with MOM.H and symbols.json.
Borland C++ 3.1 (-d) puts a file's initialized variables in definition order, then its string
literals in the order it meets them, a literal that is the tail of one before it sharing that
one's bytes. So a file's data is its variables, then a tail of strings: the strings its code
names through a global only it names become literals there (the global goes), those its tables
point to become literals in the tables' initializers, each table defined where the compiler
meets its strings in the executable's order; the rest become definitions with initializers
from the executable's bytes, typed as MOM.H declares them, and bytes no global names get one.
An assembly file's data is written as it lies, a
PUBLIC label for each named global.

With --bss the same is done for the uninitialized data, which no file had defined: it is given
to the files in link order between the files whose data lies around it, each taking the globals
it references, and each file defines its part. Borland lays a file's uninitialized data out in
the reverse of the order its names first appear in, which is MOM.H's order, so MOM.H declares
every executable's in a section of its own, at its end: each file's in descending address order
in every executable that holds it, and otherwise in the order MOM.H had. Where no one order does
that, a file on the conflict that one executable builds declares runs of its globals first, each
from a header of its own (H<offset>.H) that MOM.H includes where the order puts the run (bss_order);
apply writes only when every file matches.
"""
import argparse
import heapq
import io
import os
import re
import sys
from contextlib import redirect_stdout

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
import link_dos  # noqa: E402
from data_dos import account, publics  # noqa: E402
from layout_dos import LEADING, segment_spans  # noqa: E402
from version_dos import Manifest, Symbols, data_name  # noqa: E402
from match_dos import (Obj, check_tree, compile_candidate, data_problems, game_exe,  # noqa: E402
                       scratch)

GLOBAL = re.compile(r'g_[MI]?([0-9A-F]{4})')


# Types, as MOM.H declares them: ('int', size, signed), ('ptr', size, target text),
# ('struct', name), ('array', element type, count or None).
BASE_SIZE = {'char': 1, 'int': 2, 'short': 2, 'long': 4, 'unsigned': 2, 'void': 1}


def split_top(s, sep):
    """s split at each sep outside brackets."""
    out, depth, cur = [], 0, ''
    for c in s:
        depth += c in '([{'
        depth -= c in ')]}'
        if c == sep and not depth:
            out.append(cur)
            cur = ''
        else:
            cur += c
    return out + [cur]


def base_type(base):
    words = base.replace('far', ' ').split()
    if words[0] == 'struct':
        return ('struct', words[1])
    size = BASE_SIZE[[w for w in words if w in BASE_SIZE][-1]]
    return ('int', size, 'unsigned' not in words)


def declarator_type(base, decl):
    """(name, type) of one declarator over base type text."""
    m = re.search(r'\b([A-Za-z_]\w*)\s*((?:\[[^\]]*\])*)', decl.replace('far', '   '))
    name, dims = m.group(1), re.findall(r'\[([^\]]*)\]', m.group(2))
    head = decl[:m.start()]
    far = 'far' in head or base.rstrip().endswith('far')
    if '*' in head or '(' in decl[m.end():]:
        t = ('ptr', 4 if far else 2, base.strip())
    else:
        t = base_type(base)
    for d in reversed(dims):
        t = ('array', t, dim(d) if d.strip() else None)
    return name, t


def dim(text):
    """An array dimension's value: a constant expression of numbers."""
    if not re.fullmatch(r'[0-9A-Fa-fxX+\-*/() ]+', text):
        raise ValueError(f'array dimension {text!r}')
    return int(eval(re.sub(r'\b(0[xX][0-9A-Fa-f]+|\d+)\b', lambda m: str(int(m.group(1), 0)),
                         text).replace('/', '//')))


def declarations(text, texts=None):
    """{name: type} of the declarations in text (`extern` ones, or a struct's fields); texts, if
    given, gets {name: (base type text, declarator text)}."""
    out = {}
    text = re.sub(r'^\s*#.*?(?<!\\)$', ' ', re.sub(r'/\*.*?\*/', ' ', text, flags=re.S),
                  flags=re.M | re.S)
    for stmt in split_top(text, ';'):
        stmt = stmt.strip()
        if stmt.startswith('extern '):
            stmt = stmt[7:]
        m = re.match(r'((?:(?:unsigned|signed|const|far)\s+)*(?:struct\s+\w+|char|int|long|short|'
                     r'unsigned|void)(?:\s+int)*)\s*(.*)$', stmt, re.S)
        if not m or not m.group(2):
            continue
        for d in split_top(m.group(2), ','):
            if d.strip():
                n, t = declarator_type(m.group(1), d)
                out[n] = t
                if texts is not None:
                    texts[n] = (m.group(1).strip(), d.strip())
    return out


def structs(mom_h):
    """{struct name: [(field, type)]}."""
    return {m.group(1): list(declarations(m.group(2)).items())
            for m in re.finditer(r'^struct\s+(\w+)\s*\{(.*?)\};', mom_h, re.M | re.S)}


def size_of(t, layout):
    if t[0] == 'int':
        return t[1]
    if t[0] == 'ptr':
        return t[1]
    if t[0] == 'struct':
        n = 0
        for _f, ft in layout[t[1]]:
            if word_aligned(ft, layout) and n % 2:
                n += 1
            n += size_of(ft, layout)
        return n + (n % 2 if any(word_aligned(ft, layout) for _f, ft in layout[t[1]]) else 0)
    return size_of(t[1], layout) * (t[2] or 0)


def word_aligned(t, layout):
    """Whether -a puts t at an even offset."""
    while t[0] == 'array':
        t = t[1]
    return t[0] != 'int' or t[1] > 1 if t[0] != 'struct' else \
        any(word_aligned(ft, layout) for _f, ft in layout[t[1]])


def survey(version, exe):
    """Build and map the version: (exe, objs, places, symbols, account())."""
    got = {}

    def after(e, objs, places, symbols):
        got.update(exe=e, objs=objs, places=places, symbols=symbols,
                   acc=account(e, objs, places, symbols))
    with redirect_stdout(io.StringIO()):
        check_tree(version, exe, segment_spans(exe), {}, after=after)
    return got


def link_order(exe, version):
    """The source files that build into exe (stems, such as S07550) in link order: by the address
    of their first routine there, the first resident file, then the overlaid ones, then the
    other resident ones."""
    res, ovl = link_dos.link_order(exe, version)
    return res[:1] + ovl + res[1:]


def references(objs, symbols):
    """{ds offset: set of stems whose objects reference the global symbols ({(kind, address):
    name}, the executable's) put there}."""
    at = {n: v for (k, v), n in symbols.items() if k == 'ds'}
    out = {}
    for name, obj in objs.items():
        for x in obj.exts[1:]:
            if x.startswith('_') and x[1:] in at:
                out.setdefault(at[x[1:]], set()).add(name[:-4])
    return out


def assign(items, cands):
    """Owners for items (ds offset, set of referencing stems), in address order, from cands (in
    link order): nondecreasing in link order, as many items as can be owned by a file that
    references them, then as few changes of owner as can be. [stem] per item."""
    k, m = len(items), len(cands)
    if not k:
        return []
    best = [[(-(cands[j] in items[0][1]), 0, None) for j in range(m)]]
    for i in range(1, k):
        row = []
        for j in range(m):
            gain = -(cands[j] in items[i][1])
            opts = [(best[-1][p][0] + gain, best[-1][p][1] + (p != j), p) for p in range(j + 1)]
            row.append(min(opts))
        best.append(row)
    j = min(range(m), key=lambda j: best[-1][j][:2])
    out = []
    for i in range(k - 1, -1, -1):
        out.append(cands[j])
        j = best[i][j][2]
    return out[::-1]


def assign_long(items, cands):
    """assign() for many items and candidates, in time linear in each; the owner changes only
    at an even address, where -a starts a file's segment."""
    m = len(cands)
    col = {c: j for j, c in enumerate(cands)}
    best, back = [], []
    for i, (_o, refs) in enumerate(items):
        gain = [0] * m
        for r in refs:
            if r in col:
                gain[col[r]] = -1
        if i == 0:
            row = [(gain[j], 0) for j in range(m)]
            back.append([None] * m)
        else:
            prev, row, ptr = best[-1], [], []
            run, at = None, None                # the best of prev[0..j-1], one change on
            for j in range(m):
                stay = prev[j]
                if run is not None and items[i][0] % 2 == 0 and (run[0], run[1] + 1) < stay:
                    row.append((run[0] + gain[j], run[1] + 1))
                    ptr.append(at)
                else:
                    row.append((stay[0] + gain[j], stay[1]))
                    ptr.append(j)
                if run is None or prev[j] < run:
                    run, at = prev[j], j
            back.append(ptr)
        best.append(row)
    j = min(range(m), key=lambda j: best[-1][j])
    out = []
    for i in range(len(items) - 1, -1, -1):
        out.append(cands[j])
        j = back[i][j] if i else j
    return out[::-1]


def plan_bss(got, order, own):
    """[(stem, lo, hi, [names])]: the uninitialized data no file defines, given to the files in
    link order from the file whose data lies before it to the one after it, of own (the files no
    other executable builds), each taking the globals it references; None as the stem where there
    is no such file."""
    acc, refs = got['acc'], references(got['objs'], got['symbols'])
    contrib = [c for c in acc['contrib'] if c[3] == '_BSS']
    rank = {s: i for i, s in enumerate(order)}
    out = []
    for lo, hi in acc['runs'](acc['init_end'], acc['bss_end']):
        inside = [(o, n) for o, n in acc['named'] if lo <= o < hi]
        if not inside or inside[0][0] > lo:
            inside.insert(0, (lo, None))
        before = [rank[c[2][:-4]] for c in contrib if c[1] <= lo and c[2][:-4] in rank]
        after = [rank[c[2][:-4]] for c in contrib if c[0] >= hi and c[2][:-4] in rank]
        cands = [s for s in order[(max(before) if before else 0):
                                  (min(after) + 1 if after else len(order))] if s in own]
        if not cands:
            out.append((None, lo, hi, [n for _o, n in inside if n]))
            continue
        items = [(o, refs.get(o, set())) for o, _n in inside]
        owners = assign_long(items, cands)
        ends = [o for o, _n in inside[1:]] + [hi]
        for (o, n), e, w in zip(inside, ends, owners):
            if out and out[-1][0] == w and out[-1][2] == o:
                out[-1] = (w, out[-1][1], e, out[-1][3] + ([n] if n else []))
            else:
                out.append((w, o, e, [n] if n else []))
    return out


def plan(got, order, own):
    """[(stem, lo, hi, [names])]: each unaccounted run of initialized data given to its owners
    among own (the files no other executable builds), in address order; a run no candidate
    references goes to the file right after it, else to the file right before it, or None."""
    acc, refs = got['acc'], references(got['objs'], got['symbols'])
    contrib = acc['contrib']
    named = [(o, n) for o, n in acc['named'] if o < acc['init_end']]
    rank = {s: i for i, s in enumerate(order)}
    out = []
    for lo, hi in acc['runs'](0, acc['init_end']):
        before = [c[2][:-4] for c in contrib if c[1] <= lo and c[2][:-4] in rank]
        after = [c[2][:-4] for c in contrib if c[0] >= hi and c[2][:-4] in rank]
        a = rank[before[-1]] if before else -1
        b = rank[after[0]] if after else len(order)
        cands = [s for s in order[max(a, 0):b + 1] if s in own]
        inside = [(o, n) for o, n in named if lo <= o < hi]
        if not inside or inside[0][0] > lo:
            inside.insert(0, (lo, None))
        items = [(o, refs.get(o, set()) & set(cands)) for o, _n in inside]
        if not any(r for _o, r in items):         # unreferenced: the next file's variables
            nxt = after[0] if after and after[0] in own and [
                c[0] for c in contrib if c[2] == after[0] + '.OBJ' and c[3] == '_DATA'][0] in (
                    hi, hi + 1) else None
            if nxt is None and before and before[-1] in own and [
                    c[1] for c in contrib if c[2] == before[-1] + '.OBJ' and c[3] == '_DATA'][0] in (
                    lo, lo - 1):
                nxt = before[-1]
            out.append((nxt, lo, hi, [n for _o, n in inside if n]))
            continue
        owners = assign(items, cands)
        ends = [o for o, _n in inside[1:]] + [hi]
        for (o, n), e, w in zip(inside, ends, owners):
            if out and out[-1][0] == w and out[-1][2] == o:
                out[-1] = (w, out[-1][1], e, out[-1][3] + ([n] if n else []))
            else:
                out.append((w, o, e, [n] if n else []))
    return out


# ---------------------------------------------------------------------------------------------
# Writing a file's data


def c_string(bs):
    """A C string literal of bs (no NUL added)."""
    out = ''
    for i, b in enumerate(bs):
        c = chr(b)
        if c in '"\\':
            out += '\\' + c
        elif 32 <= b < 127 and not (c == '?' and i and bs[i - 1] == 0x3F):
            out += c
        else:
            out += '\\%03o' % b
    return '"' + out + '"'


class Version:
    """A version's header, names and sources, edited in memory."""

    def __init__(self, version, got):
        self.dir = version
        self.mom_h = flattened(version)
        self.pre = None
        self.syms = Symbols(os.path.join(version, 'symbols.json'))
        self.texts = {}
        self.types = {n: t for n, t in declarations(self.mom_h, self.texts).items()
                      if GLOBAL.fullmatch(n)}
        self.layout = structs(self.mom_h)
        self.got = got
        exe = got['exe']
        self.d = exe.d
        self.ds = exe.ds
        self.code = {a: n for (k, a), n in got['symbols'].items() if k == 'code'}
        self.src = {}
        self.drop, self.new, self.bss = set(), {}, []
        self.extents, self._targets = {}, None
        self._at = {n: a for (k, a), n in got['symbols'].items() if k == 'ds'}

    def addr(self, name):
        """A global's ds offset in the executable: symbols.json's, else its name's if it is named
        for this executable, else None."""
        if name in self._at:
            return self._at[name]
        m = GLOBAL.fullmatch(name)
        exe = self.got['exe'].name
        return int(m.group(1), 16) if m and name == data_name(exe, int(m.group(1), 16)) else None

    def file(self, stem):
        """stem's file name: its .C file, else its .ASM file."""
        c = stem + '.C'
        return c if os.path.exists(os.path.join(self.dir, c)) else stem + '.ASM'

    def source(self, stem):
        if stem not in self.src:
            self.src[stem] = open(os.path.join(self.dir, self.file(stem)), encoding='latin1',
                                  newline='').read()
        return self.src[stem]

    def byte(self, a, n=1, signed=False):
        return int.from_bytes(self.d[self.ds + a:self.ds + a + n], 'little', signed=signed)

    def owns(self, stem, at):
        """Whether ds:at lies in stem's data, as write_file() lays it out."""
        return any(lo <= at < hi for lo, hi in self.extents.get(stem, ()))

    def targets(self):
        """{ds offset: [ds offsets of the near pointers in named data pointing there]}."""
        if self._targets is None:
            named = sorted((a, n) for a, n in self.named().items() if n in self.types)
            ends = [a for a, _n in named[1:]] + [0x10000]
            self._targets = {}
            for (a, n), e in zip(named, ends):
                for f in pointer_fields(self, self.types[n], a, e):
                    self._targets.setdefault(self.byte(f, 2), []).append(f)
        return self._targets

    def named(self):
        return {a: n for (k, a), n in self.syms.of(self.got['exe'].name).items() if k == 'ds'}


class Unwritable(Exception):
    pass


def item_ends(items, hi):
    return [a for a, _n in items[1:]] + [hi]


def literal_name(v, name, stem, refs, a):
    """Whether global name, at ds:a, can become a string literal in stem's code: a char array
    only stem names, and not by its address or size."""
    t = v.types.get(name) if name else None
    if not t or t[0] != 'array' or t[1][:2] != ('int', 1) or refs.get(a, set()) - {stem}:
        return False
    z = v.d.find(b'\0', v.ds + a) - v.ds
    if any(not v.owns(stem, f) for x in range(a, z + 1) for f in v.targets().get(x, ())):
        return False                            # another file's data points into it
    return not re.search(r'(&\s*|sizeof\s*\(?\s*)\b' + name + r'\b', v.source(stem))


def pointer_fields(v, t, a, end):
    """The ds offsets of the near pointers in a global of type t at a (an array of unknown
    length running to end)."""
    if t[0] == 'ptr':
        return [a] if t[1] == 2 else []
    if t[0] == 'struct':
        out, o = [], 0
        for _f, ft in v.layout[t[1]]:
            if word_aligned(ft, v.layout) and o % 2:
                o += 1
            out += pointer_fields(v, ft, a + o, end)
            o += size_of(ft, v.layout)
        return out
    if t[0] == 'array':
        n = size_of(t[1], v.layout)
        count = t[2] if t[2] is not None else (end - a) // n
        return [f for k in range(count) for f in pointer_fields(v, t[1], a + k * n, end)]
    return []


def pointer_tables(v, items, lo, hi):
    """items with each table of near char pointers of unknown length ended at its first element
    that is no pointer to data, and the pointer tables in unnamed data given names: a pointer
    is 0, a name's address, or the start of a string, in the file's data (lo..hi) or in a
    named char array."""
    named = v.named()
    arrays = sorted((a, n) for a, n in named.items() if n in v.types
                    and v.types[n][0] == 'array' and v.types[n][1][:2] == ('int', 1))

    def string_start(w):
        return w and not v.d[v.ds + w - 1]

    def pointer(w, own_only=False):
        if own_only:
            return lo <= w < hi and string_start(w)
        if not w or w in named or lo <= w < hi and string_start(w):
            return True
        below = [a for a, _n in arrays if a <= w]
        return bool(below) and string_start(w)

    out = []
    for a, e, n in items:
        t = v.types.get(n) if n else None
        if t and t[0] == 'array' and t[2] is None and t[1][:2] == ('ptr', 2):
            k = 0
            while a + 2 * k + 2 <= e and pointer(v.byte(a + 2 * k, 2)):
                k += 1
            if 0 < k and a + 2 * k < e - 1:
                out.append((a, a + 2 * k, n))
                a, n = a + 2 * k, None
            else:
                out.append((a, e, n))
                continue
        if n is not None:
            out.append((a, e, n))
            continue
        x = a
        while x < e:                            # unnamed: find its pointer tables
            w = x + (x % 2)
            k = 0
            while w + 2 * k + 2 <= e and pointer(v.byte(w + 2 * k, 2), own_only=True):
                k += 1
            if k:
                if w > x:
                    out.append((x, w, None))
                m = data_name(v.got['exe'].name, w)
                v.new[m] = ('char', f'*{m}[]')
                v.types[m] = ('array', ('ptr', 2, 'char'), None)
                v.texts[m] = v.new[m]
                out.append((w, w + 2 * k, m))
                x = w + 2 * k
                continue
            nxt = next((y for y in range(w + 2, e - 1, 2)
                        if pointer(v.byte(y, 2), own_only=True)), e)
            out.append((x, nxt, None))
            x = nxt
    return out


def pool_start(v, items, lo, hi, block, stem, refs):
    """Where stem's string literals start: the longest tail of its data made of strings, each
    one a string its code names (a global only it names, which becomes a literal), one an
    initializer points to, or one of the literals it has; a name may point into a string (a
    merged tail). Returns (start, {ds offset of a name that becomes a literal: its name})."""
    named = {a: n for a, _e, n in items if n}
    targets = set()
    for a, e, n in items:
        t = v.types.get(n) if n else None
        if t:
            targets |= {v.byte(f, 2) for f in pointer_fields(v, t, a, e)}
    have = literals(v.source(stem))
    own = {s for s in (range(block[2], block[1]) if block else ())
           if (s == block[2] or v.d[v.ds + s - 1] == 0)
           and bytes(v.d[v.ds + s:v.d.find(b'\0', v.ds + s)]) in have}
    x = hi - 1 if hi % 2 == 0 and v.d[v.ds + hi - 1] == 0 and v.d[v.ds + hi - 2] == 0 else hi
    if x == hi - 1 and x in own:
        x = hi
    lits = {}
    spans = [(a, a + size_of(v.types[n], v.layout), n) for a, e, n in items      # fixed sizes
             if n in v.types and not (v.types[n][0] == 'array' and v.types[n][2] is None)]
    while x > lo:
        if v.d[v.ds + x - 1] != 0:
            break
        first = max(v.d.rfind(b'\0', v.ds + lo, v.ds + x - 1) + 1 - v.ds, lo)
        s = next((s for s in range(first, x) if s in own or s in targets and s not in named
                  or s in named and literal_name(v, named[s], stem, refs, s)), None)
        if s is None or any(a < s < e and not literal_name(v, n, stem, refs, a)
                            for a, e, n in spans):
            break
        names = {a: n for a, n in named.items() if s <= a < x}
        if any(not literal_name(v, n, stem, refs, a) for a, n in names.items()):
            break
        lits.update(names)
        x = s
        if not v.d[v.ds + s] and s not in own:
            break                               # "" is a string of its own only first
    if x == hi - 1:                             # no strings: the last byte was no pad
        x = hi
    if block and any(block[0] <= s < x for s in own):
        raise Unwritable(f'variables among its strings, at or below ds:0x{x - 1:04X}')
    return x, lits


def initializer(v, t, a, size, pool, stem):
    """C initializer text for type t at ds:a filling size bytes."""
    if t[0] == 'int':
        val = v.byte(a, t[1], signed=t[2])
        return str(val) if -256 < val < 256 else ('-' if val < 0 else '') + f'0x{abs(val):X}'
    if t[0] == 'ptr':
        off = v.byte(a, 2)
        if t[1] == 4:
            seg_reloc = v.ds + a + 2 in v.got['exe'].relocs
            seg = v.byte(a + 2, 2)
            if not seg_reloc:
                return f'(void far *)0x{seg:04X}{off:04X}L' if seg or off else '0'
            if seg * 16 == v.ds - v.got['exe'].ov.hdr:
                return '(void far *)' + near_ref(v, off, pool, stem)
            target = v.got['exe'].ov.hdr + seg * 16 + off
            if target in v.code:
                return v.code[target]
            raise Unwritable(f'far pointer at ds:0x{a:04X} to 0x{target:X}, no routine there')
        if not off:
            return '0'
        return near_ref(v, off, pool, stem, t[2])
    if t[0] == 'struct':
        parts, o = [], 0
        for _f, ft in v.layout[t[1]]:
            if word_aligned(ft, v.layout) and o % 2:
                o += 1
            n = size_of(ft, v.layout)
            parts.append(initializer(v, ft, a + o, n, pool, stem))
            o += n
        return '{' + ', '.join(parts) + '}'
    et = t[1]
    n = size_of(et, v.layout)
    count = t[2] if t[2] is not None else size // n
    body = v.d[v.ds + a:v.ds + a + count]
    if et[:2] == ('int', 1) and count > 1 and sum(32 <= b < 127 for b in body) * 2 >= count:
        return c_string(body[:-1] if body[-1] == 0 else body)   # text, NULs and all
    return '{' + ', '.join(initializer(v, et, a + k * n, n, pool, stem)
                           for k in range(count)) + '}'


def near_ref(v, off, pool, stem, base='char'):
    """C text for a near pointer to ds:off: a string literal in stem's pool, a named global, or
    a place within one."""
    cast = f'({base} *)' if base not in ('char', 'char far') else ''
    if pool[0] <= off < pool[1]:
        z = v.d.find(b'\0', v.ds + off) - v.ds
        return cast + c_string(v.d[v.ds + off:v.ds + z])
    named = v.named()
    if off in named and named[off] in v.types:
        n = named[off]
        ref = n if v.types[n][0] == 'array' else '&' + n
        return (f'({base} *)' if cast or v.types[n][0] != 'array' else '') + ref
    below = [a for a in named if a < off and named[a] in v.types]
    if below:
        a = max(below)
        n = named[a]
        if off - a < max(size_of(v.types[n], v.layout), 1) or v.types[n][0] == 'array':
            ref = n if v.types[n][0] == 'array' else '&' + n
            if v.types[n][0] == 'array' and v.types[n][1][:2] == ('int', 1) and base == 'char':
                return f'{ref} + {off - a}'
            return f'({base} *)((char *){ref} + {off - a})'
    return f'({base} *)0x{off:04X}'


def current_block(v, stem):
    """(start, end, end of its variables) of stem's _DATA as placed now, or None."""
    for s, e, who, seg in v.got['acc']['contrib']:
        if who == stem + '.OBJ' and seg == '_DATA':
            obj = v.got['objs'][who]
            k = next(i for i, sg in enumerate(obj.segs) if sg and sg['name'] == '_DATA')
            var_end = 0
            for n, sg, off, _l in obj.pubs:
                t = v.types.get(n.lstrip('_'))
                if sg == k:
                    var_end = max(var_end, off + (size_of(t, v.layout) if t else 1))
            return s, e, s + var_end
    return None


def write_file(v, stem, runs, refs):
    """Edit stem's source (in v) so that its _DATA holds runs (from plan()) too. Returns
    (start, end) of its data, as the executable has it."""
    block = current_block(v, stem)
    named = v.named()
    items, spans = [], [(lo, hi) for lo, hi, _n in runs]
    for lo, hi, _names in runs:
        if lo % 2 and not v.d[v.ds + lo]:          # the pad -a leaves after the file before
            lo += 1
        inside = sorted((a, n) for a, n in named.items() if lo <= a < hi)
        if not inside or inside[0][0] > lo:
            inside.insert(0, (lo, None))
        ends = item_ends(inside, hi)
        items += [(a, e, n) for (a, n), e in zip(inside, ends)]
    spans = [(lo + (lo % 2 and not v.d[v.ds + lo]), hi) for lo, hi in spans]
    if block:
        spans.append(block[:2])
    spans.sort()
    for (s1, e1), (s2, e2) in zip(spans, spans[1:]):
        if s2 - e1 > 1:
            raise Unwritable(f'its data is not contiguous: a gap at ds:0x{e1:04X}..0x{s2:04X}')
    lo, hi = spans[0][0], spans[-1][1]
    v.extents[stem] = [(lo, hi)]
    items = pointer_tables(v, items, lo, hi)
    # the pool: the longest tail of string literals
    p, lits = pool_start(v, items, lo, hi, block, stem, refs)
    if block and block[2] > block[0] and block[2] > p:
        raise Unwritable('its variables lie among its strings')
    text = v.source(stem)
    for s, m in lits.items():                   # literals where the code names them
        z = v.d.find(b'\0', v.ds + s) - v.ds
        text = re.sub(r'\b' + m + r'\b', lambda _x, s=s, z=z: c_string(v.d[v.ds + s:v.ds + z]),
                      text)
        v.drop.add(m)
    kinds = [(a, min(e, p), n) for a, e, n in items if a < p]
    defs = []
    while kinds:
        a, e, n = kinds.pop(0)
        if n is None or n not in v.types:            # unnamed, or named only in assembly
            n = n or data_name(v.got['exe'].name, a)
            v.new[n] = ('char', f'{n}[]')
            v.types[n] = ('array', ('int', 1, True), None)
            v.texts[n] = v.new[n]
        t = v.types[n]
        base, decl = v.texts[n]
        size = e - a
        if t[0] == 'array' and t[2] is None:
            esize = size_of(t[1], v.layout)
            count = max(size // esize, 1)
            decl = re.sub(r'\[\s*\]', f'[{count}]', decl, count=1)
            t = ('array', t[1], count)
        rest = a + size_of(t, v.layout)            # bytes past its type: another global
        if e - rest > 1 or e - rest == 1 and v.d[v.ds + rest]:
            kinds.insert(0, (rest, e, None))
            e = rest
        elif rest > e:
            raise Unwritable(f'{n}: {e - a} bytes, its type {rest - a}')
        size = e - a
        into = [v.byte(f, 2) for f in pointer_fields(v, t, a, e)]
        defs.append((a, f'{base} {decl} = {initializer(v, t, a, size, (p, hi), stem)};',
                     [x for x in into if p <= x < hi]))
    if defs:
        text = place_definitions(v, text, defs, p, hi)
    v.src[stem] = text
    return lo, hi


ESCAPES = {'n': 10, 't': 9, 'r': 13, 'a': 7, 'b': 8, 'f': 12, 'v': 11, '0': 0}


UNIT = {1: ('db', 'BYTE'), 2: ('dw', 'WORD'), 4: ('dd', 'DWORD')}


def asm_number(x):
    return str(x) if x < 10 else ('0' if f'{x:X}'[0] in 'ABCDEF' else '') + f'{x:X}h'


def asm_values(bs, unit):
    """The operands that give bs in units of unit bytes, a run of 8 or more zero units, or
    of 2 or more at the end, as one dup: [str], one per line."""
    vals = [int.from_bytes(bs[i:i + unit], 'little') for i in range(0, len(bs), unit)]
    parts, plain = [], []

    def flush():
        parts.extend(', '.join(asm_number(x) for x in plain[k:k + 12])
                     for k in range(0, len(plain), 12))
        plain.clear()

    i = 0
    while i < len(vals):
        j = i
        while j < len(vals) and not vals[j]:
            j += 1
        if j - i >= 8 or (j == len(vals) and j - i >= 2):
            flush()
            parts.append(f'{j - i} dup (0)')
        else:
            plain.extend(vals[i:j + 1])
            j += 1
        i = j
    flush()
    return parts


def write_asm(v, stem, runs, _refs):
    """Edit the assembly file stem (in v) to define its data runs, laid out as written: a
    PUBLIC label for each named global, as long as the type its EXTRN gave it or MOM.H's (an
    array of unknown length reaching the next name), the bytes after it unlabeled; returns
    (lo, hi)."""
    runs = sorted(runs)
    for (_l1, e1, _n1), (s2, _e2, _n2) in zip(runs, runs[1:]):
        if e1 != s2:
            raise Unwritable(f'its data is not contiguous: a gap at ds:0x{e1:04X}..0x{s2:04X}')
    lo, hi = runs[0][0], runs[-1][1]
    if lo % 2 and not v.byte(lo):
        lo += 1                                     # the file before's pad
    text = v.source(stem)
    nl = '\r\n' if '\r\n' in text else '\n'
    m = re.search(r'^_DATA\s+SEGMENT\b[^\n]*\n(.*?)^_DATA\s+ENDS', text, re.M | re.S)
    if not m:
        raise Unwritable('it has no _DATA segment')
    names = sorted({n for _l, _h, ns in runs for n in ns}, key=v.addr)
    kinds = dict(re.findall(r'^\s*EXTRN\s+_(g_[MI]?[0-9A-F]{4}):(\w+)', m.group(1), re.M))
    keep = [ln for ln in m.group(1).splitlines()
            if not re.match(r'\s*EXTRN\s+_(\w+):', ln) or
            re.match(r'\s*EXTRN\s+_(\w+):', ln).group(1) not in names]
    pubs = ['_' + n for n in names]
    lines = keep + [' ' * 8 + 'PUBLIC  ' + ', '.join(pubs[k:k + 5]) for k in range(0, len(pubs), 5)]
    starts = [(lo, None)] if not names or v.addr(names[0]) > lo else []
    starts += [(v.addr(n), n) for n in names]
    for (a, n), e in zip(starts, [s for s, _n in starts[1:]] + [hi]):
        unit, size = 1, 1
        if n in v.types:
            t = v.types[n]
            size = size_of(t, v.layout) or e - a
            while t[0] == 'array':
                t = t[1]
            unit = size_of(t, v.layout) if size_of(t, v.layout) in (2, 4) else 1
        elif n in kinds:
            unit = size = {'BYTE': 1, 'WORD': 2, 'DWORD': 4}.get(kinds[n].upper(), 1)
        if n and a + size > e:
            raise Unwritable(f'{n}: {e - a} bytes, its type {size}')
        size = size if n else e - a
        if unit == 4 and any(v.d[v.ds + a:v.ds + e]):
            raise Unwritable(f'{n}: a nonzero DWORD, which may be a pointer')
        whole = size // unit * unit
        label = '_' + n if n else ''
        for k, ops in enumerate(asm_values(v.d[v.ds + a:v.ds + a + whole], unit)):
            lines.append(f'{label if not k else "":<8}{UNIT[unit][0]:<8}{ops}')
        if not whole and label:
            lines.append(f'{label:<8}label   {UNIT[unit][1]}')
        if e - a > whole:
            lines += [f'{"":<8}db      {ops}' for ops in
                      asm_values(v.d[v.ds + a + whole:v.ds + e], 1)]
    v.src[stem] = text[:m.start(1)] + nl.join(ln.rstrip('\r') for ln in lines) + nl + \
        text[m.end(1):]
    return lo, hi


def literals(text):
    """{bytes of each string literal in C text: the line it is first used on}."""
    out = {}
    for m in re.finditer(r'/\*.*?\*/|//[^\n]*|\'(?:[^\'\\\n]|\\.)*\'|"((?:[^"\\\n]|\\.)*)"',
                         text, flags=re.S):
        if not m.group(0).startswith('"'):
            continue
        body, bs, i = m.group(1), bytearray(), 0
        while i < len(body):
            c = body[i]
            if c != '\\':
                bs.append(ord(c))
                i += 1
                continue
            o = re.match(r'[0-7]{1,3}', body[i + 1:])
            h = re.match(r'x([0-9A-Fa-f]{1,2})', body[i + 1:])
            if o:
                bs.append(int(o.group(0), 8) & 0xFF)
                i += 1 + len(o.group(0))
            elif h:
                bs.append(int(h.group(1), 16))
                i += 1 + len(h.group(0))
            else:
                bs.append(ESCAPES.get(body[i + 1], ord(body[i + 1])))
                i += 2
        out.setdefault(bytes(bs), text.count('\n', 0, m.start()))
    return out


def place_definitions(v, text, defs, p, hi):
    """text with defs [(ds offset, definition, [ds offsets its pointers give in the pool])]
    inserted in address order, each where the compiler meets the strings its initializer gives
    in the order the pool ds:p..hi has them: after the code that uses the strings before them,
    before the code that uses its own."""
    nl = '\r\n' if '\r\n' in text else '\n'
    lines = text.split(nl)
    old = [(v.addr(m.group(1)), i) for i, l in enumerate(lines)
           for m in [re.match(r'^[A-Za-z][^(=;]*\b(g_[MI]?[0-9A-F]{4})\b[^(;]*=', l)]
           if m and v.addr(m.group(1)) is not None]
    top = max(i for i, l in enumerate(lines) if l.startswith('#include')) + 1
    points = [top]
    for i, l in enumerate(lines):
        if i >= top and re.match(r'^[A-Za-z_][^;]*\(', l) and not l.rstrip().endswith(';'):
            j = i
            while j > top and (LEADING.search(lines[j - 1]) or lines[j - 1].startswith(' *')):
                j -= 1
            points.append(j)
    points = sorted(set(points))
    used = literals(text)
    pool, x = [], p
    if hi % 2 == 0 and v.d[v.ds + hi - 1] == 0 and v.d[v.ds + hi - 2] == 0:
        hi -= 1                                 # the pad -a puts after the file's data
    while x < hi:
        z = v.d.find(b'\0', v.ds + x, v.ds + hi) - v.ds
        if z < 0:
            break
        pool.append((x, bytes(v.d[v.ds + x:v.ds + z])))
        x = z + 1
    where, emitted, cursor, i, k = {}, set(), -1.0, 0, 0
    starts = {q for q, _b in pool}
    ptr = [d for d in defs if d[2]]

    def point_after(c):
        later = [q - 0.5 for q in points if q - 0.5 >= c]
        if not later:
            raise Unwritable('no place to define its data in')
        return later[0]
    while i < len(pool) or k < len(ptr):
        new = list(dict.fromkeys(x for x in ptr[k][2] if x in starts and x not in emitted)) \
            if k < len(ptr) else []
        s, b = pool[i] if i < len(pool) else (None, None)
        if k < len(ptr) and (not new or new[0] == s):
            at = point_after(cursor)
            if [q for q, _b in pool[i:i + len(new)]] != new:
                raise Unwritable(f'the strings of the table at ds:0x{ptr[k][0]:04X} are not in '
                                 'the order its initializer gives them')
            for q, qb in pool[i:i + len(new)]:
                if used.get(qb, 1 << 30) < at:
                    raise Unwritable(f'the code uses ds:0x{q:04X} before the table that holds '
                                     'it can be defined')
            where[ptr[k][0]] = at
            emitted |= set(new)
            i += len(new)
            cursor = at
            k += 1
            continue
        if s is None or b not in used or used[b] < cursor:
            raise Unwritable(f'the string at ds:0x{s:04X} ({b[:20]!r}) comes where neither its '
                             'code nor a table gives it' if s is not None else
                             'a table gives no string')
        cursor = used[b]
        emitted.add(s)
        i += 1
    at = points[0] - 0.5
    for a, _d, _into in defs:
        at = where.get(a, at)
        where[a] = at
    for a, line in old:                         # definitions it has stay in address order
        if any(b < a and where[b] > line or b > a and where[b] < line for b, _d, _i in defs):
            raise Unwritable(f'its definition at ds:0x{a:04X} is out of address order with the new')
    out, k = [], 0
    for q in points:
        out += lines[k:q]
        k = q
        here = [d for a, d, _i in defs if where[a] == q - 0.5]
        if here:
            out += here + ([''] if q > top else [])
    return nl.join(out + lines[k:])


def write_bss(v, stem, lo, hi):
    """Edit stem's source (in v) to define the uninitialized globals ds:lo..hi; returns their
    names. Their layout follows MOM.H's order (header_text())."""
    named = v.named()
    inside = sorted((a, n) for a, n in named.items() if lo <= a < hi)
    if not inside or inside[0][0] > lo:
        inside.insert(0, (lo, None))
    items = [(a, e, n) for (a, n), e in zip(inside, item_ends(inside, hi))]
    defs, names = [], []
    while items:
        a, e, n = items.pop(0)
        names.append(n or data_name(v.got['exe'].name, a))
        if n is None or n not in v.types:
            n = n or data_name(v.got['exe'].name, a)
            v.new[n] = ('char', f'{n}[]')
            v.types[n] = ('array', ('int', 1, True), None)
            v.texts[n] = v.new[n]
        t = v.types[n]
        base, decl = v.texts[n]
        if t[0] == 'array' and t[2] is None:
            esize = size_of(t[1], v.layout)
            count = max((e - a) // esize, 1)
            decl = re.sub(r'\[\s*\]', f'[{count}]', decl, count=1)
            t = ('array', t[1], count)
        rest = a + size_of(t, v.layout)
        nxt = items[0][2] if items else None
        aligned = nxt in v.types and word_aligned(v.types[nxt], v.layout) or e == hi
        if e - rest > 1 or e - rest == 1 and not (aligned and rest % 2):
            items.insert(0, (rest, e, None))
        elif rest > e:
            raise Unwritable(f'{n}: {e - a} bytes, its type {rest - a}')
        defs.append(f'{base} {decl};')
    text = v.source(stem)
    nl = '\r\n' if '\r\n' in text else '\n'
    lines = text.split(nl)
    top = max(i for i, l in enumerate(lines) if l.startswith('#include')) + 1
    v.src[stem] = nl.join(lines[:top] + defs + lines[top:])
    return names


def check_bss(v, stem, lo, hi, cfg):
    """Problems of stem's compiled _BSS against ds:lo..hi."""
    obj = compiled_data(v, stem, cfg)
    k = next((i for i, sg in enumerate(obj.segs) if sg and sg['name'] == '_BSS'), None)
    n = len(obj.segs[k]['data']) if k is not None else 0
    out = []
    if n not in (hi - lo, hi - lo - 1):
        out.append((n, f'its _BSS is {n} bytes, the executable gives it {hi - lo}'))
    at = {n: a for (kind, a), n in v.got['symbols'].items() if kind == 'ds'}
    for name, s, off, _l in obj.pubs:
        if s == k and name[1:] in at and at[name[1:]] != lo + off:
            out.append((off, f'{name} is at ds:0x{lo + off:04X}'))
    return out


def compiled_data(v, stem, cfg):
    """stem's _DATA as its edited source compiles, or raises Unwritable with the errors."""
    with scratch('_datagen') as tmp:
        return _compiled(v, stem, cfg, tmp)


def _compiled(v, stem, cfg, tmp):
    os.makedirs(os.path.join(tmp, 'src'))
    headers = split_headers(header_text(v))
    for name, text in headers.items():
        open(os.path.join(tmp, 'src', name), 'w', encoding='latin1', newline='').write(text)
    text = v.source(stem)
    if v.pre is not None and v.file(stem).upper().endswith('.C'):
        text = with_includes(text, v.pre.get(v.file(stem), []))
    open(os.path.join(tmp, 'src', v.file(stem)), 'w', encoding='latin1', newline='').write(text)
    built, err = compile_candidate(cfg, tmp, cache=False)
    if err:
        raise Unwritable('it does not compile: ' + err[:400])
    return Obj(built[0][0])


BASE = re.compile(r'(?:(?:unsigned|signed|const|far)\s+)*(?:struct\s+\w+|char|int|long|short|'
                  r'unsigned|void)(?:\s+int)*')


def without(text, names):
    """text with the declarators of names taken out of its extern declarations, and a
    declaration left with none taken out whole."""
    out, at = [], 0
    for m in re.finditer(r'^extern\s+[^;]*;[^\S\n]*\n?', text, re.M):
        stmt = m.group(0)
        b = BASE.match(stmt, 7)
        parts = split_top(stmt[b.end():stmt.rindex(';')], ',')
        keep = [d for d in parts
                if re.search(r'[A-Za-z_]\w*', d.replace('far', '   ')).group(0) not in names]
        if len(keep) == len(parts):
            continue
        out.append(text[at:m.start()])
        if keep:
            keep[0] = ' ' + keep[0].lstrip()
            out.append(stmt[:b.end()] + ','.join(keep) + stmt[stmt.rindex(';'):])
        at = m.end()
    return ''.join(out) + text[at:]


BSS_NOTE = ("/* Uninitialized globals, by the file that defines them. Borland C++ 3.1 lays a "
            "file's\n"
            "   uninitialized data out in the reverse of the order its names first appear in, and\n"
            "   this header is where they first appear: so each file's are declared in descending\n"
            "   address order, in every executable that holds the file. Where files of two\n"
            "   executables define the same globals, a file's may come in more than one group, and a\n"
            "   global two files define is in the group of the first executable's. */")
NOTE = re.compile(r'/\* Uninitialized globals, by the files? that defines? them\..*?\*/[^\S\n]*\n?',
                  re.S)
GROUP = re.compile(r'^/\* [SIM][0-9A-F]{5}\.C \*/[^\S\n]*\n?', re.M)
DEFINITION = re.compile(r'^(?!extern\b|static\b|typedef\b)[A-Za-z][^;={}]*;[^\S\n]*$')


def uninitialized(text):
    """The globals text's top-level definitions without initializers define, in their order."""
    out, depth = [], 0
    text = re.sub(r'/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',
                  lambda m: re.sub(r'[^\n]', ' ', m.group(0)), text, flags=re.S)
    for line in text.splitlines():
        if not depth and DEFINITION.match(line):
            out += [n for n in declarations(line) if GLOBAL.fullmatch(n)]
        depth += line.count('{') - line.count('}')
    return out


def bss_chains(v):
    """{file: {exe: [names]}}: for each C file, in each executable that holds it, the globals it
    defines uninitialized, in descending address order there: the order in which MOM.H must
    first declare them."""
    man, out = Manifest(v.dir), {}
    for exe in man.exes():
        for f in man.files(exe):
            stem, ext = os.path.splitext(f)
            if ext.upper() != '.C':
                continue
            text = v.src.get(stem) or open(os.path.join(v.dir, f), encoding='latin1').read()
            at = {}
            for n in uninitialized(text):
                a = v.addr(n) if exe == v.got['exe'].name else v.syms.address(n, exe)
                if a is not None:
                    at[n] = a if isinstance(a, int) else a[1]
            out.setdefault(f, {})[exe] = sorted(at, key=lambda n: -at[n])
    return out


def first_declared(text):
    """{name: offset of its first appearance in text}, comments aside."""
    first = {}
    text = re.sub(r'/\*.*?\*/', lambda m: ' ' * len(m.group(0)), text, flags=re.S)
    for m in re.finditer(r'\b(g_[MI]?[0-9A-F]{4})\b', text):
        first.setdefault(m.group(1), m.start())
    return first


def bss_order(chains, text):
    """(order, moved): the names of chains ({file: {exe: [names]}}) in an order every chain keeps,
    each as near its first appearance in text as that allows, and {file: [[names]]}, the runs of
    its chain that a file declares first, each from a header of its own, where no order of MOM.H
    alone keeps every chain. Such a file is one on a cycle of the chains' constraints that one
    executable builds, another's than WIZARDS.EXE's first (reorder())."""
    first, moved = first_declared(text), {}
    while True:
        eff = {f: ({e: moved[f][0] for e in cs} if f in moved else cs) for f, cs in chains.items()}
        order, stuck = kahn(eff, first)
        if not stuck:
            return order, {f: m[1] for f, m in moved.items()}
        loop = cycle_pairs(eff, stuck)
        for f in sorted({f for _a, _b, f, _e in loop if f not in moved and len(chains[f]) == 1},
                        key=lambda f: (list(chains[f]) == ['WIZARDS.EXE'], f)):
            got = reorder(chains, moved, f, first)
            if got and len(kahn({**eff, f: {e: got[0] for e in chains[f]}}, first)[1]) < len(stuck):
                moved[f] = got
                break
        else:
            raise Unwritable('no order of MOM.H and headers lays out every executable\'s '
                             'uninitialized data: ' + '; '.join(f'{a} before {b} ({f} in {e})'
                                                               for a, b, f, e in loop))


def kahn(chains, first):
    """(order, stuck): Kahn's sort of chains' names, taking first the name declared first; a name
    first lacks takes the place of the nearest one its chains place it next to. stuck: the names
    a cycle keeps out of order."""
    preds, succs, key = {}, {}, {}
    for cs in chains.values():
        for c in cs.values():
            for k, n in enumerate(c):
                preds.setdefault(n, set())
                succs.setdefault(n, set())
                if k:
                    preds[n].add(c[k - 1])
                    succs[c[k - 1]].add(n)
                if n in first:
                    key[n] = (first[n], 0)
    for cs in chains.values():
        for c in cs.values():
            for k, n in enumerate(c):
                if n not in first:
                    later = [(first[m], k - j) for j, m in enumerate(c) if j > k and m in first]
                    earlier = [(first[m], k - j) for j, m in enumerate(c) if j < k and m in first]
                    key[n] = min(key.get(n, (float('inf'), k)),
                                 later[0] if later else earlier[-1] if earlier else (float('inf'), k))
    ready = [(key[n], n) for n, p in preds.items() if not p]
    heapq.heapify(ready)
    out, left = [], {n: len(p) for n, p in preds.items()}
    while ready:
        _k, n = heapq.heappop(ready)
        out.append(n)
        for m in succs[n]:
            left[m] -= 1
            if not left[m]:
                heapq.heappush(ready, (key[m], m))
    return out, {n for n in preds if left[n]}


def reorder(chains, moved, f, first):
    """(T, runs) for the one chain R of file f, or None when the rest of the chains leave R's own
    order possible. The rest constrain R by the paths between its names; the longest tail of R
    they allow stays in MOM.H's order, and the rest of R falls into runs, as few as a greedy pass
    makes them, that MOM.H's order must keep next to each other among R's names (each a header f
    includes first, in R's order). T: R in an order with those runs whole, for MOM.H."""
    (R,) = chains[f].values()
    names, succ = set(R), {}
    for g, cs in chains.items():
        if g != f:
            for c in ([moved[g][0]] if g in moved else cs.values()):
                for a, b in zip(c, c[1:]):
                    succ.setdefault(a, set()).add(b)
    reach = {}
    for r in R:
        seen, todo = set(), [r]
        while todo:
            for m in succ.get(todo.pop(), ()):
                if m not in seen:
                    seen.add(m)
                    todo.append(m)
        reach[r] = seen & names
    k = len(R)
    while k and not any(R[k - 1] in reach[s] for s in R[k:]):
        k -= 1
    if not k:
        return None
    tail = R[k:]

    def edges(units):
        of = {n: i for i, u in enumerate(units) for n in u}
        out = [set() for _u in units]
        for i, u in enumerate(units):
            for n in u:
                out[i] |= {of[m] for m in reach[n]} - {i}
        for a, b in zip(tail, tail[1:]):
            out[of[a]].add(of[b])
        return out

    def reaches(out, start, goal, avoid=()):
        seen, todo = set(start), list(start)
        while todo:
            for m in out[todo.pop()]:
                if m not in seen and m not in avoid:
                    if m == goal:
                        return True
                    seen.add(m)
                    todo.append(m)
        return False

    runs = [[R[0]]]
    for j, r in enumerate(R[1:k], 1):
        units = runs + [[x] for x in R[j:]]
        out = edges(units)
        b, s = len(runs) - 1, len(runs)
        if not reaches(out, [s], b) and not reaches(out, out[b] - {s}, s, avoid={b}):
            runs[-1].append(r)
        else:
            runs.append([r])
    units = runs + [[x] for x in tail]
    out = edges(units)
    preds = [0] * len(units)
    for o in out:
        for m in o:
            preds[m] += 1
    pos = {n: i for i, n in enumerate(R)}
    ukey = [min((first.get(n, float('inf')), pos[n]) for n in u) for u in units]
    ready = [(ukey[i], i) for i, p in enumerate(preds) if not p]
    heapq.heapify(ready)
    T = []
    while ready:
        _k, i = heapq.heappop(ready)
        T += units[i]
        for m in out[i]:
            preds[m] -= 1
            if not preds[m]:
                heapq.heappush(ready, (ukey[m], m))
    return (T, runs) if len(T) == len(R) else None


def cycle_pairs(chains, names):
    """A cycle among names of chains' order constraints: [(a, b, file, exe)], each the file and
    executable that put a before b."""
    why = {}
    for f, cs in chains.items():
        for exe, c in cs.items():
            for a, b in zip(c, c[1:]):
                if a in names and b in names:
                    why.setdefault(a, {}).setdefault(b, (f, exe))
    n, path = next(iter(sorted(names))), []
    while n not in path:                    # every name left lies on or after a cycle: walk back
        path.append(n)
        n = next(a for a in sorted(why) if n in why[a])
    loop = [n] + path[path.index(n):][::-1]
    return [(a, b) + why[a][b] for a, b in zip(loop, loop[1:])]


INCLUDE_H = re.compile(r'^#include\s+"(H[MI]?[0-9A-F]{4}\.H)"[^\S\n]*\r?\n', re.M)
MARK = re.compile(r'/\*<(H[MI]?[0-9A-F]{4}\.H)\*/\r?\n(.*?)/\*>\1\*/\r?\n', re.S)
HNOTE = re.compile(r'/\* Included by MOM\.H and, before it, by .*?\*/[^\S\n]*\r?\n', re.S)


def flattened(version):
    """The version's MOM.H with the headers it includes in its text, each between marks that
    split_headers() takes them out by."""
    def inline(m):
        text = open(os.path.join(version, m.group(1)), encoding='latin1', newline='').read()
        nl = '\r\n' if '\r\n' in text else '\n'
        return f'/*<{m.group(1)}*/{nl}{text}/*>{m.group(1)}*/{nl}'
    return INCLUDE_H.sub(inline, open(os.path.join(version, 'MOM.H'), encoding='latin1',
                                      newline='').read())


def split_headers(text):
    """{file name: text}: MOM.H, and each header flattened() or header_text() marked in text."""
    out = {}

    def take(m):
        out[m.group(1)] = m.group(2)
        return f'#include "{m.group(1)}"' + ('\r\n' if m.group(0).endswith('\r\n') else '\n')
    out['MOM.H'] = MARK.sub(take, text)
    return out


def with_includes(text, headers):
    """A C file's text including headers, in their order, before MOM.H, and no other."""
    text = INCLUDE_H.sub('', text)
    nl = '\r\n' if '\r\n' in text else '\n'
    return re.sub(r'^(?=#include\s+"MOM\.H")', ''.join(f'#include "{h}"{nl}' for h in headers),
                  text, count=1, flags=re.M)


def write_headers(v):
    """Write v's edited sources, MOM.H and the headers it includes, and, where header_text() set
    them, every C file's includes of those headers; a header no longer included goes."""
    headers = split_headers(header_text(v))
    for name, text in headers.items():
        open(os.path.join(v.dir, name), 'w', encoding='latin1', newline='').write(text)
    for f in os.listdir(v.dir):
        if INCLUDE_H.fullmatch(f'#include "{f.upper()}"\n') and f.upper() not in headers:
            os.remove(os.path.join(v.dir, f))
    if v.pre is not None:
        for f in os.listdir(v.dir):
            stem = os.path.splitext(f)[0]
            if f.upper().endswith('.C') and (f in v.pre or INCLUDE_H.search(v.source(stem))):
                v.src[stem] = with_includes(v.source(stem), v.pre.get(f, []))
    for stem, text in v.src.items():
        open(os.path.join(v.dir, v.file(stem)), 'w', encoding='latin1', newline='').write(text)


def header_name(names):
    """A header's name, by the lowest offset among the names of the globals it declares, as
    those names give it: WIZARDS.EXE's, else MAGIC.EXE's (M), else ITEMMAKE.EXE's (I)."""
    for prefix in ('', 'M', 'I'):
        offs = [int(n[-4:], 16) for n in names if re.fullmatch(f'g_{prefix}[0-9A-F]{{4}}', n)]
        if offs:
            return f'H{prefix}{min(offs):04X}.H'


def header_text(v):
    """MOM.H without the extern declarations of v.drop, with those of v.new; with v.bss, the
    uninitialized globals of every executable's files declared in a section of their own, at its
    end, in groups by the file that defines them, the first executable's where two do (bss_chains(),
    bss_order())."""
    order, mom_h = [], v.mom_h
    if v.bss:
        chains = bss_chains(v)
        order, moved = bss_order(chains, v.mom_h)
        mom_h = HNOTE.sub('', MARK.sub(lambda m: m.group(2), mom_h))
        note = NOTE.search(v.mom_h)
        if note:
            body = re.sub(r'/\*.*?\*/', ' ', v.mom_h[note.start():], flags=re.S)
            left = {n for st in re.findall(r'^extern\s[^;]*;', body, re.M)
                    for n in declarations(st) if GLOBAL.fullmatch(n)} - set(order)
            texts = [open(os.path.join(v.dir, f), encoding='latin1').read()
                     for f in os.listdir(v.dir) if f.upper().endswith('.C')]
            left = {n for n in left if any(re.search(rf'^(?!extern\b)[A-Za-z][^=\n]*\b{n}\b[^=\n]*;',
                                                     x, re.M) for x in texts)}
            if left:
                raise Unwritable('uninitialized globals this tool does not see defined: '
                                 + ' '.join(sorted(left)[:8]))
    text = without(mom_h, set(v.drop) | set(order))
    nl = '\r\n' if '\r\n' in text else '\n'
    if order:
        text = GROUP.sub('', NOTE.sub('', text))
        text = re.sub(f'(?:{nl}){{3,}}', nl + nl, text)
    new = [n for n in sorted(v.new) if n not in order]
    if new:
        text = text.rstrip() + nl + nl.join(f'extern {b} {d};' for b, d in
                                             (v.new[n] for n in new)) + nl
    if order:
        owner = {}
        for f, cs in chains.items():
            for c in cs.values():
                for n in c:
                    owner.setdefault(n, f)
        text = text.rstrip() + nl + nl + BSS_NOTE.replace('\n', nl) + nl
        at = {n: i for i, n in enumerate(order)}
        spans = sorted((min(at[n] for n in r), max(at[n] for n in r) + 1, f)
                       for f, runs in moved.items() for r in runs)
        for (_s, e, f), (s2, _e, f2) in zip(spans, spans[1:]):
            if s2 < e:
                raise Unwritable(f'the headers {f} and {f2} include first would overlap')
        v.pre = {}
        for f, runs in sorted(moved.items()):
            for r in runs:
                s = min(at[n] for n in r)
                v.pre.setdefault(f, []).append(header_name(order[s:max(at[n] for n in r) + 1]))
        cuts = sorted({0, len(order)} | {x for s, e, _f in spans for x in (s, e)})
        span = {s: (e, f) for s, e, f in spans}
        for lo, hi in zip(cuts, cuts[1:]):
            if lo in span:
                h = header_name(order[lo:hi])
                text += f'/*<{h}*/{nl}' + (
                    f'/* Included by MOM.H and, before it, by {span[lo][1]}, whose uninitialized '
                    f'data shows{nl}   these globals first declared in another order. */{nl}')
            text += groups(v, order[lo:hi], owner, nl)
            if lo in span:
                text += f'/*>{h}*/{nl}'
    return text


def groups(v, order, owner, nl):
    """Declarations of order's names, in groups by owner, each line at most 99 characters."""
    text, k = '', 0
    while k < len(order):
        f = owner[order[k]]
        run = []
        while k < len(order) and owner[order[k]] == f:
            run.append(order[k])
            k += 1
        lines, cur = [], None
        for n in run:
            base, decl = v.texts[n]
            if cur and cur[0] == base and len(cur[1]) + len(decl) + 2 <= 99:
                cur[1] += f', {decl}'
            else:
                if cur:
                    lines.append(cur[1] + ';')
                cur = [base, f'extern {base} {decl}']
        lines.append(cur[1] + ';')
        text += f'/* {f} */' + nl + nl.join(lines) + nl
    return text


def check(v, stem, lo, hi, cfg):
    """Problems of stem's compiled data against ds:lo..hi: [(offset, message)]."""
    obj = compiled_data(v, stem, cfg)
    k = next((i for i, sg in enumerate(obj.segs) if sg and sg['name'] == '_DATA'), None)
    n = len(obj.segs[k]['data']) if k is not None else 0
    out = data_problems(v.got['exe'], obj, lo, v.got['symbols'])
    if n not in (hi - lo, hi - lo - 1):
        out.append((n, f'its _DATA is {n} bytes, the executable gives it {hi - lo}'))
    return out


def save(v):
    """Write v's edited sources, MOM.H and symbols.json."""
    write_headers(v)
    exe = v.got['exe'].name
    for n in v.drop:
        v.syms.names.get(n, {}).pop(exe, None)
        if not v.syms.names.get(n, True):
            del v.syms.names[n]
    for n in v.new:
        v.syms.set(n, exe, 'ds', int(n[-4:], 16))
    v.syms.save()


def bss_main(a, v, owners, cfg):
    """try/apply --bss: the uninitialized data of every owner, or of a.files, written, then
    checked; apply writes only when every file matches."""
    for stem, ((lo, hi, _n),) in owners.items():
        if a.files and stem not in a.files:
            continue
        try:
            v.bss.append((stem, write_bss(v, stem, lo, hi)))
        except Unwritable as e:
            print(f'{stem}: {e}')
            return 1
    bad = 0
    for stem in a.files or list(owners):
        (lo, hi, _n), = owners[stem]
        for s, e, name, sname in v.got['acc']['contrib']:   # the file's own, if it has some
            if name == stem.upper() + '.OBJ' and sname == '_BSS' and (e == lo or s == hi):
                lo, hi = min(lo, s), max(hi, e)
        try:
            problems = check_bss(v, stem, lo, hi, cfg)
        except Unwritable as e:
            problems = [(0, str(e))]
        bad += bool(problems)
        print(f'{stem}: ' + ('; '.join(f'+0x{o:X}: {m}' for o, m in problems[:3]) if problems
                             else f'ds:0x{lo:04X}..0x{hi:04X} matches'))
    if a.command == 'apply' and not bad:
        save(v)
    print(f'{bad} files differ' + ('; nothing written' if bad and a.command == 'apply' else ''))
    return 1 if bad else 0


def name_main(v):
    """name: the publics of placed files get their addresses here; a global named for this
    executable at the address of another file's public, of the same type, is renamed to it."""
    exe, at = v.got['exe'].name, v._at
    pubs = publics(v.got['acc'], v.got['objs'])
    rename = {}
    for n, o in sorted(pubs.items(), key=lambda x: x[1]):
        other = v.got['symbols'].get(('ds', o))
        if other and other != n:
            if other != data_name(exe, int(other[-4:], 16)) or v.texts.get(other, ('',))[0] != \
                    v.texts.get(n, ('',))[0] or v.types.get(other) != v.types.get(n):
                print(f'{other} names ds:0x{o:04X}, which {n} is: not renamed (types differ, or '
                      'not named for this executable)')
                continue
            rename[other] = n
        if at.get(n) not in (None, o):
            print(f'{n} is at ds:0x{o:04X}, symbols.json gives ds:0x{at[n]:04X}: left')
            continue
        v.syms.set(n, exe, 'ds', o)
    for old, new in rename.items():
        print(f'{old} -> {new}')
        for f in os.listdir(v.dir):
            if f.upper().endswith(('.C', '.ASM')) and re.search(rf'\b{old}\b', v.source(f[:-2]
                                                                if f.upper().endswith('.C')
                                                                else f[:-4])):
                stem = os.path.splitext(f)[0]
                v.src[stem] = re.sub(rf'\b{old}\b', new, v.src[stem])
        v.drop.add(old)
    v.syms.names = {n: w for n, w in v.syms.names.items() if n not in rename}
    v.drop = set(rename)
    write_headers(v)
    v.syms.save()
    print(f'{len(rename)} renamed; symbols.json saved')
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('command', choices=['plan', 'try', 'apply', 'name'],
                    help='name: give the globals of placed files their addresses in the '
                    'executable in symbols.json, and fold this executable\'s names for them into '
                    'theirs')
    ap.add_argument('files', nargs='*', help='stems, such as S3D460 (default: every owner)')
    ap.add_argument('--version', default=os.path.join(os.path.dirname(os.path.dirname(_here)),
                                                      'mom131'))
    ap.add_argument('--exe')
    ap.add_argument('--bss', action='store_true', help='the uninitialized data instead')
    a = ap.parse_args()
    exe = game_exe(a.exe)
    got = survey(a.version, exe)
    if a.command == 'name':
        return name_main(Version(a.version, got))
    man, name = Manifest(a.version), got['exe'].name
    others = [f for e in man.exes() if e != name for f in man.files(e)]
    own = {os.path.splitext(f)[0] for f in man.files(name) if f not in others}
    runs = (plan_bss if a.bss else plan)(got, link_order(got['exe'], a.version), own)
    if a.command == 'plan':
        for stem, lo, hi, names in runs:
            print(f'ds:0x{lo:04X}..0x{hi:04X} {hi - lo:5}  {stem or "(no owner)":8} '
                  f'{len(names)} named')
        return 0
    cfg = {'bcc': man.bcc, 'tasm': man.tasm}
    v = Version(a.version, got)
    refs = references(got['objs'], got['symbols'])
    owners = {}
    for stem, lo, hi, names in runs:
        if stem:
            owners.setdefault(stem, []).append((lo, hi, names))
    if a.bss:
        return bss_main(a, v, owners, cfg)
    done = 0
    for stem in a.files or list(owners):
        keep = (dict(v.src), set(v.drop), dict(v.new), dict(v.types), dict(v.texts))
        try:
            write = write_asm if v.file(stem).endswith('.ASM') else write_file
            lo, hi = write(v, stem, owners.get(stem, []), refs)
            problems = check(v, stem, lo, hi, cfg)
        except Unwritable as e:
            problems = [(0, str(e))]
            lo = hi = 0
        if problems:
            print(f'{stem}: ' + '; '.join(f'+0x{o:X}: {m}' for o, m in problems[:3]))
            if a.command == 'apply':
                v.src, v.drop, v.new, v.types, v.texts = keep
        else:
            done += 1
            print(f'{stem}: ds:0x{lo:04X}..0x{hi:04X} matches')
    if a.command == 'apply':
        save(v)
    print(f'{done} files written' if a.command == 'apply' else f'{done} files would match')
    return 0


if __name__ == '__main__':
    sys.exit(main())
