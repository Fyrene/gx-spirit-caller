"""Prepare only private data used by the direct Linux and PE resource tests."""
import hashlib
from pathlib import Path
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from duel_data import pack
from events import sound_ranges
from prepare import read_file, word


def main(path, solo=None):
    rom = Path(path).read_bytes()
    expected = Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]
    if hashlib.sha1(rom).hexdigest() != expected:
        raise SystemExit('Expected EUR dump')
    if solo is not None:
        # Keep the older test packs untouched. Never write into a previous session.
        solo.mkdir(parents=True)
        pack(rom, directory=solo)
        sound_ranges(rom, read_file, word, directory=solo)
        del rom
        subprocess.run([sys.executable, '-B', 'script_pack.py', path, '--credits',
                        solo/'pc-scripts.bin'], check=True)
        return
    Path('build').mkdir(exist_ok=True)
    pack(rom)
    sound_ranges(rom, read_file, word)
    del rom
    subprocess.run([sys.executable, '-B', 'script_pack.py', path], check=True)
    subprocess.run([sys.executable, '-B', 'tests/archive_inventory.py', path,
                    'build/archive-check.txt'], check=True)


if __name__ == '__main__':
    if len(sys.argv) == 4 and sys.argv[2] == '--solo':
        main(sys.argv[1], Path(sys.argv[3]))
    elif len(sys.argv) == 2:
        main(sys.argv[1])
    else:
        raise SystemExit('prepare_duel.py EUR.nds [--solo new-directory]')
