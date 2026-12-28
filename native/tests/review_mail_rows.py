"""Private index and text oracle, using the paths stored in overlay 15."""
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay
from prepare import read_file
rom=Path(sys.argv[1]).read_bytes()
base,data=overlay(rom,15)
letters=data[0x021b5b0c-base:0x021b5b0c-base+6]
assert letters==b'JEGFIS'
table=struct.unpack_from('<3I',data,0x021b5cbc-base)
names=[data[a-base:data.index(0,a-base)] for a in table]
with Path(sys.argv[2]).open('wb') as out:
    for code in letters:
        for path in names:
            blob=read_file(rom,path[1:].replace(b'#',bytes([code])).decode(),ignore_case=True)
            out.write(struct.pack('<I',len(blob)))
            out.write(blob)
