"""Read private data tables from verified EUR overlays. No executable code is exported."""
from pathlib import Path
import struct

def overlay(rom,index):
    fat,_,table=struct.unpack_from("<III",rom,72)
    number,base,size,_,_,_,file,flags=struct.unpack_from("<8I",rom,table+32*index)
    if number!=index:
        raise ValueError(index)
    start,end=struct.unpack_from("<II",rom,fat+file*8)
    data=rom[start:end]
    if not flags & 0x1000000:
        return base,data
    return base,backwards(data,size)

def backwards(data,size):
    # Backwards LZ. The prefix before the compressed block is stored unmodified.
    trailer,growth=struct.unpack_from("<II",data,len(data)-8)
    prefix=len(data)-(trailer&0xffffff)
    pos=len(data)-(trailer>>24)
    if len(data)+growth!=size or not 0<=prefix<pos<=len(data)-8:
        raise ValueError("Invalid overlay header")
    out=bytearray()
    while pos>prefix:
        pos-=1
        mask=data[pos]
        for bit in range(7,-1,-1):
            if pos<=prefix:
                break
            pos-=1
            if mask&(1<<bit):
                n=data[pos]>>4
                pos-=1
                offset=((data[pos+1]&15)<<8)+data[pos]+3
                for _ in range(n+3):
                    out.append(out[-offset])
            else:
                out.append(data[pos])
    if len(out)+prefix!=size:
        raise ValueError("Invalid overlay length")
    return data[:prefix]+out[::-1]

def map_tables(rom):
    base,data=overlay(rom,11)
    offset=0x021d3034-base
    from prepare import read_file,unpack
    index=struct.unpack_from("<I",data,0x21d38e8-base)[0]-base
    name=data[index:].split(b"\0",1)[0].decode("ascii").lstrip("/").lower()
    files={"map/"+n.lower():"Map/"+n for n in read_file(rom,"Map",True)}
    area=unpack(read_file(rom,files[name]))
    if len(area)!=5220:
        raise ValueError(name)
    names=bytearray()
    for i in range(1,6):
        for addr in [0x21d38d0+4*i,0x21d38e8+4*i,
                     *(0x21d3138+16*(i-1)+4*k for k in range(4)),0x21d3900+4*i]:
            ptr=struct.unpack_from("<I",data,addr-base)[0]-base
            key=data[ptr:].split(b"\0",1)[0].decode("ascii").lstrip("/").lower()
            names.extend(struct.pack("<48s",files[key].encode()))
    Path("build/map.bin").write_bytes(data[offset:offset+20]+area+names)

def sprite_files(rom,read_file,unpack):
    base,data=overlay(rom,11)
    # Rebase the five SpriteFiles records consumed at the start of 021cb574.
    directory={name.lower():name for name in read_file(rom,"Map",True)}
    for record in [0x21d30f8+16*i for i in range(4)]+[0x21d2fd4]:
        for ptr in struct.unpack_from("<4I",data,record-base):
            name=data[ptr-base:].split(b"\0",1)[0].decode("ascii").lower()
            folder,file=name.replace("#","f").split("/")
            if folder!="map":
                raise ValueError(name)
            path="Map/"+directory[file]
            yield path,unpack(read_file(rom,path))
