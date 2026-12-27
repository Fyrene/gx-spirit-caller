"""Read the actual EUR header word before any host script decoding."""
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import backwards, overlay

rom = Path(sys.argv[1]).read_bytes()
start, _, base, size = struct.unpack_from('<4I',rom,32)
raw = rom[start:start+size]
image = backwards(raw,size+struct.unpack_from('<I',raw,size-4)[0])
ov, effects = overlay(rom,2)

def word(at):
    if not base<=at<=base+len(image)-4 or at%4:
        raise ValueError(hex(at))
    return struct.unpack_from('<I',image,at-base)[0]

roots = [(0x020e0e70,0),(0x020e5c60,0)]
roots.extend(struct.unpack_from('<II',effects,0x022cd090-ov+8*i) for i in range(78))
roots.extend((a,0) for a in (
    0x020ce380,0x020cd040,0x020cd460,0x020f84e0,0x020f85d0,0x020f8700,0x020f87d8,
    0x020f8c60,0x020fb5c0,0x020fb840,0x020fb980,0x020fbd50,0x020fbe60,0x020fc160,
    0x020fd470,0x020fda40,0x020fdb90,0x020fdd80,0x020fe130,0x020f8a40,0x020f8b30,
    0x020c72f0,0x020c78f0))
expected = []
for i,(address,count) in enumerate(roots):
    entries = []
    if address:
        if word(address)!=0xf1000000:
            raise ValueError(('needs scan',i))
        pos = address+4
        while word(pos)!=0xf0000000:
            if len(entries)>=256:
                raise ValueError(i)
            entries.extend([word(pos+4),word(word(pos))])
            pos+=8
    expected.append([i,word(address) if address else 0,count,len(entries)//2,*entries])
for path in sys.argv[2:]:
    actual = [list(map(int,line.split())) for line in Path(path).read_text().splitlines()]
    for row,observed in zip(expected,actual,strict=True):
        if row!=observed:
            raise ValueError((path,row[0]))
    print(path, len(actual), 'roots,',sum(bool(r[1]) for r in actual),'F1,',
          sum(r[3] for r in actual),'part kinds and initial commands')
