"""Independent member sizes and CRCs for the direct EUR model tests."""
from pathlib import Path
import hashlib
import struct
import sys

sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prepare import read_file

rom = Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise SystemExit('Expected EUR dump')
from prepare import unpack
import zlib
with Path(sys.argv[2]).open('w',encoding='ascii') as out:
    for name in read_file(rom,'effect',True):
        path='effect/'+name
        data=unpack(read_file(rom,path))
        at=16
        blocks={}
        for i in range(3):
            tag,size=struct.unpack_from('<4sI',data,at)
            blocks[tag]=data[at+8:at+size]
            at+=size
        fat,names,blob=(blocks[t] for t in (b'BTAF',b'BTNF',b'GMIF'))
        q,first,dirs=struct.unpack_from('<IHH',names)
        if at!=len(data) or (first,dirs)!=(0,1):raise ValueError(path)
        for j in range(struct.unpack_from('<I',fat)[0]):
            start,end=struct.unpack_from('<II',fat,4+j*8)
            n=names[q]
            member=names[q+1:q+1+n].decode('ascii')
            if not 0<n<128 or not 0<=start<end<=len(blob) or len(member.split())!=1:raise ValueError(path)
            print('/'+path,'ARC:/'+member,end-start,format(zlib.crc32(blob[start:end]),'x'),file=out)
            q+=1+n
        if names[q]:raise ValueError(path)
