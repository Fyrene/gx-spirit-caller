"""Private reference offsets from NitroFS block boundaries."""
from pathlib import Path
import struct
import sys
from review_texts import listing
from prepare import read_file, unpack

rom=Path(sys.argv[1]).read_bytes()
for path in listing(rom):
    if path.startswith(b'WiFi/') or not path.endswith((b'.LZ5bg',b'.5bg',b'.5pl')):
        continue
    name=path.decode('ascii')
    raw=read_file(rom,name)
    if path.endswith(b'.LZ5bg'):
        raw=unpack(raw)
    size,at,count=struct.unpack_from('<IHH',raw,8)
    assert raw[:4] in (b'NTBG',b'NTPL') and size<=len(raw)
    palette=colors=screen=width=tiles=0
    for _ in range(count):
        tag,length=struct.unpack_from('<4sI',raw,at)
        assert length>=8 and at+length<=size
        if tag==b'PALT' and not palette:
            palette=at+12
            colors=struct.unpack_from('<I',raw,at+8)[0]*2
            assert colors+12<=length
        if tag==b'BGDT' and not screen:
            screen=at+28
            width=raw[at+10]
            n=struct.unpack_from('<I',raw,at+12)[0]
            tiles=screen+((n+3)//4)*4
            assert tiles<=at+length
        at+=length
    assert at==size
    print(len(raw),palette,colors,screen,width,tiles,name)
