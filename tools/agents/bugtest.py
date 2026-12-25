"""Instrument: runs tests of the game's own routines in the running game and prints what they log,
for the agents of batch.py's bug_test sweep, which read it to judge the BUG: notes.

    bugtest.py run FILE.C [N ...] [--exe EXE] [--timeout SECONDS]
    bugtest.py notes FILE ...

FILE.C is a test file, `void far Test_1(void)`, `Test_2` and so on after includes of GLOBALS.H and
TRIAL.H (bugtest/TRIAL.H, the helpers). `run` builds WIZARDS.EXE, or --exe's MAGIC.EXE or
ITEMMAKE.EXE, from the source with its main made to call one test in place of its screens, once all
is loaded: WIZARDS.EXE's saved game, or what the main menu or the item editor needs. It runs each
test (all, or those numbered) in a DOSBox-X of its own, on a copy of the game's files, a new game's
Continue save among them. All else is the source as it is, except files of the same name in
instrumented/, which take the place of the source's. What a test logs is printed, and kept in
logs/. Both folders are beside this file in a task directory, else beside the test file. `notes`
lists files' BUG: notes that no CP 1.60 patch fixes.

It works on the source in src/ beside it (a sweep's task directory) or else the repository's.
"""
import argparse
import concurrent.futures as cf
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.dirname(HERE)]
import link  # noqa: E402
from match import DOSBOX_CPU, compile_candidate, setting  # noqa: E402
from version import VERSION, Manifest, source_files  # noqa: E402

TREE = HERE if os.path.isdir(os.path.join(HERE, 'src')) else VERSION
# {executable: (its main's file, the line there the test runs before, its arguments)}
HOOKS = {'WIZARDS.EXE': ('GAME.C', '    spell_of_mastery_winner = -1;\n    Run_Game_Screens();', ''),
         'MAGIC.EXE': ('MAINMENU.C', '    Run_Main_Menu_Until_Quit();\n    Save_Game(', 'JENNY'),
         'ITEMMAKE.EXE': ('ITEMEDIT.C', '    Run_Item_Editor();\n    itemdata_file', '')}
JOBS = 2                            # DOSBox-X at once: several agents test at the same time
DATA_LIMIT = 0xEE00                 # DGROUP past this leaves the game too little stack
NOTE = re.compile(r'(LATENT )?BUG:(.*?)(?=\*/|(?:LATENT )?BUG:|\Z)', re.S)
ROUTINE = re.compile(r'^[a-z][\w *]*?\bfar\s+(\w+)\s*\([^;{]*\)\s*\n\{|^_?(\w+)\s+PROC\b', re.M)
ASM_COMMENT = re.compile(r'^([^;\n]*);(.*)$')


def beside(test, name):
    """The folder name of a test file: in the task directory, else beside the test file."""
    return os.path.join(HERE if TREE == HERE else os.path.dirname(os.path.abspath(test)), name)


def asm_comments(text):
    """An assembly source with each comment, over the lines it runs on, made a C one, and with as
    many lines."""
    out, is_open = [], False
    for ln in text.split('\n'):
        m = ASM_COMMENT.match(ln)
        if is_open and not (m and not m.group(1).strip()):
            out[-1] += ' */'
            is_open = False
        if m:
            ln = m.group(2) if is_open else f'{m.group(1)}/*{m.group(2)}'
            is_open = True
        out.append(ln)
    return '\n'.join(out) + (' */' if is_open else '')


def notes(text, fixed=False):
    """[(line, routine, note text)] of a source's BUG: notes, without those CP 1.60 fixes unless
    fixed. An assembly source's text is given as asm_comments makes it."""
    out = []
    starts = [(m.start(), m.group(1) or m.group(2)) for m in ROUTINE.finditer(text)]
    for m in NOTE.finditer(text):
        body = ' '.join(re.sub(r'\n\s*\*?', ' ', m.group(2)).split())
        if m.group(1) or 'Fixed in CP' in body and not fixed:
            continue
        at = [n for s, n in starts if s < m.start()]
        out.append((text.count('\n', 0, m.start()) + 1, at[-1] if at else '', body))
    return out


def read(path):
    return open(path, encoding='latin1').read().replace('\r\n', '\n')


def file_notes(path, fixed=False):
    text = read(path)
    return notes(asm_comments(text) if path.upper().endswith('.ASM') else text, fixed)


def far_texts(text):
    """The test file with the texts its Log calls hold made far variables, out of DGROUP."""
    texts = []

    def far(m):
        texts.append(m.group(2))
        return f'{m.group(1)}trial_text_{len(texts)}'
    text = re.sub(r'(\bLog(?:_Value|_Long)?\s*\(\s*)((?:"(?:[^"\\\n]|\\.)*"\s*)+)(?=[,)])', far, text)
    lines = [f'static char far trial_text_{k}[] = {s.strip()};' for k, s in enumerate(texts, 1)]
    last = list(re.finditer(r'^#include.*$', text, re.M))[-1].end()
    return text[:last] + '\n' + '\n'.join(lines) + f'\n#line {text.count(chr(10), 0, last) + 2}' + text[last:]


def build(test, root, name):
    """The executable name with the test file in it, under root: (path, None) or (None, what failed)."""
    man, src = Manifest(TREE), os.path.join(root, 'src')
    os.makedirs(src)
    for f, p in source_files(TREE).items():
        shutil.copy(p, os.path.join(src, f))
    extra = beside(test, 'instrumented')
    for f in sorted(os.listdir(extra)) if os.path.isdir(extra) else []:
        if not os.path.exists(os.path.join(src, f.upper())):
            return None, f'instrumented/{f}: no source file of that name'
        shutil.copy(os.path.join(extra, f), os.path.join(src, f.upper()))
        print(f'(instrumented {f} in place of the source\'s)')
    text = read(test)
    if '#include "TRIAL.H"' not in text:
        return None, 'the test file must include GLOBALS.H and then TRIAL.H'
    text = far_texts(text)
    tests = sorted({int(n) for n in re.findall(r'^void far Test_(\d+)\s*\(void\)(?!\s*;)', text, re.M)})
    if not tests:
        return None, 'no `void far Test_1(void)` in the test file'
    cases = ''.join(f'    case {n}: Test_{n}(); break;\n' for n in tests)
    text += '''
void far Run_Trial(void)
{
    int file;
    char digits[4];

    digits[0] = digits[1] = digits[2] = 0;
    file = fopen("TEST.NUM", "rb");
    fread(digits, 1, 2, file);
    fclose(file);
    switch (atoi(digits)) {
''' + cases + '''    }
    Log("test ended\\r\\n");
    Quit_With_Message("test ended     ");
}
'''
    open(os.path.join(src, 'TESTS.C'), 'w', encoding='latin1', newline='\n').write(text)
    shutil.copy(os.path.join(HERE, 'bugtest', 'TRIAL.C'), src)
    helpers = read(os.path.join(HERE, 'bugtest', 'TRIAL.H'))
    open(os.path.join(src, 'TRIAL.H'), 'w', encoding='latin1', newline='\n').write(
        ('' if name == 'WIZARDS.EXE' else '#define NO_GAME\n') + helpers)
    main_file, hook, _ = HOOKS[name]
    game = read(os.path.join(src, main_file))
    if game.count(hook) != 1:
        return None, f'{main_file}: main no longer has the lines the test takes the place of'
    game = game.replace(hook, '    Run_Trial();\n' + hook)
    game = game.replace('#include "GLOBALS.H"', '#include "GLOBALS.H"\nvoid far Run_Trial(void);', 1)
    open(os.path.join(src, main_file), 'w', encoding='latin1', newline='\n').write(game)
    cfg = man.options()
    _, errors = compile_candidate(cfg, root)
    if errors:
        return None, errors[:4000]
    rsp = read(man.link_file(name))
    # after the overlaid objects, or in an executable without overlays after main's
    after = '/o-' if '/o-' in rsp else '..\\build\\DIALOG.OBJ'
    first, _, rest = rsp.partition(after)
    if not first.rstrip().endswith('+') or not rest:
        return None, f'{name}\'s link file: no objects before {after}'
    rsp = first + '..\\build\\TRIAL.OBJ +\n..\\build\\TESTS.OBJ +\n' + after + rest
    path = os.path.join(root, 'TEST.LNK')
    open(path, 'w', encoding='latin1', newline='\r\n').write(rsp)
    exe, msgs = link.link(os.path.join(root, 'build'), name, path, man.macro('LFLAGS', BC='C:'), cfg,
                          man.dates.get(name))
    bad = [ln for ln in msgs.splitlines() if re.match(r'(Error|Fatal|Undefined)', ln.strip())]
    if not exe or bad:
        return None, '\n'.join(bad) or msgs[:2000]
    m = re.search(r':([0-9A-F]{4}) 0000 C=BSSEND', read(exe[:-4] + '.MAP'))
    if m and int(m.group(1), 16) > DATA_LIMIT:
        return None, (f'the test file\'s strings and variables are {int(m.group(1), 16) - DATA_LIMIT} bytes '
                      f'too many for the game\'s data segment: split it into two files, or make big '
                      f'arrays `static ... far`')
    return (exe, tests), None


def png(raw, path):
    """A screen Save_Screen wrote (four planes of 16000 bytes and the palette) as a PNG, doubled."""
    planes, pal = [raw[k * 16000:(k + 1) * 16000] for k in range(4)], raw[64000:64768]
    rows = b''
    for y in range(200):
        row = bytes(planes[x & 3][y * 80 + (x >> 2)] for x in range(320) for _ in (0, 1))
        rows += (b'\0' + row) * 2

    def chunk(kind, data):
        return struct.pack('>I', len(data)) + kind + data + struct.pack('>I', zlib.crc32(kind + data))
    open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', 640, 400, 8, 3, 0, 0, 0))
                           + chunk(b'PLTE', bytes(min(255, (c & 63) * 255 // 63) for c in pal))
                           + chunk(b'IDAT', zlib.compress(rows)) + chunk(b'IEND', b''))


def run_test(exe, n, where, name, logs, timeout):
    """One test in a DOSBox-X of its own: what it logged and how it ended."""
    game = setting('game', {})
    d = os.path.join(where, f't{n}')
    os.makedirs(d)
    for f in os.listdir(game):
        if f.upper().endswith(('.LBX', '.GAM', '.SET', '.MOM')):
            shutil.copy(os.path.join(game, f), d)
    path = os.path.join(d, 'CONFIG.MOM')                # no sound cards
    config = bytearray(open(path, 'rb').read())
    config[2:4] = config[8:10] = b'\0\0'
    open(path, 'wb').write(config)
    shutil.copy(exe, d)
    open(os.path.join(d, 'TEST.NUM'), 'w').write(f'{n:02}')
    open(os.path.join(d, 'GO.BAT'), 'w', newline='\r\n').write(
        f'@echo off\n{os.path.basename(exe)} {HOOKS[os.path.basename(exe)][2]} > OUT.TXT\n')
    cmd = [setting('dosbox', {}), '-silent', '-fastlaunch', '-nogui', '-nomenu', '-defaultconf',
           '-set', 'dosbox memsize=16', '-set', 'sdl output=surface', '-set', 'mixer nosound=true',
           *DOSBOX_CPU, '-c', f'mount d "{d}"', '-c', 'd:', '-c', 'call GO.BAT', '-c', 'exit']
    p = subprocess.Popen(cmd, cwd=d, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    try:
        p.wait(timeout)
        end = 'the game ended'
    except subprocess.TimeoutExpired:
        p.kill()
        p.wait()
        end = f'STOPPED after {timeout} s: it hung, or waits for a key or the mouse'

    def text(f):
        return read(os.path.join(d, f)).strip() if os.path.exists(os.path.join(d, f)) else ''
    log, out = text('TEST.LOG'), text('OUT.TXT')
    if 'test ended' not in log:
        end += ' BEFORE THE TEST DID' + (f', saying: {out[-300:]}' if out else '')
    log = f'{log}\n[{end}]\n'
    for f in sorted(os.listdir(d)):
        if re.fullmatch(r'SCREEN\d\.RAW', f):
            shot = os.path.join(logs, f'{name}-{n}-screen{f[6]}.png')
            png(open(os.path.join(d, f), 'rb').read(), shot)
            log += f'[screen: logs/{os.path.basename(shot)}]\n'
    open(os.path.join(logs, f'{name}-{n}.txt'), 'w', encoding='latin1').write(log)
    return log


def run(a):
    name = os.path.splitext(os.path.basename(a.file))[0]
    logs = beside(a.file, 'logs')
    os.makedirs(logs, exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='bugtest-', ignore_cleanup_errors=True) as tmp:
        built, bad = build(a.file, tmp, a.exe)
        if bad:
            print('NOT BUILT: ' + bad)
            return 1
        exe, tests = built
        for n in sorted(set(a.tests) - set(tests)):
            print(f'NO Test_{n} in the file')
        tests = [n for n in tests if not a.tests or n in a.tests]
        with cf.ThreadPoolExecutor(JOBS) as ex:
            for n, log in zip(tests, ex.map(lambda n: run_test(exe, n, tmp, name, logs, a.timeout), tests)):
                print(f'== Test_{n} (logs/{name}-{n}.txt)\n' + (log if len(log) < 12000 else
                      log[:6000] + '\n... (the rest is in the log)\n' + log[-3000:]))
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('run')
    p.add_argument('file')
    p.add_argument('tests', nargs='*', type=int)
    p.add_argument('--exe', type=str.upper, choices=HOOKS, default='WIZARDS.EXE')
    p.add_argument('--timeout', type=int, default=40, help='seconds a test may take')
    p = sub.add_parser('notes')
    p.add_argument('files', nargs='+')
    a = ap.parse_args()
    if a.cmd == 'run':
        return run(a)
    paths = {f.upper(): p for f, p in source_files(TREE).items()}
    for f in a.files:
        for line, routine, text in file_notes(paths[f.upper()]):
            print(f'{f}:{line} {routine}: {text}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
