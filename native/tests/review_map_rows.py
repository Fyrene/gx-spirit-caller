"""Private overlay 11 tables and hit maps in pointer-table order."""
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay
from prepare import read_file, unpack

rom=Path(sys.argv[1]).read_bytes()
base,ov=overlay(rom,11)
out=sys.stdout.buffer
out.write(ov[0x021d3034-base:0x021d3591-base])
for address in struct.unpack_from('<6I',ov,0x021d38e8-base):
    assert base<=address<base+len(ov)
    name=ov[address-base:ov.index(0,address-base)]
    raw=unpack(read_file(rom,name.lstrip(b'/').decode('ascii'),ignore_case=True))
    at=struct.unpack_from('<H',raw,12)[0]
    assert raw[at:at+4]==b'PALT'
    at+=struct.unpack_from('<I',raw,at+4)[0]
    assert raw[at:at+4]==b'BGDT'
    size=struct.unpack_from('<I',raw,at+12)[0]
    out.write(struct.pack('<4I',len(raw),at+28,at+28+((size+3)&~3),raw[at+10]))
    out.write(raw)
