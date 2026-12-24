"""Reproducible timestamps for the unsigned x64 PE produced by our Zig driver."""
import struct
from pathlib import Path

def finish(target):
    p=Path(target)
    data=bytearray(p.read_bytes())
    def get(fmt,pos):return struct.unpack_from('<'+fmt,data,pos)
    pe,=get('I',60)
    sig,machine,count,stamp=get('4sHHI',pe)
    opt=pe+24
    length,=get('H',pe+20)
    if (sig,machine,get('H',opt))!=(b'PE\0\0',0x8664,(0x20b,)) or length<168:
        raise ValueError('unexpected PE header')
    if get('I',opt+64)!=(0,) or get('II',opt+112+4*8)!=(0,0):
        raise ValueError('expected unsigned linker output with unset checksum')
    rva,size=get('II',opt+112+6*8)
    fields=[pe+8]
    if size:
        start=opt+length
        sections=[get('III',start+i*40+12) for i in range(count)]
        pos,=[ptr+rva-va for va,n,ptr in sections if va<=rva and rva+size<=va+n]
        if size%28 or pos+size>len(data):raise ValueError('unexpected debug directory')
        for off in range(pos,pos+size,28):
            if get('I',off+4)[0] not in (0,stamp):raise ValueError('independent debug timestamp')
            fields.append(off+4)
    for off in fields:struct.pack_into('<I',data,off,0)
    p.write_bytes(data)
