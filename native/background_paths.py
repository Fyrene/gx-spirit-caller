"""Relocate story format pointers and extend the private replay NitroFS index."""
import hashlib,json,re,struct,sys
from pathlib import Path
from overlay_paths import OverlayPaths
from prepare import read_file

rom=Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise ValueError('EUR dump mismatch')
paths=OverlayPaths(rom,0)
def literal(pointer):
    value=json.loads(paths.literal(pointer))
    if '%' in re.sub('%(?:0[23])?[dx]','',value): raise ValueError(value)
    return json.dumps(value)
with open('build/background_formats.c','w') as out:
    print('#include "game/ov000_story.h"',file=out)
    for kind,count in [('BackgroundFormats',13),('SpecialBackgroundFormats',6)]:
        args=','.join(literal(pointer) for pointer in paths.pointers('gOv000_'+kind,count))
        print('const '+kind+' gOv000_'+kind+'={{'+args+'}};',file=out)
    print('const char gOv000_BlackBackground[]='+literal(paths.names['gOv000_BlackBackground'])+';',file=out)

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
for folder,pattern in [('font',r'fw_r[0-9]{4}[al]\.bin'),
                       ('LCFont',r'(?:LC|lc_latin)[0-9]{2}\.LZbin'),
                       ('MyRoom',r'.*\.LZ(?:5bg|ncer|nanr|ncgr|nclr)'),
                       ('Map',r'TimeBar\.LZ5bg'), ('Map',r'(?:MapObj_01|Menu_Cursor|HitoObj|SitaMapButton|Youbi_[efgijs])\.LZ(?:ncer|nanr|ncgr|nclr)')]:
    for name in read_file(rom,folder,True):
        path=folder+'/'+name
        if path.lower() in existing or not re.fullmatch(pattern,name,re.I): continue
        start,end=read_file(rom,path,location=True)
        if not 0<start<end<=len(rom): raise ValueError(path)
        index.extend(struct.pack('<64sII',path.encode(),start,end-start))
        index.extend(rom[start:end])
        count+=1
if count>2048: raise ValueError(count)
struct.pack_into('<I',index,4,count)
Path('build/story-card.bin').write_bytes(index)
print(count-len(existing),'additional backgrounds, fonts and room files')

with open('build/window_paths.inc','w') as out:
    for kind in ('TextFramePicture','TimeBarPicture',*(a+b for a in ('MenuCursor','MapObj')
                                                     for b in ('Ncer','Nanr','Ncgr','Nclr'))):
        label='gOv000_'+kind
        print('char '+label+'[]='+literal(paths.names[label])+';',file=out)
