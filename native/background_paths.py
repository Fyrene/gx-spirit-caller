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

    for label,expected in [('DuelistScriptFormat','/BSC/U%02d_S%04d_%s.bysc'),
                           ('PlainScriptFormat','/BSC/U%02d_S0000_%s.bysc')]:
        value=paths.literal(paths.names['gOv000_'+label])
        if json.loads(value)!=expected: raise ValueError(label)
        print('const char gOv000_'+label+'[]='+value+';',file=out)
    names=[paths.literal(p) for p in paths.pointers('gOv000_ScriptNames',15)]
    if not all(re.fullmatch(r'"[A-Z0-9]{1,12}"',n) for n in names): raise ValueError(names)
    print('const char *gOv000_ScriptNames[]={'+','.join(names)+'};',file=out)
    start=paths.names['gOv000_DuelistChapters']
    size=paths.names['gOv000_HermiteMatrix']-start
    if size!=94*32: raise ValueError(size)
    print('const u16 gOv000_DuelistChapters[][16]={',file=out)
    for row in struct.iter_unpack('<16H',paths.data[start-paths.base:start-paths.base+size]):
        if 0 not in row or any(row[row.index(0):]) or sorted(row[:row.index(0)])!=list(row[:row.index(0)]):
            raise ValueError(row)
        print('{'+','.join(map(str,row))+'},',file=out)
    print('};',file=out)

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
for path in ('card/CARD_5bg26.bin','duel3d/monmini.5pl','monmini/monmini_index.bin','Bustup/chrfade_bt.LZ5bg','MyRoom/PDA/Name_Bar.LZ5bg','MyRoom/PDA/Tuyosa_Bar.LZ5bg'):
    if path.lower() in existing: continue
    start,end=read_file(rom,path,location=True,ignore_case=True)
    if not 0<start<end<=len(rom): raise ValueError(path)
    index.extend(struct.pack('<64sII',path.encode(),start,end-start))
    index.extend(rom[start:end])
    count+=1
parts=['Bustup']+['CharaMake/'+k for k in ('hair','face','wear','disc')]
for folder,pattern in [(d,r'.*\.LZ(?:ncer|nanr|ncgr|nclr)') for d in parts]+[('effect',r'.*\.narc\.LZ'),('duel2d/field',r'.*\.LZ5bg'),('duel2d/MOBJ',r'.*\.LZ5bg'),('duel2d',r'.*\.LZ5bg'),('janken',r'.*\.LZ(?:5bg|ncer|nanr|ncgr|nclr)'),('deck',r'.*\.ydc'),('card',r'CARD_5tx128_idx\.bin'),
                       ('bin',r'(?:CARD_(?:Prop|IntID|Indx_F|Name_F|Sort_F)|DLG_(?:Indx|Text)_F)\.bin'),
                       ('BSC',r'.*\.bysc'),('font',r'fw_r[0-9]{4}[al]\.bin'),
                       ('LCFont',r'(?:LC|lc_latin)[0-9]{2}\.LZbin'),
                       ('MyRoom',r'.*\.LZ(?:5bg|ncer|nanr|ncgr|nclr)'),
                       ('Map',r'TimeBar\.LZ5bg'), ('Map',r'(?:MapObj_01|Menu_Cursor|HitoObj|SitaMapButton|Youbi_[efgijs])\.LZ(?:ncer|nanr|ncgr|nclr)')]:
    for name in read_file(rom,folder,True):
        path=folder+'/'+name
        if path.lower() in existing or not re.fullmatch(pattern,name,re.I): continue
        if len(path.encode())>=64: raise ValueError(path)
        start,end=read_file(rom,path,location=True)
        if not 0<start<end<=len(rom): raise ValueError(path)
        index.extend(struct.pack('<64sII',path.encode(),start,end-start))
        index.extend(rom[start:end])
        count+=1
if count>4096: raise ValueError(count)
struct.pack_into('<I',index,4,count)
Path('build/story-card.bin').write_bytes(index)
print(count-len(existing),'additional backgrounds, fonts, scripts, room and duel files')

with open('build/window_paths.inc','w') as out:
    for kind in ('TextFramePicture','TimeBarPicture',*(a+b for a in ('MenuCursor','MapObj')
                                                     for b in ('Ncer','Nanr','Ncgr','Nclr'))):
        label='gOv000_'+kind
        print('char '+label+'[]='+literal(paths.names[label])+';',file=out)

# Independent flat-directory NARC inventory, for the isolated host tests.
from prepare import unpack
import zlib
with open('build/archive-check.txt','w') as out:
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
