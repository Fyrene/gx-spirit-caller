"""Private raw NTTX fixtures. No pixel values come from the PC renderer."""
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prepare import read_file
rom=Path(sys.argv[1]).read_bytes()
ids=read_file(rom,'bin/CARD_IntID.bin')
assert set(struct.unpack('<3040H',ids))==set(range(1460))
offsets=read_file(rom,'card/CARD_5tx128_idx.bin')
table=struct.unpack('<1461I',offsets)
data=read_file(rom,'card/CARD_5tx128.bin')
assert table[0]==0 and table[-1]==len(data)
for a,b in zip(table,table[1:]):
    row=data[a:b]
    assert row[:4]==b'NTTX' and row[16:20]==b'PALT' and row[-6164:-6160]==b'IMGE'
    assert len(row)==16+struct.unpack_from('<I',row,20)[0]+6164
Path(sys.argv[2]).write_bytes(ids+offsets+data)
