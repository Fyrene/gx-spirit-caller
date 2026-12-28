"""Read the EUR tutorial table through overlay pointers and independent NitroFS."""
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay
from prepare import read_file

def verify(rom,path):
    base,ov=overlay(rom,10)
    def string(addr):
        off=addr-base
        assert 0<=off<len(ov)
        return ov[off:ov.index(0,off)].decode('ascii')
    languages=string(0x021b8900)
    mark=string(0x021b8c14)
    formats=[string(a) for a in struct.unpack_from('<3I',ov,0x021b8bb4-base)]
    assert len(languages)==6 and all(f.count(mark)==1 for f in formats)
    lines=iter(path.read_text().splitlines())
    total=short=empty=0
    for lang,letter in enumerate(languages):
        names=[f.replace(mark,letter) for f in formats]
        assert [next(lines) for _ in names]==names
        index,*files=[read_file(rom,n.lstrip('/')) for n in names]
        assert len(index)==209*16
        for kind,data in enumerate(files):
            for row in range(209):
                record=index[16*row+8*kind:16*row+8*kind+8]
                pos,n=struct.unpack('<ii',record)
                assert 0<=pos<=pos+n<=len(data)
                result=data[pos:pos+n]
                assert next(lines)==f'{lang} {kind} {row} {n} '+result.hex()+'.'
                # EUR first stages the index pair over the output itself.
                if n<8:
                    if not n:
                        assert row==0 and record==bytes(8)
                        empty+=1
                    else:
                        assert (letter,kind,row,n)==('J',0,75,4)
                        short+=1
                total+=n
    assert (short,empty)==(1,12) and next(lines,None) is None
    print(path.name,'18 paths, 2508 records,',total,'payload bytes, 12 empty and 1 short')

if __name__=='__main__':
    data=Path(sys.argv[1]).read_bytes()
    for arg in sys.argv[2:]:
        verify(data,Path(arg))
