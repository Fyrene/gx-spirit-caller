"""Private NitroFS names and pack string checks for review-texts."""
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prepare import read_file
from overlay_data import backwards


def listing(rom):
    root,=struct.unpack_from('<I',rom,64)
    count,=struct.unpack_from('<H',rom,root+6)
    prefixes={0:b''}
    pending=[0]
    while pending:
        folder=pending.pop()
        offset,=struct.unpack_from('<I',rom,root+8*folder)
        i=root+offset
        while rom[i]:
            length=rom[i]&127
            name=prefixes[folder]+rom[i+1:i+1+length]
            i+=length+1
            if rom[i-length-1]&128:
                child=struct.unpack_from('<H',rom,i)[0]&4095
                i+=2
                if child in prefixes or child>=count:
                    raise ValueError(child)
                prefixes[child]=name+b'/'
                pending.append(child)
            else:
                yield name
    if len(prefixes)!=count:
        raise ValueError('incomplete FNT')


def fields(rom):
    start,_,base,size=struct.unpack_from('<4I',rom,32)
    raw=rom[start:start+size]
    data=backwards(raw,size+int.from_bytes(raw[-4:],'little'))
    names=struct.unpack_from('<6I',data,0x020be77c-base)
    for i in range(6):
        for lang,width in ((i,2),((i+1)%6,1)):
            at=names[lang]-base
            tag=data[at:at+3].decode('ascii')
            index,*buffers=[read_file(rom,'bin/PACK_'+key+tag+'.bin') for key in ('Indx','Name','Desc')]
            for j,(a,b) in enumerate(struct.iter_unpack('<ii',index)):
                for column,pos in enumerate((a,b)[:width]):
                    text=buffers[column]
                    end=text.index(0,pos)
                    value=2166136261
                    for byte in text[pos:end]:
                        value=((value^byte)*16777619)&0xffffffff
                    yield f'{lang} {j} {column} {pos} {end-pos} {value:08x}'


if __name__=="__main__":
    rom=Path(sys.argv[1]).read_bytes()
    if len(sys.argv)==2:
        sys.stdout.buffer.write(b'\n'.join(listing(rom))+b'\n')
    else:
        expected=list(fields(rom))
        for file in sys.argv[2:]:
            if Path(file).read_text().splitlines()!=expected:
                raise ValueError(file)
            print(file,len(expected),'pack string offsets and fingerprints verified')
