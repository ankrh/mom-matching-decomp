"""Sets up and checks the toolchain the tools build with: a pinned DOSBox-X release, a Borland
C++ 3.1 install and the game's files, whose paths it keeps in the repository's untracked
toolchain.json (match_dos.py reads them; environment variables override them).

    setup_toolchain.py setup --borland DIR --game DIR [--dosbox EXE | --dosbox-dir DIR]
    setup_toolchain.py check

setup downloads the pinned DOSBox-X release for 64-bit Windows into --dosbox-dir (default: a
folder beside the repository), checks its SHA-256 and unpacks it, unless --dosbox names a
dosbox-x executable to use instead; then it writes toolchain.json and checks. check confirms that
the capstone module is installed, that each path resolves, that the Borland C++ 3.1 files the tools use and the game's WIZARDS.EXE are
the expected ones (by SHA-256), and that a probe compiles through DOSBox-X to the expected bytes.
"""
import argparse
import importlib.util
import json
import os
import sys
import tempfile
import urllib.request
import zipfile

_here = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [_here, os.path.join(_here, 'matching')]
import match_dos as M  # noqa: E402

DOSBOX_URL = ('https://github.com/joncampbell123/dosbox-x/releases/download/dosbox-x-v2026.12.01/'
              'dosbox-x-vsbuild-win64-2026.12.01-portable.zip')
DOSBOX_SHA256 = '631ec7d088e60695bedf567b02d586fc0d8217b6b144588a3992064200141ab6'
DEFAULT_DOSBOX_DIR = os.path.join(os.path.dirname(os.path.dirname(_here)), 'dosbox-x-2026.12.01')
GAME_FILES = {'WIZARDS.EXE': '83e273105b49ebb758b041c965298e45d491513e448e84ede2c6152232ad4e3d',
              'MAGIC.EXE': 'e9b96da031097fee92d8f00213f7406d5d22003c63e486b7f6394eaa078c3ebb',
              'ITEMMAKE.EXE': '41496cce8b6924d09128e46257d0e2abbd2f050a2b7ca5dcc18a3a9d23ddf7af'}
PROBE = ('#include <dos.h>\nint far F(int a)\n{\n    _AH = 0x4C;\n    geninterrupt(0x67);\n'
         '    asm mov ax, ds\n    return a + 1;\n}\n')
PROBE_CODE = '558becb44ccd678cd88b460640eb005dcb'      # what BCC 3.1 -mm -d -a makes of PROBE


def download_dosbox(folder):
    """Download and unpack the pinned DOSBox-X into folder; the path of its dosbox-x.exe."""
    os.makedirs(folder, exist_ok=True)
    archive = os.path.join(folder, os.path.basename(DOSBOX_URL))
    if not os.path.exists(archive):
        print('downloading', DOSBOX_URL)
        urllib.request.urlretrieve(DOSBOX_URL, archive + '.part')
        os.replace(archive + '.part', archive)
    if M.sha256(archive) != DOSBOX_SHA256:
        raise SystemExit(f'{archive}: not the pinned DOSBox-X release (its SHA-256 differs)')
    with zipfile.ZipFile(archive) as z:
        exe = next(n for n in z.namelist() if n.lower().endswith('/x64/release/dosbox-x.exe'))
        z.extractall(folder)
    return os.path.join(folder, *exe.split('/'))


def check():
    ok = True

    def report(what, problems):
        nonlocal ok
        print(f"{'ok  ' if not problems else 'FAIL'} {what}")
        for p in problems:
            print('     ' + p)
        ok = ok and not problems

    report('Python module capstone',
           [] if importlib.util.find_spec('capstone') else ['not installed: pip install capstone'])
    paths = {}
    for key in M.PATHS:
        try:
            paths[key] = M.setting(key)
        except SystemExit as e:
            report(f'{key} path', [str(e)])
            continue
        report(f'{key} path: {paths[key]}', [] if os.path.exists(paths[key]) else ['not found'])
    if 'borland' in paths:
        report('Borland C++ 3.1 build files', M.file_problems(paths['borland'], M.BUILD_FILES))
        report('Borland C++ 3.1 libraries', M.file_problems(paths['borland'], M.LIBRARY_FILES))
    if 'game' in paths:
        report("the game's files", M.file_problems(paths['game'], GAME_FILES))
    if 'borland' in paths and 'dosbox' in paths and ok:
        with tempfile.TemporaryDirectory() as tmp:
            os.makedirs(os.path.join(tmp, 'src'))
            open(os.path.join(tmp, 'src', 'PROBE.C'), 'w', newline='\r\n').write(PROBE)
            built, err = M.compile_candidate({'bcc': '-mm -d -a'}, tmp, cache=False)
            if err:
                problems = [err]
            else:
                obj = M.Obj(built[0][0])
                code = next(s['data'] for s in obj.segs[1:] if s['class'] == 'CODE').hex()
                problems = [] if code == PROBE_CODE else [f'compiled {code}, expected {PROBE_CODE}']
        report('a probe compiles through DOSBox-X', problems)
    print('toolchain ready' if ok else 'toolchain not ready')
    return 0 if ok else 1


def setup(a):
    settings = json.load(open(M.SETTINGS, encoding='utf-8')) if os.path.exists(M.SETTINGS) else {}
    if a.borland:
        settings['borland'] = os.path.abspath(a.borland)
    if a.game:
        settings['game'] = os.path.abspath(a.game)
    if a.dosbox:
        settings['dosbox'] = os.path.abspath(a.dosbox)
    elif not settings.get('dosbox') or a.dosbox_dir:
        settings['dosbox'] = download_dosbox(os.path.abspath(a.dosbox_dir or DEFAULT_DOSBOX_DIR))
    missing = [k for k in M.PATHS if not settings.get(k) and not os.environ.get(M.PATHS[k])]
    if missing:
        raise SystemExit('give ' + ', '.join('--' + k for k in missing))
    with open(M.SETTINGS, 'w', encoding='utf-8') as f:
        json.dump(settings, f, indent=2)
        f.write('\n')
    print('wrote', M.SETTINGS)
    return check()


def main():
    ap = argparse.ArgumentParser(description=__doc__.split('\n\n')[0])
    sub = ap.add_subparsers(dest='cmd', required=True)
    p = sub.add_parser('setup')
    p.add_argument('--borland', help='the BORLANDC directory of a Borland C++ 3.1 install')
    p.add_argument('--game', help="the folder with the game's WIZARDS.EXE")
    p.add_argument('--dosbox', help='a dosbox-x executable to use instead of downloading one')
    p.add_argument('--dosbox-dir', help='where to download DOSBox-X')
    sub.add_parser('check')
    a = ap.parse_args()
    return setup(a) if a.cmd == 'setup' else check()


if __name__ == '__main__':
    sys.exit(main())
