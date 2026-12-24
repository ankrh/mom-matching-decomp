"""Writes a version's overview (project.json's `overview`, in the version's directory), one HTML
page: every source file by its program folder, with its opening comment, and each of its routines
with what it does (the first sentence of the comment just above its definition, or after its
prototype line in an assembly file), the comments in it that begin `BUG:` or `LATENT BUG:`, the
`Changed in ...:` sentences that end its comment (what a later version does instead), and,
folded, the routines it calls and those that call it. The page is overview.html with the
data filled in; it is made from the source alone, and nothing in it is written by hand.

    overview.py [--version DIR] [--check]

--check writes nothing and exits 1 when either file on disk is not the one the source gives.
"""
import argparse
import json
import os
import re
import sys

_here = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, _here)
from version import symbols_path, EXES, PROJECT, SHARED_DIR, SOURCE_DIR, VERSION, Manifest, Symbols, version_path  # noqa: E402

NAME = PROJECT.get('overview', 'index.html')
PAGE = os.path.join(_here, 'overview.html')
MARK = re.compile(r'\b(LATENT )?BUG:\s*')
CHANGED = re.compile(r'Changed in [^:]*?\([^)]*\): .*?(?= Changed in [^:]*?\([^)]*\): | (?:LATENT )?BUG: |$)')
SEGMENT = re.compile(r'^Segment at file offset 0x[0-9A-F]+(?:, written in assembly \([^)]*\))?[.:]\s*')


def read(path):
    return open(path, encoding='latin1').read().replace('\r\n', '\n')


def first_sentence(text, name):
    """The first sentence of a comment's text, without a leading `NAME:` and the one- to
    three-word category the matching phase's comments put after it (`FUN_0F19E: palette.`)."""
    text = re.sub(r'\s+', ' ', text).strip()
    m = re.match(r'(?:_?' + re.escape(name) + r'|FUN_\w+):\s*', text)
    if m:
        text = text[m.end():]
        c = re.match(r'([^.]{1,40})\.\s+', text)
        if c and len(c.group(1).split()) <= 3:
            text = text[c.end():]
    m = re.match(r'(.+?[.!?])(?=\s+[A-Z(`"]|\s*$)', text)
    return (m.group(1) if m else text)[:400]


def c_comment_above(lines, i):
    """The text of the C comment ending just above line i (#pragma lines between skipped)."""
    j = i - 1
    while j >= 0 and lines[j].startswith('#pragma'):
        j -= 1
    if j < 0 or not lines[j].rstrip().endswith('*/'):
        return ''
    k = j
    while k >= 0 and '/*' not in lines[k]:
        k -= 1
    if k < 0:
        return ''
    body = '\n'.join(lines[k:j + 1])
    body = re.sub(r'/\*|\*/', '', body)
    return '\n'.join(re.sub(r'^\s*\*?', '', ln) for ln in body.split('\n'))


def asm_comment_above(lines, i, name):
    """The prototype and the description of the assembly routine name defined at line i: from the
    `;` comment holding its prototype (`... name(...)`, perhaps over several lines), searched for
    upward as far as the routine before; the description is the comment's first paragraph without
    the prototype, and then the whole comment without it. A routine with no such comment (a LABEL)
    takes its line's own comment and the comment lines that go on from it."""
    j = i - 1
    while j >= 0 and not re.search(r'\b' + re.escape(name) + r'\s*\(', lines[j]) \
            and not re.search(r'\bENDP\b', lines[j], re.I):
        j -= 1
    if j < 0 or not lines[j].lstrip().startswith(';') or re.search(r'\bENDP\b', lines[j], re.I):
        own = lines[i].split(';', 1)
        text = [own[1].strip()] if len(own) > 1 else ['']
        # a comment that goes on in the lines below, or beside the routine's USES
        while text[0] and i + 1 < len(lines) and re.match(r'\s*(USES\b[^;]*)?;', lines[i + 1], re.I):
            i += 1
            text.append(lines[i].split(';', 1)[1].strip())
        return '', ' '.join(text).strip(), ''
    k = j
    while k > 0 and lines[k - 1].lstrip().startswith(';'):
        k -= 1
    e = j
    while e + 1 < len(lines) and lines[e + 1].lstrip().startswith(';'):
        e += 1
    block = [ln.lstrip()[1:].strip() for ln in lines[k:e + 1]]
    p0 = j - k
    p1 = p0
    while p1 < len(block) - 1 and ')' not in block[p1]:
        p1 += 1
    proto = ' '.join(block[p0:p1 + 1])
    rest = block[:p0] + block[p1 + 1:]
    paras, cur = [], []
    for ln in rest + ['']:
        if ln:
            cur.append(ln)
        elif cur:
            paras.append(' '.join(cur))
            cur = []
    return proto, (paras[0] if paras else ''), ' '.join(paras)


def opening_comment(text, asm, routines):
    """A file's opening comment, without the paragraphs that list its routines."""
    lines = text.split('\n')
    if asm:
        block = []
        for ln in lines:
            if not ln.startswith(';'):
                break
            block.append(re.sub(r'[\x80-\xff]+', ' ', ln[1:]).strip())     # no box-drawing
    else:
        if not text.startswith('/*'):
            return ''
        end = next((k for k, ln in enumerate(lines) if '*/' in ln), 0)
        block = [re.sub(r'^\s*\*?\s?', '', ln) for ln in
                 re.sub(r'/\*|\*/', '', '\n'.join(lines[:end + 1])).split('\n')]
    paras, cur = [], []
    for ln in block + ['']:
        if ln.strip():
            cur.append(ln.strip())
        elif cur:
            paras.append(cur)
            cur = []
    entry = re.compile(r'(\w+):')
    keep = [p for p in paras if not any((m := entry.match(ln)) and (m.group(1) in routines
                                         or m.group(1).startswith('FUN_')) for ln in p)]
    return '\n\n'.join(' '.join(p) for p in keep)


def scan(path, names):
    """{routine: (declaration, description, body)} for the routines of names that the file at path
    defines, and the file's opening comment."""
    text = read(path)
    lines = text.split('\n')
    asm = path.upper().endswith('.ASM')
    starts = []
    for i, ln in enumerate(lines):
        if asm:
            m = re.match(r'_?(\w+)\s+(?:PROC|LABEL)\b', ln, re.I)
        else:
            code = re.sub(r'/\*.*?(?:\*/|$)', '', ln)
            m = re.match(r'[A-Za-z_][^;(]*?\b(\w+)\s*\([^;]*$', code)
        if m and m.group(1) in names and all(m.group(1) != n for _, n in starts):
            starts.append((i, m.group(1)))
    out = {'': bugs(lines, asm, starts)}
    for k, (i, n) in enumerate(starts):
        end = starts[k + 1][0] if k + 1 < len(starts) else len(lines)
        if asm:
            proto, desc, whole = asm_comment_above(lines, i, n)
            end = next((j for j in range(i + 1, end) if re.match(r'(\w+)?\s+ENDP\b', lines[j], re.I)), end)
            body = '\n'.join(re.sub(r';.*', '', ln) for ln in lines[i:end])
        else:
            proto = lines[i].strip()
            desc = whole = c_comment_above(lines, i)
            body = re.sub(r'/\*.*?\*/', '', '\n'.join(lines[i:end]), flags=re.S)
            body = re.sub(r'"(?:\\.|[^"\\])*"', '', body)
        out[n] = (proto, first_sentence(desc, n) if desc.strip() else '', body, changes(whole))
    return out, opening_comment(text, asm, names)


def changes(text):
    """The `Changed in ...:` sentences that end a routine's comment, each to the next or the end."""
    text = re.sub(r'\s+', ' ', text).strip()
    return [m.group(0).strip() for m in CHANGED.finditer(text)]


def c_comment_open(text, opened):
    """Whether a C comment is open at the end of text, given whether one was at its start."""
    for tok in re.findall(r'/\*|\*/', text):
        opened = tok == '/*' if not opened else tok != '*/'
    return opened


def bugs(lines, asm, starts):
    """[(routine or '', latent, text)] of the BUG: and LATENT BUG: comments of a file's lines,
    starts its routines' (line, name). A comment just above a routine is that routine's."""
    out = []
    opened = False                              # a C comment is open where the line starts
    for i, ln in enumerate(lines):
        m = MARK.search(ln)
        was, opened = opened, c_comment_open(ln, opened) if not asm else False
        if not m or (';' not in ln[:m.start()] if asm else not c_comment_open(ln[:m.start()], was)):
            continue
        if asm:
            text = [ln[m.end():]]
            col = ln.index(';')                 # a note goes on in the lines whose ; lines up with it
            j = i + 1
            while j < len(lines) and lines[j].lstrip().startswith(';') and lines[j].lstrip()[1:].strip() \
                    and not MARK.search(lines[j]) and lines[j].index(';') == col:
                text.append(lines[j].lstrip()[1:].strip())
                j += 1
            end = j - 1
        else:
            rest = ln[m.end():]
            text, j = [], i
            while '*/' not in rest and j + 1 < len(lines):
                text.append(rest)
                j += 1
                rest = re.sub(r'^\s*\*(?!/)\s?', '', lines[j])
            text.append(rest.split('*/')[0])
            end = j
        text = re.sub(r'\s+', ' ', ' '.join(text)).strip()
        after = next(((s, n) for s, n in starts if s > end), None)
        between = lines[end + 1:after[0]] if after else ['x']
        if after and all(not b.strip() or b.startswith('#pragma') or b.lstrip().startswith((';', '/*', '*'))
                         for b in between):
            routine = after[1]
        else:                                   # inside the routine before it, else at file scope
            s, routine = next(((s, n) for s, n in reversed(starts) if s <= i), (0, ''))
            close = re.compile(r'\w+\s+ENDP\b', re.I) if asm else re.compile(r'}')
            if routine and any(close.match(b) for b in lines[s:i]):
                routine = ''
        out.append((routine, bool(m.group(1)), text))
    return out


def gather(d):
    """What both files are made from: the files and their routines, each routine's home files,
    the routines, their (declaration, description, body), the files' opening comments, their bug
    comments, and the symbols."""
    man, syms = Manifest(d), Symbols(symbols_path(d))
    files = {}                                  # file: its routines, in any executable
    for exe in EXES:
        for f in man.files(exe):
            files.setdefault(f, [])
            for n in man.names(exe, f):
                if n not in files[f]:
                    files[f].append(n)
    builds = {f: sum(1 for exe in EXES if f in man.files(exe)) for f in files}
    files = dict(sorted(files.items(), key=lambda kv: (-builds[kv[0]], kv[0])))  # shared first
    homes = {}                                  # routine: the files that define it, home first
    for f in files:
        for n in files[f]:
            homes.setdefault(n, []).append(f)
    routines = set(homes)
    info, heads, marks = {}, {}, {}
    for f in files:
        found, heads[f] = scan(version_path(d, f), set(files[f]))
        marks[f] = found.pop('')
        for n, v in found.items():
            if homes[n][0] == f:
                info[n] = v
    return files, homes, routines, info, heads, marks, syms


def call_graph(parts):
    """{routine: the other routines its body names}, from gather()'s parts."""
    files, homes, routines, info, heads, marks, syms = parts
    word = re.compile(r'\b_?(\w+)\b')
    return {n: {m.group(1) for m in word.finditer(v[2]) if m.group(1) in routines and m.group(1) != n}
            for n, v in info.items()}


def split(d, parts):
    """gather()'s parts with each routine that several files define, but not all with the same
    code, split into one routine per code, keyed `name@home file`; a call to such a name goes to
    the one in the caller's file, else in an executable the caller's file builds into."""
    files, homes, routines, info, heads, marks, syms = parts
    man, scanned = Manifest(d), {}
    def found(f):
        if f not in scanned:
            scanned[f] = scan(version_path(d, f), set(files[f]))[0]
        return scanned[f]
    key = {}                                    # (name, file): its key
    nhomes, ninfo = {}, {}
    for n, fs in homes.items():
        groups = []                             # [(code, [files])]
        for f in fs:
            code = re.sub(r'\s+', ' ', found(f).get(n, ('', '', ''))[2]).strip() if len(fs) > 1 else ''
            g = next((g for g in groups if g[0] == code), None)
            if g:
                g[1].append(f)
            else:
                groups.append((code, [f]))
        for code, gfs in groups:
            k = n if len(groups) == 1 else f'{n}@{gfs[0]}'
            nhomes[k] = gfs
            ninfo[k] = info[n] if gfs[0] == fs[0] else found(gfs[0])[n]
            for f in gfs:
                key[(n, f)] = k
    nfiles = {f: [key[(n, f)] for n in ns] for f, ns in files.items()}
    nmarks = {f: [(key.get((n, f), n), latent, text) for n, latent, text in ms] for f, ms in marks.items()}
    exes = {f: {e for e in EXES if f in man.files(e)} for f in files}
    byname = {}
    for k in nhomes:
        byname.setdefault(k.split('@')[0], []).append(k)
    word = re.compile(r'\b_?(\w+)\b')
    calls = {}
    for k, v in ninfo.items():
        f = nhomes[k][0]
        out = set()
        for m in word.finditer(v[2]):
            ks = byname.get(m.group(1))
            if not ks:
                continue
            pick = next((c for c in ks if f in nhomes[c]), None) or \
                next((c for c in ks if any(exes[f] & exes[g] for g in nhomes[c])), ks[0])
            if pick != k:
                out.add(pick)
        calls[k] = out
    return (nfiles, nhomes, set(nhomes), ninfo, heads, nmarks, syms), calls


def build(d, parts=None):
    """The overview page's text."""
    parts, graph = split(d, parts or gather(d))
    files, homes, routines, info, heads, marks, syms = parts
    calls = {n: sorted(cs, key=str.lower) for n, cs in graph.items()}
    callers = {n: [] for n in routines}
    for n in sorted(calls, key=str.lower):
        for c in calls[n]:
            callers[c].append(n)
    man, src = Manifest(d), os.path.join(d, SOURCE_DIR)
    data = []
    def place(f):                                       # a folder's own files before its subfolders
        parts = os.path.relpath(version_path(d, f), src).replace(os.sep, '/').lower().split('/')
        return parts[0], len(parts) > 2, parts
    for f in sorted(files, key=place):
        bugs = {}
        for n, latent, text in marks[f]:
            if not n or homes.get(n, [f])[0] == f:      # a copy's note is listed at its home
                bugs.setdefault(n, []).append({'latent': latent, 'text': text})
        rs = []
        for n in files[f]:
            if homes[n][0] != f:
                rs.append({'n': n, 'copy': homes[n][0]})
            else:
                rs.append({'n': n, 'd': info.get(n, ('', '', ''))[1], 'b': bugs.get(n, []),
                           'c': calls.get(n, []), 'k': callers.get(n, [])})
                if info.get(n, ('', '', '', []))[3]:
                    rs[-1]['x'] = info[n][3]
        head = SEGMENT.sub('', heads[f] or '')
        where = os.path.relpath(version_path(d, f), src).replace(os.sep, '/').split('/')[:-1] or ['']
        data.append({'f': f, 'path': os.path.relpath(version_path(d, f), d).replace(os.sep, '/'),
                     'folder': where[0], 'sub': '/'.join(where[1:]),
                     'progs': [e for e in EXES if f in man.files(e)],
                     'head': head[:1].upper() + head[1:], 'b': bugs.get(None, []) + bugs.get('', []), 'r': rs})
    groups = [SHARED_DIR] + [os.path.splitext(e)[0].lower() for e in EXES]
    name = os.path.basename(os.path.normpath(d))
    release = PROJECT.get('release') if os.path.normcase(os.path.abspath(d)) == os.path.normcase(VERSION) else None
    title = f'{PROJECT["game"]} {release}' if release else f'{PROJECT["game"]} ({name})'
    title += ': routines and bugs'
    return (read(PAGE).replace('__TITLE__', title).replace('__GROUPS__', json.dumps(groups))
            .replace('__DATA__', json.dumps(data, separators=(',', ':'))))


def outputs(d):
    """{file name in the version's directory: its text}"""
    return {NAME: build(d)}


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    ap.add_argument('--version', default=VERSION, help='the version directory')
    ap.add_argument('--check', action='store_true', help='exit 1 if a file is out of date')
    a = ap.parse_args()
    stale = 0
    for name, text in outputs(a.version).items():
        path = os.path.join(a.version, name)
        if a.check:
            old = read(path) if os.path.exists(path) else ''
            stale += old != text
            print(f'{name} is ' + ('out of date: run overview.py' if old != text else 'up to date'))
            continue
        open(path, 'w', encoding='latin1', newline='\n').write(text)
        print(f'wrote {path}')
    return 1 if stale else 0


if __name__ == '__main__':
    sys.exit(main())
