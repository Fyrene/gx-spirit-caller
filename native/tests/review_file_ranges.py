"""List actual file offsets independently of the direct host ROM reader."""
import struct
import sys
from pathlib import Path
from review_texts import listing

rom=Path(sys.argv[1]).read_bytes()
root,_,fat,size=struct.unpack_from('<4I',rom,64)
count,=struct.unpack_from('<H',rom,root+6)
def ids():
    pending=[0]
    while pending:
        f=pending.pop()
        off,fid=struct.unpack_from('<IH',rom,root+8*f)
        i=root+off
        while rom[i]:
            n=rom[i]&127
            if rom[i]&128:
                pending.append(struct.unpack_from('<H',rom,i+1+n)[0]&4095)
                i+=2
            else:
                yield fid
                fid+=1
            i+=1+n

seen=set()
for name,fid in zip(listing(rom),ids(),strict=True):
    assert fid not in seen and 0<=fid<size//8 and b'#' not in name
    seen.add(fid)
    lo,hi=struct.unpack_from('<II',rom,fat+8*fid)
    assert 0<=lo<=hi<=len(rom)
    print(fid,lo,hi,name.decode('ascii'))
assert len(seen)==5152
