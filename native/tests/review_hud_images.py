"""Private reference sheets from the EUR overlay tables and NitroFS."""
from pathlib import Path
from functools import lru_cache
import sys
import struct
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay
from prepare import read_file, unpack

rom=Path(sys.argv[1]).read_bytes()
base,data=overlay(rom,2)

def word(p):
    return struct.unpack_from('<I',data,p-base)[0]

def label(p):
    return data[p-base:data.index(0,p-base)].decode('ascii')

@lru_cache(None)
def picture(path):
    raw=unpack(read_file(rom,path.lstrip('/'),ignore_case=True))
    assert raw[:4]==b'NTBG' and raw[16:20]==b'PALT'
    size,n=struct.unpack_from('<II',raw,20)
    at=16+size
    assert raw[at:at+4]==b'OBJD' and size>=12+2*n
    offset,count=struct.unpack_from('<I12xI',raw,at+12)
    start=at+32+((offset+3)&~3)
    assert start+count<=len(raw)
    return raw[start:start+count],raw[28:28+2*n]

def localized(p,lang):
    pattern=label(p)
    try:
        return picture(pattern.replace('#','JEGFIS'[lang]))[0]
    except ValueError:
        return picture(pattern.replace('#','E'))[0]

def transpose(block,w,h):
    assert len(block)>=128*w*h
    return b''.join(block[k:k+128] for y in range(h) for x in range(w)
                    for k in [128*(x*h+y)])

def emit(kind,a,b,c,parts,pal=b''):
    global cases
    buf=bytearray([0xa5])*0x7400
    for start,raw in parts:
        assert start+len(raw)<=len(buf)
        buf[start:start+len(raw)]=raw
    assert len(pal)<=512
    out.write(bytes([kind,a,b,c])+buf+pal.ljust(512,b'\xa5'))
    cases+=1

cases=missing=0
with Path(sys.argv[2]).open('wb') as out:
    for npc in (0,1):
        for i in range(1,101):
            for k in range(3):
                path=label(0x022ccabc if npc else 0x022cca9c)%(i,word(0x022cc92c+k*4))
                try:
                    raw=picture(path)[0]
                except ValueError:
                    missing+=1
                    raw=picture(label(0x022ccadc))[0]
                assert len(raw)==4096
                for other in (0,1):
                    emit(1,i,k,npc*2+other,[(0x400+other*0x1000,raw)])
    for k in range(6):
        small=picture(label(0x022ccb18)%label(word(0x022ca760+4*k)))[0]
        for other in (0,1):
            large=picture(label(0x022ccaf8)%(label(word(0x022ca778+4*k)),other))[0]
            emit(2,k,other,0,[(0x2e80,large),(0x2980,transpose(small,2,5))])
    for lang in range(6):
        for puzzle in (0,1):
            for k in (1,2,3):
                part=0x022ccb38 if k==1 else 0x022ccb3c if puzzle or k==2 else 0x022ccb64
                path=label(0x022ccb44 if puzzle else 0x022ccb6c)%label(part)
                try:
                    raw=picture(path.replace('#','JEGFIS'[lang]))[0]
                except ValueError:
                    raw=picture(path.replace('#','E'))[0]
                emit(3,lang,puzzle,k,[(0x4780,transpose(raw,7,12))])
        fixed=[]
        for i in range(10):
            p=0x022ca790+8*i
            raw,colours=picture(label(word(p)))
            fixed.append((word(p+4),raw))
            if not i:
                pal=colours
        emit(4,lang,0,0,fixed,pal)
        for k in range(4):
            marker=localized(0x022cca7c,lang)[256*k:256*(k+1)]
            assert len(marker)==256
            emit(4,lang,1 if k!=3 else 2,k,fixed+[(0x3380,marker)],pal)
print(cases,'HUD sheets including',missing*2,'portrait fallbacks')
