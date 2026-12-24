"""Private map fixture, extracted only after checking the complete EUR dump."""
from prepare import Path, hashlib, read_file, unpack, word
import sys

rom = Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest() != Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise SystemExit('Wrong EUR dump')
raw = unpack(read_file(rom, 'Map/Nisi_Atari.LZ5bg'))
offset = raw.index(b'BGDT')
if (len(raw), offset, raw[offset+10], word(raw, offset+12)) != (32056, 540, 2, 8192):
    raise SystemExit('Unexpected area layout')
Path('build/west.bin').write_bytes(raw)
