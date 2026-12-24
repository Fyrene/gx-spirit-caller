"""Relocate story format pointers and extend the private replay NitroFS index."""
import hashlib,json,re,struct,sys
from pathlib import Path
from overlay_data import overlay
from prepare import word,read_file

rom=Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise ValueError('EUR dump mismatch')
base,data=overlay(rom,0)
def literal(pointer):
    if not base<=pointer<base+len(data): raise ValueError(pointer)
    value=data[pointer-base:pointer-base+64].split(b'\0')[0].decode('ascii')
    if '%' in re.sub('%(?:0[23])?[dx]','',value): raise ValueError(value)
    return json.dumps(value)
with open('build/background_formats.c','w') as out:
    print('#include "game/ov000_story.h"',file=out)
    for kind,address,count in [('BackgroundFormats',0x21b5764,13),('SpecialBackgroundFormats',0x21b572c,6)]:
        args=','.join(literal(word(data,address-base+4*i)) for i in range(count))
        print('const '+kind+' gOv000_'+kind+'={{'+args+'}};',file=out)
    print('const char gOv000_BlackBackground[]='+literal(0x21b68d0)+';',file=out)

index=bytearray(Path('build/replay/native/build/card.bin').read_bytes())
tag,count=struct.unpack_from('<4sI',index)
if tag!=b'NFS2': raise ValueError(tag)
pos=8
existing=set()
for _ in range(count):
    name,start,size=struct.unpack_from('<64sII',index,pos)
    existing.add(name.rstrip(b'\0').decode().lower())
    pos+=72+size
if pos!=len(index): raise ValueError('index length')
for name in read_file(rom,'BustupBG',True):
    if not re.fullmatch(r'b_bg\d{2,3}(_\d\d)?(_[abc])?\.LZ5bg',name): continue
    path='BustupBG/'+name
    if path.lower() in existing: continue
    start,end=read_file(rom,path,location=True)
    if not 0<start<end<=len(rom): raise ValueError(path)
    index.extend(struct.pack('<64sII',path.encode(),start,end-start))
    index.extend(rom[start:end])
    count+=1
if count>2048: raise ValueError(count)
struct.pack_into('<I',index,4,count)
Path('build/story-card.bin').write_bytes(index)
print(count-len(existing),'additional background variants')
