"""Validate personal EUR deck resources before calling the original unchecked loader."""
from pathlib import Path
import re,struct
from prepare import read_file

def generate(rom,image,base):
    main=Path('../src/main')
    cfg=Path('../config/eur/arm9/relocs.txt').read_text()
    table=(main/'data_020b52d0.c').read_text()
    refs={int(a,16):int(b,16) for a,b in re.findall(r'^from:(0x\w+) kind:load to:(0x\w+) module:main$',cfg,re.M)}
    deckdir=Path('build/deck')
    deckdir.mkdir(exist_ok=True)
    files=set(read_file(rom,'deck',listing=True))
    lookup=read_file(rom,'bin/GAME_Indx_F.bin')
    text=read_file(rom,'bin/GAME_Text_F.bin')
    Path('build/GAME_Indx_F.bin').write_bytes(lookup)
    Path('build/GAME_Text_F.bin').write_bytes(text)
    records=re.findall(r'\{ data_([a-f0-9]+), (\d+), (\d+), (\d+), (\d+) \}',table)
    if len(records)!=144:raise ValueError('deck count')
    data=[]
    missing=[]
    names={}
    for i,row in enumerate(records,1):
        address=0x020b52d0+i*12
        ptr,person,name,level,last=struct.unpack_from('<I4H',image,address-base)
        if (ptr,person,name,level,last)!=(int(row[0],16),*map(int,row[1:])) or refs[address]!=ptr:
            raise ValueError(('deck relocation',i))
        path=image[ptr-base:ptr-base+64].split(b'\0',1)[0].decode('ascii')
        if not re.fullmatch(r'deck/[A-Za-z0-9]+\.ydc',path):raise ValueError(path)
        names[row[0]]=path
        first,end=struct.unpack_from('<II',lookup,(0x8ca+name)*4)
        if not (first<end<=len(text) and end-first<=1024 and b'\0' in text[first:end]):raise ValueError(i)
        if path[5:] not in files:
            missing.append((i,path))
            continue
        raw=read_file(rom,path)
        Path('build',path).write_bytes(raw)
        pos=8
        sections=[]
        for capacity in (80,31,15):
            n=struct.unpack_from('<H',raw,pos)[0]
            pos+=2
            if n>capacity:raise ValueError((i,n))
            sections.append((n,raw[pos:pos+n*2].ljust(capacity*2,b'\0')))
            pos+=n*2
        if pos!=len(raw):raise ValueError(i)
        a,c,b=sections
        data.append(struct.pack('<6I',i,level,first,a[0],b[0],c[0])+a[1]+b[1]+c[1])
    if missing!=[(i,'deck/011.ydc') for i in (56,99,105)]:raise ValueError(missing)
    Path('build/deck-check.bin').write_bytes(b''.join(data))
    print('Deck table',len(data),'files checked, missing',missing)
    table=re.sub(r'extern char data_([a-f0-9]+)\[\];',lambda m:'static char data_'+m[1]+'[]="'+names[m[1]]+'";',table)
    Path('build/deck-table.c').write_text(table)
    for fn in ('GetFile','GetName','GetLevel','Load'):
        s=(main/('Deck_'+fn+'.c')).read_text()
        s=s.replace('int field0;', 'const char *field0;').replace('int Deck_GetFile(', 'const char *Deck_GetFile(')
        s=s.replace('u16 data[1];','u16 data[];').replace('File_Load(int a,','File_Load(const char *a,')
        s=s.replace('Deck_Load(Out *out, int id)','Deck_Load(Out *out, const char *id)')
        Path('build/Deck_'+fn+'.c').write_text(s)
    for fn in ('GameText_Get','GameText_Load','GameText_Free'):
        s=(main/(fn+'.c')).read_text()
        s=re.sub(r'extern (?:Texts|Ctx0202c070) \*gCardData;', '',s)
        s=re.sub(r'extern \w+ \*gCardData;', '',s)
        s=s.replace('->f_18','->offsets').replace('->f_1c','->text')
        Path('build/'+fn+'.c').write_text('#include "duel_card_tables.h"\n'+s)
    # The RNG consumer reads one 32-bit word. A pointer store in its
    # original setter would overwrite the next four bytes on both hosts.
    setter=(main/'func_020a9950.c').read_text().replace('void *p','unsigned p').replace('*(void **)','*(unsigned *)')
    random=(main/'Deck_MakeRandom.c').read_text().replace('void *seed','unsigned seed').replace('func_020a9950(void *)','func_020a9950(unsigned)')
    syswork=(main/'SysWork_IsGameCleared.c').read_text().replace('int v = *(int *)','unsigned v = *(unsigned *)')
    Path('build/deck-random.c').write_text(setter+'\n'+random+'\n'+syswork)
