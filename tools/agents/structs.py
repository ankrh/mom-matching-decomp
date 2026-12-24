"""Writes a version's record layouts for its assembly: TYPES.INC beside TYPES.H (project.json's
`headers`), a TASM STRUC for each struct of the header, its fields at the offsets Borland C++ 3.1
gives them with word alignment (-a), and an EQU for each of its numeric #defines. Nothing in it
is written by hand; run this after any change to the header.

    structs.py [--version DIR] [--check]

--check writes nothing and exits 1 when the file on disk is not the one the header gives.

TASM's MASM mode, which the assembly is written in, makes a field's name global, so each field
is named for its struct and its C name: Mouse_Region's x1 is Mouse_Region_x1, reached as
`[bx].Mouse_Region_x1`. A field of an unnamed struct or union inside one adds its own name
(Spell_Data_effect_s_strength); a field whose type is a struct is that STRUC, and its fields are
reached through it (`[bx].Ability_List_spells.Unit_Spell_count`). Bytes the alignment leaves
between fields are an unnamed `db ?`.
"""
import argparse
import os
import re
import sys

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from version import TYPES, VERSION, source_root  # noqa: E402

INCLUDE = os.path.splitext(TYPES)[0] + '.INC'
NEAR_POINTER = 2                        # medium model: data pointers are near
SCALARS = {'char': 1, 'short': 2, 'int': 2, 'long': 4}
DIRECTIVE = {1: 'db', 2: 'dw', 4: 'dd'}
TOKEN = re.compile(r'\s*(?:(\w+)|(.))', re.S)


def strip(text):
    """The header without comments and preprocessor lines."""
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    return re.sub(r'^\s*#.*$', ' ', text, flags=re.M)


def defines(text):
    """[(name, value)] of the header's #defines of a number, in order."""
    out = []
    for m in re.finditer(r'^\s*#define\s+(\w+)\s+(0[xX][0-9A-Fa-f]+|\d+)[uUlL]*\b', text, re.M):
        out.append((m.group(1), int(m.group(2), 0)))
    return out


class Parser:
    """The structs of a header: [(name, fields)], a field being ('field', name, type, dims) or
    ('struct' | 'union', name or None, fields, dims); a type is ('int', size) or ('struct', name)."""

    def __init__(self, text):
        self.toks = [m.group(1) or m.group(2) for m in TOKEN.finditer(strip(text))
                     if m.group(1) or (m.group(2) and not m.group(2).isspace())]
        self.names = dict(defines(text))
        self.i = 0

    def peek(self, k=0):
        return self.toks[self.i + k] if self.i + k < len(self.toks) else None

    def take(self, want=None):
        t = self.peek()
        if t is None or (want is not None and t != want):
            raise SystemExit(f'{TYPES}: expected {want!r}, found {t!r} at token {self.i}')
        self.i += 1
        return t

    def structs(self):
        out = []
        while self.peek() is not None:
            self.take('struct')
            name = self.take()
            self.take('{')
            out.append((name, self.members()))
            self.take(';')
        return out

    def members(self):
        out = []
        while self.peek() != '}':
            if self.peek() in ('struct', 'union') and self.peek(1) == '{':
                kind = self.take()
                self.take('{')
                inner = self.members()
                for name, ptr, dims in self.declarators():
                    if ptr or dims:
                        raise SystemExit(f'{TYPES}: an array or pointer of an unnamed {kind}')
                    out.append((kind, name, inner, dims))
                continue
            base = self.base()
            for name, ptr, dims in self.declarators():
                out.append(('field', name, ('int', ptr) if ptr else base, dims))
        self.take('}')
        return out

    def base(self):
        words = []
        while self.peek() in ('unsigned', 'signed', 'char', 'short', 'int', 'long', 'struct'):
            if self.peek() == 'struct':
                self.take()
                return ('struct', self.take())
            words.append(self.take())
        if not words:
            raise SystemExit(f'{TYPES}: unknown type {self.peek()!r}')
        size = next((SCALARS[w] for w in words if w in SCALARS), 2)     # bare unsigned: int
        return ('int', size)

    def declarators(self):
        """[(name, pointer size or 0, [dims])] up to the ';'."""
        out = []
        while True:
            ptr = 0
            while self.peek() == '*':
                self.take()
                ptr = NEAR_POINTER
                if self.peek() == 'far':
                    self.take()
                    ptr = 4
            name, dims = self.take(), []
            while self.peek() == '[':
                self.take()
                expr = ''
                while self.peek() != ']':
                    expr += self.take()
                self.take(']')
                dims.append(dim(expr, self.names))
            out.append((name, ptr, dims))
            if self.peek() == ';':
                self.take()
                return out
            self.take(',')


def dim(expr, names):
    """An array dimension's value: a constant expression of numbers and #defined names."""
    expr = re.sub(r'\b[A-Za-z_]\w*', lambda m: str(names.get(m.group(), m.group())), expr)
    if not re.fullmatch(r'[0-9A-Fa-fxX+\-*/() ]+', expr):
        raise SystemExit(f'{TYPES}: array dimension {expr!r}')
    return int(eval(re.sub(r'\b(0[xX][0-9A-Fa-f]+|\d+)\b', lambda m: str(int(m.group(1), 0)),
                         expr).replace('/', '//')))


def count(dims):
    n = 1
    for d in dims:
        n *= d
    return n


class Layout:
    """Sizes and word alignment of the header's types under Borland C++ 3.1's -a: a member that
    is not a char, or a struct or union holding one, starts at an even offset, and such a struct
    or union is padded to an even size."""

    def __init__(self, structs):
        self.structs = dict(structs)
        self.sizes, self.aligned = {}, {}
        for name, fields in structs:
            self.sizes[name], self.aligned[name] = self.aggregate('struct', fields)

    def of_type(self, t):
        if t[0] == 'int':
            return t[1], t[1] > 1
        return self.sizes[t[1]], self.aligned[t[1]]

    def of_member(self, m):
        """(size, aligned) of one member, arrays included."""
        if m[0] == 'field':
            size, aligned = self.of_type(m[2])
        else:
            size, aligned = self.aggregate(m[0], m[2])
        return size * count(m[3]), aligned

    def aggregate(self, kind, fields):
        n, aligned = 0, False
        for m in fields:
            size, a = self.of_member(m)
            aligned |= a
            if kind == 'union':
                n = max(n, size)
                continue
            n += a and n % 2
            n += size
        return n + (aligned and n % 2), aligned


def emit_members(lay, fields, prefix, offset, lines, offsets, path=''):
    """Append the STRUC lines of fields at offset to lines, and each field's (name, C path, offset)
    to offsets; return the offset after them."""
    for m in fields:
        size, aligned = lay.of_member(m)
        if aligned and offset % 2:
            lines.append(f'{"":<{24}}db      ?')
            offset += 1
        name = prefix + m[1] if m[1] else None
        if m[0] == 'field':
            t, n = m[2], count(m[3])
            dup = f'{n} dup ' if m[3] else ''
            if t[0] == 'struct':
                body = f'{t[1]} {dup}(<>)' if m[3] else f'{t[1]} <>'
            else:
                body = f'{DIRECTIVE[t[1]]:<7} {dup}(?)' if m[3] else f'{DIRECTIVE[t[1]]:<7} ?'
            lines.append(f'{name:<23} {body}')
            offsets.append((name, path + m[1], offset))
            offset += size
        else:
            lines.append(f'{"":<24}{"UNION" if m[0] == "union" else "STRUC"}')
            inner = prefix + m[1] + '_' if m[1] else prefix
            ipath = path + m[1] + '.' if m[1] else path
            if m[0] == 'union':                 # each member at its start; the pad after it
                end = max(emit_members(lay, [f], inner, offset, lines, offsets, ipath) for f in m[2])
                lines.append(f'{"":<24}ENDS')
            else:                               # its pad inside it
                end = emit_members(lay, m[2], inner, offset, lines, offsets, ipath)
                if end < offset + size:
                    lines.append(f'{"":<24}db      ?')
                end = offset + size
                lines.append(f'{"":<24}ENDS')
            if end < offset + size:
                lines.append(f'{"":<24}db      ?')
            offset += size
    return offset


def build(text):
    """TYPES.INC's text, and [(struct, size, [(field, C path, offset)])] for a check against BCC."""
    structs = Parser(text).structs()
    lay = Layout(structs)
    lines = [
        f'; The record layouts of {TYPES}, for the assembly (INCLUDE {INCLUDE}): a STRUC per struct,',
        '; each field named for its struct and its C name, and an EQU per #define of a number.',
        f'; Made by tools/agents/structs.py from {TYPES}; do not edit it, run that instead.',
        f'; What each record and field holds is in {TYPES}.',
        '']
    for name, value in defines(text):
        lines.append(f'{name:<23} EQU     {value:0{4 if value < 0x10000 else 8}X}h')
    table = []
    for name, fields in structs:
        body, offsets = [], []
        end = emit_members(lay, fields, name + '_', 0, body, offsets)
        if end < lay.sizes[name]:
            body.append(f'{"":<24}db      ?')
        lines += ['', f'{name:<23} STRUC'] + body + [f'{name:<23} ENDS']
        table.append((name, lay.sizes[name], offsets))
    lines = [ln.rstrip() for ln in lines]
    for k, ln in enumerate(lines):     # TASM reads a leading 0 for a hex number from A-F
        lines[k] = re.sub(r'EQU     ([A-F])', r'EQU     0\1', ln)
    return '\r\n'.join(lines) + '\r\n', table


def outputs(d):
    """{file name in version directory d's source tree: its text}"""
    return {INCLUDE: build(open(os.path.join(source_root(d), TYPES), encoding='latin1').read())[0]}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--version', default=VERSION, help='the version directory')
    ap.add_argument('--check', action='store_true', help='exit 1 if the file is out of date')
    a = ap.parse_args()
    text = outputs(a.version)[INCLUDE]
    path = os.path.join(source_root(a.version), INCLUDE)
    if a.check:
        old = open(path, encoding='latin1', newline='').read() if os.path.exists(path) else ''
        print(f'{INCLUDE} is ' + ('out of date: run structs.py' if old != text else 'up to date'))
        return int(old != text)
    open(path, 'w', encoding='latin1', newline='').write(text)
    print(f'wrote {path}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
