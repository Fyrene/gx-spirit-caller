"""Private reference for Ov000_CmdBustupSet from overlay 0 and NitroFS."""
from pathlib import Path
import struct
import sys
from review_sprites import nitro
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

rom=Path(sys.argv[1]).read_bytes()
base,data=overlay(rom,0)
def string(addr):
    return data[addr-base:data.index(0,addr-base)]

formats=list(map(string,struct.unpack_from('<8I',data,0x021b5744-base)))
suffix=[string(0x021b68cc),string(0x021b68c8)]
files={k.lower():v for k,v in nitro(rom,(b'ncer',b'nanr',b'ncgr',b'nclr')) if k.startswith(b'Bustup/')}
seen=set()
with Path(sys.argv[2]).open('wb') as out:
    for language in range(6):
        for person in range(-1,97):
            i=person if 0<=person<=95 else 0
            names=[fmt%(i,suffix[language!=0]) for fmt in formats[4:]] if i==55 else [fmt%i for fmt in formats[:4]]
            for path in names:
                name=path.lower()
                assert len(name)<64
                out.write(name.ljust(64,b'\0'))
                if not i:
                    continue
                seen.add(name)
                blob=files[name]
                out.write(struct.pack('<I',len(blob)))
                out.write(blob)
assert len(seen)==384 and seen==files.keys()
