"""Lays out a version's segment files so that every routine compiles at its address: each file
defines every routine of its segment in address order, and a placeholder (a routine not yet
matched) is padded with zero bytes (`__emit__` of GLOBALS.H's PAD16 and PAD256) to its routine's
exact length. Word alignment (-a) pads a switch table by where it falls, so a routine can match
only at its own address.

    layout_dos.py EXE [--version DIR] [FILE...]

EXE is the executable whose segments the files hold. Each FILE (default: the C files
matches.json lists for EXE and no other, and those named for its segments that it lists for none,
such as a new S80330.C; a file several build is laid out for the one FILE is given with) is laid out in
place; a matched routine whose
compiled length is not its length in the executable is reported, and the routines after it are
left where they fall. An inventory entry inside a matched routine's compiled extent is taken to be
part of it and gets no placeholder, as does one shorter than the shortest routine BCC compiles,
which is left to the routine before it; a matched routine counts even where the inventory does
not list it, and a placeholder where it does not (an entry an earlier inventory found) is removed.
"""
import argparse
import os
import re
import sys
import tempfile

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.dirname(_here)]
from match_dos import DEF, FILL, Obj, compile_candidate, game_exe, signature, types  # noqa: E402
from version_dos import (HEADER, PREFIX, VERSION, Manifest, Symbols, exe_name, fun_name,  # noqa: E402
                         source_files, version_path)
NAMED = re.compile(r'^[A-Za-z_][^;(]*\b([A-Za-z_]\w*)\s*\(')
LEADING = re.compile(r'^\s*(/\*|\*|#pragma)|\*/\s*$')
MIN_PLACEHOLDER = 5      # push bp; mov bp, sp; pop bp; retf: the shortest routine BCC compiles


def spans(inv):
    """{frame base: (start, end, routine entries)} of the inventory's code segments. Without a
    segment table (Resident) a segment runs from its frame to the next frame: its code is taken to
    start at its first routine, and it may end up to 15 bytes past the next frame (no_table)."""
    from resolve_dos_overlays import Resident
    out = {}
    for _k, base, start, end, _ovl in inv.segs:
        entries = sorted(a for a in inv.routines if start <= a < end)
        if isinstance(inv.ov, Resident) and entries:
            start = entries[0]
        out[base] = (start, end, entries)
    return out


_no_table = {}


def no_table(exe):
    """Whether exe (a path) has no segment table, as ITEMMAKE.EXE has none."""
    if exe not in _no_table:
        from resolve_dos_overlays import Overlays
        try:
            Overlays(exe)
            _no_table[exe] = False
        except ValueError:
            _no_table[exe] = True
    return _no_table[exe]


def definitions(lines, where):
    """[(name, address, first line, line of the closing brace)] in file order: each routine
    defined at its address in where ({name: file offset}), else at the one its FUN_ name gives."""
    out = []
    for i, l in enumerate(lines):
        m = NAMED.match(l)
        if not m or l.rstrip().endswith(';'):
            continue
        at = where.get(m.group(1))
        if at is None:
            f = DEF.match(l)
            if not f:
                continue
            at = int(f.group(2), 16)
        j = i
        while lines[j].rstrip() != '}':
            j += 1
        out.append((m.group(1), at, i, j))
    return out


def fill_lines(n):
    """Statements that emit n zero bytes, at most 256 a statement (BCC runs out of memory on
    much more)."""
    out = ['    __emit__(PAD256);'] * (n // 256)
    n %= 256
    if n:
        parts = ['PAD16'] * (n // 16) + ['0'] * (n % 16)
        out.append('    __emit__(' + ', '.join(parts) + ');')
    return out


class LayoutError(Exception):
    """A segment file that does not compile."""


def build(text, mom_h, name, bcc, headers=None):
    """Compile one segment file; {public: (offset, length)} of its code, in offset order.
    headers: {file name: text} of the headers beside GLOBALS.H."""
    with tempfile.TemporaryDirectory() as tmp:
        os.makedirs(os.path.join(tmp, 'src'))
        open(os.path.join(tmp, 'src', name), 'w', encoding='latin1', newline='\n').write(text)
        open(os.path.join(tmp, 'src', HEADER), 'w', encoding='latin1', newline='\n').write(mom_h)
        for h, htext in (headers or {}).items():
            open(os.path.join(tmp, 'src', h), 'w', encoding='latin1', newline='\n').write(htext)
        built, err = compile_candidate({'bcc': bcc}, tmp)
        if err:
            raise LayoutError(f'{name}: {err}')
        obj = Obj(built[0][0])
    code = {k for k, s in enumerate(obj.segs) if s and s['class'] == 'CODE'}
    assert len(code) == 1, name
    size = len(obj.segs[next(iter(code))]['data'])
    pubs = sorted((o, n.lstrip('_')) for n, s, o, _l in obj.pubs if s in code)
    out = {}
    for k, (o, n) in enumerate(pubs):
        out[n] = (o, (pubs[k + 1][0] if k + 1 < len(pubs) else size) - o)
    return out


def lay_out(text, mom_h, name, start, end, entries, matched, bcc, exe, where, exact_end=True,
            headers=None):
    """`text` (LF line ends) laid out; also the problems found, as lines. exe: the executable's
    name; where: {routine name: file offset} there (Symbols). Without exact_end (no segment
    table), the last routine may run up to 15 bytes past `end`, the next frame."""
    lines = [l for l in text.split('\n') if not FILL.match(l)]
    for n, _at, i, j in definitions(lines, where):     # a placeholder is defined as GLOBALS.H declares it
        if n not in matched and [l.strip() for l in lines[i + 1:j + 1]] == ['{', '}'] \
                and types(lines[i]) != types(signature(n, mom_h)):
            lines[i] = signature(n, mom_h)
    for n, at, i, j in reversed(definitions(lines, where)):   # placeholders the inventory dropped
        if n not in matched and at not in entries and \
                all(FILL.match(l) for l in lines[i + 2:j]) and lines[i + 1].strip() == '{':
            del lines[i:j + 1 + (j + 1 < len(lines) and not lines[j + 1].strip())]
    have = definitions(lines, where)
    sizes = build('\n'.join(lines), mom_h, name, bcc, headers)
    problems = []
    inside = set()                      # inventory entries within a matched routine
    for n, at, _i, _j in have:
        if n in matched:
            inside |= {e for e in entries if at < e < at + sizes[n][1]}
    defined = {at for _n, at, _i, _j in have}
    entries = sorted((set(entries) - inside) | defined)     # the file may know a routine more
    ends = entries[1:] + [end]
    entries = [e for e, nxt in zip(entries, ends) if e in defined or nxt - e >= MIN_PLACEHOLDER]
    named = {v: k for k, v in where.items()}
    for at in sorted(set(entries) - defined, reverse=True):     # insert the missing routines
        n = named.get(at) or fun_name(exe, at)    # a name symbols.json gives it: callers use it
        later = [d for d in definitions(lines, where) if d[1] > at]
        if later:
            i = later[0][2]
            while i > 0 and LEADING.search(lines[i - 1]):
                i -= 1
        else:
            i = len(lines)
            while i > 0 and not lines[i - 1].strip():
                i -= 1
        lines[i:i] = [signature(n, mom_h), '{', '}', '']
    order = [d[1] for d in definitions(lines, where)]
    if order != sorted(order):
        problems.append('routines are not in address order')
        return '\n'.join(lines), problems
    for _ in range(6):                  # pad each placeholder; jumps may grow, so repeat
        sizes = build('\n'.join(lines), mom_h, name, bcc, headers)
        defs = definitions(lines, where)
        changed = False
        for n, at, i, j in reversed(defs):
            nxt = next((e for e in entries if e > at), end)
            want = nxt - at
            if n in matched or at not in entries:
                continue
            have_fill = sum(fill_size(l) for l in lines[i:j] if FILL.match(l))
            need = want - sizes[n][1] + have_fill
            if need < 0:
                problems.append(f'{n}: its placeholder is {sizes[n][1] - have_fill} bytes, '
                                f'longer than the routine ({want})')
                need = 0
            if need != have_fill:
                body = [l for l in lines[i:j] if not FILL.match(l)]
                lines[i:j] = body + fill_lines(need)
                changed = True
        if not changed:
            break
    sizes = build('\n'.join(lines), mom_h, name, bcc, headers)
    for n, at, _i, _j in definitions(lines, where):
        if sizes[n][0] != at - start:
            problems.append(f'{n} compiles at +0x{sizes[n][0]:X}, the executable has it at '
                            f'+0x{at - start:X}')
            break
    for n, at, _i, _j in definitions(lines, where):
        if n in matched:
            nxt = next((e for e in entries if e > at), None)
            if nxt is None and not exact_end:     # it ends within 15 bytes past the next frame
                if not 0 <= sizes[n][1] - (end - at) < 16:
                    problems.append(f'{n} (matched) compiles to {sizes[n][1]} bytes; the next '
                                    f'frame is {end - at} bytes on')
                continue
            nxt = end if nxt is None else nxt
            if sizes[n][1] != nxt - at:
                problems.append(f'{n} (matched) compiles to {sizes[n][1]} bytes; the executable '
                                f'gives it {nxt - at}')
    return '\n'.join(lines), problems


def fill_size(line):
    inner = line[line.index('(') + 1:line.rindex(')')]
    return sum({'PAD256': 256, 'PAD16': 16, '0': 1}[p.strip()] for p in inner.split(','))




_spans = {}


def segment_spans(exe):
    """spans() of the executable's inventory, built once per executable."""
    if exe not in _spans:
        from match_dos import derived

        def compute():
            from inventory_dos import Inventory
            inv = Inventory(exe)
            inv.run()
            return {str(b): v for b, v in spans(inv).items()}
        import resolve_dos_overlays
        deps = [os.path.join(os.path.dirname(_here), 'inventory_dos.py'), os.path.abspath(__file__),
                resolve_dos_overlays.__file__]
        _spans[exe] = {int(b): (s, e, entries) for b, (s, e, entries) in
                       derived('spans', exe, deps, compute).items()}
    return _spans[exe]


def lay_out_file(name, text, version, exe):
    """lay_out() for segment file `name` of `version` in exe (a path), with `text` as its source
    (LF line ends) and the version's GLOBALS.H and matches.json. The file's segment is the one its
    matched routines lie in, else the one its name gives (a file nothing of is matched yet)."""
    man, x = Manifest(version), exe_name(exe)
    syms = Symbols(os.path.join(version, 'symbols.json'))
    mom_h = open(version_path(version, HEADER), encoding='latin1').read().replace('\r\n', '\n')
    headers = {f: open(p, encoding='latin1').read().replace('\r\n', '\n')
               for f, p in source_files(version).items()
               if f.upper().endswith('.H') and f.upper() != HEADER}
    spans = segment_spans(exe)
    base = {f.upper(): b for f, b in man.file_segments(x, syms, spans).items()}.get(name.upper())
    if base is None:
        m = re.fullmatch(re.escape(PREFIX[x]) + r'([0-9A-F]{5})\.C', name.upper())
        if not m or int(m.group(1), 16) not in spans:
            raise SystemExit(f'{name}: no segment of {x} holds its routines or has its name')
        base = int(m.group(1), 16)
    start, end, entries = spans[base]
    matched = set(man.names(x, name))
    where = {n: v for (k, v), n in syms.of(x).items() if k == 'code'}
    return lay_out(text, mom_h, name, start, end, entries, matched, man.bcc, x, where,
                   exact_end=not no_table(exe), headers=headers)


def main():
    p = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    p.add_argument('exe')
    p.add_argument('--version', default=VERSION)
    p.add_argument('files', nargs='*')
    a = p.parse_args()
    a.exe = game_exe(a.exe)
    lead = PREFIX[exe_name(a.exe)]
    man, x = Manifest(a.version), exe_name(a.exe)
    alone = {f for f in man.files(x) if f.upper().endswith('.C') and
             not any(f in man.files(e) for e in man.exes() if e != x)}
    files = a.files or sorted(alone | {f for f in source_files(a.version) if re.match(lead + r'[0-9A-F]{5}\.C$', f)
                                       and not any(f in man.files(e) for e in man.exes())})
    bad = 0
    for f in files:
        path = version_path(a.version, f, a.exe)
        raw = open(path, encoding='latin1', newline='').read()
        try:
            text, problems = lay_out_file(f, raw.replace('\r\n', '\n'), a.version, a.exe)
            if '\r\n' in raw:
                text = text.replace('\n', '\r\n')
        except LayoutError as e:
            text, problems = raw, [str(e)]
        if text != raw:
            open(path, 'w', encoding='latin1', newline='').write(text)
        print(f'{f}: ' + ('laid out' if not problems else '; '.join(problems)))
        bad += bool(problems)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
