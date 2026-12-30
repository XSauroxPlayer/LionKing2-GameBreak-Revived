"""Builds the playable game folder straight from the original CD (Il Re Leone II: Il regno di Simba - GameBreak!,
Disney Interactive 1999): no installer, no mounting, nothing written to Windows.

    python tools/build.py [--disc DISC] [--out game] [--force]

DISC is the CD's contents as a folder (it holds setup/Game and ScenesIT) or its image, .iso or raw .bin; default:
the first .iso or .bin in iso/. The folder gets what the installer's "Maximum" choice would copy (setup/Game and
ScenesIT), plus our ddraw.dll (build it first with build.bat) and ReLeone2Revived.ini. Temporary files go to
scratch/build.
"""
import argparse
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
TMP = ROOT / 'scratch' / 'build'
SEVEN_ZIP = (shutil.which('7z'), r'C:\Program Files\7-Zip\7z.exe', r'C:\Program Files (x86)\7-Zip\7z.exe')
DLL = ROOT / 'wrapper' / 'build' / 'ddraw' / 'Release' / 'ddraw.dll'
INI = ROOT / 'wrapper' / 'ReLeone2Revived.ini'
PE_STAMP = 0x36CA0508           # SPAGIT.exe of this disc (1999-02-16), the build the notes describe
PROGRAM = ('SPAGIT.exe', 'Mss32.dll', 'Smackw32.dll')
SCENES = ('CUB', 'Conga', 'Global', 'Intro', 'Menu', 'Nav', 'Paddle', 'Swamp')
KEEP = (INI.name, 'HiScores.sav')       # the player's files, kept by --force


def disc_folder(disc):
    """The disc's files as a folder: disc itself, or extracted from its image."""
    if disc.is_dir():
        return disc
    seven = next((p for p in SEVEN_ZIP if p and Path(p).exists()), None)
    if not seven:
        sys.exit('7-Zip is needed to read the disc image')
    if disc.suffix.lower() == '.bin':
        iso = TMP / 'disc.iso'
        subprocess.run([sys.executable, str(ROOT / 'tools' / 'bin2iso.py'), str(disc), str(iso)], check=True)
        disc = iso
    out = TMP / 'disc'
    subprocess.run([seven, 'x', '-y', f'-o{out}', str(disc), 'setup/Game', 'ScenesIT'], check=True,
                   stdout=subprocess.DEVNULL)
    return out


def pe_stamp(path):
    d = path.read_bytes()[:0x400]
    pe = struct.unpack_from('<I', d, 0x3C)[0]
    return struct.unpack_from('<I', d, pe + 8)[0]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--disc', type=Path)
    ap.add_argument('--out', type=Path, default=ROOT / 'game')
    ap.add_argument('--force', action='store_true', help='rebuild an existing folder (keeps settings and scores)')
    a = ap.parse_args()

    disc = a.disc or next((p for ext in ('*.iso', '*.bin') for p in sorted((ROOT / 'iso').glob(ext))), None)
    if not disc:
        sys.exit('give --disc (the CD folder or its .iso or .bin image)')
    if not DLL.exists():
        sys.exit(f'{DLL} is missing: run build.bat first')
    out = a.out.resolve()
    if out.exists() and any(out.iterdir()) and not a.force:
        sys.exit(f'{out} exists: use --force to rebuild it')
    shutil.rmtree(TMP, ignore_errors=True)
    TMP.mkdir(parents=True)

    print(f'disc: {disc}')
    src = disc_folder(disc.resolve())
    program, scenes = src / 'setup' / 'Game', src / 'ScenesIT'
    missing = [n for n in PROGRAM if not (program / n).exists()] + [n for n in SCENES if not (scenes / n).is_dir()]
    if missing:
        sys.exit(f'{src} is not the CD of the Italian edition, missing: {", ".join(missing)}')
    stamp = pe_stamp(program / 'SPAGIT.exe')
    if stamp != PE_STAMP:
        print(f'warning: SPAGIT.exe has PE time stamp 0x{stamp:08X}, not 0x{PE_STAMP:08X}: another build')

    keep = {n: (out / n).read_bytes() for n in KEEP if (out / n).exists()}
    if out.exists():
        shutil.rmtree(out)
    out.mkdir(parents=True)
    for n in PROGRAM:
        shutil.copyfile(program / n, out / n)
    shutil.copytree(scenes, out / 'ScenesIT', copy_function=shutil.copyfile)
    shutil.copyfile(DLL, out / 'ddraw.dll')
    shutil.copyfile(INI, out / INI.name)
    for n, data in keep.items():
        (out / n).write_bytes(data)
    shutil.rmtree(TMP)
    files = [p for p in out.rglob('*') if p.is_file()]
    print(f'{out}: {len(files)} files, {sum(p.stat().st_size for p in files) / 1e6:.0f} MB')


if __name__ == '__main__':
    main()
