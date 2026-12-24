"""Unify the main module's partial card-table views in the isolated x64 build."""
from pathlib import Path
import re

def generate(image,base,rom,read_file):
    main=Path('../src/main')
    def body(name):
        src=(main/(name+'.c')).read_text()
        return src[re.search(r'^(?:unsigned )?\w+ \*?'+name+r'\(',src,re.M).start():].strip()
    fields={0:'language',4:'names',8:'name_offsets',12:'sort',16:'dialog_offsets',
            20:'dialog',44:'pictures',48:'properties',52:'indices',56:'extra'}
    load=body('CardData_Load').replace('s32 arg0','int arg0')
    files=[]
    for a in re.findall(r'File_Load\(&data_([0-9a-f]+), 4, 0\)',load):
        off=int(a,16)-base
        path=image[off:off+64].split(b'\0',1)[0].decode('ascii')
        if not re.fullmatch(r'(bin|card)/CARD_\w+(?:_#)?\.bin|bin/DLG_\w+_#\.bin',path):raise ValueError(path)
        files.append(path)
        name=path.replace('#','F')
        data=read_file(rom,name)
        Path('build',name.split('/')[1]).write_bytes(data)
        load=load.replace('&data_'+a,'"'+path+'"')
    if len(set(files))!=8:raise ValueError(files)
    names=Path('build/CARD_Name_F.bin').read_bytes()
    offsets=Path('build/CARD_Indx_F.bin').read_bytes()
    if len(offsets)!=1461*8:raise ValueError('name offsets')
    for i in range(1460):
        pos=int.from_bytes(offsets[i*8:i*8+4],'little')
        if pos>=len(names) or names.find(b'\0',pos)<0:raise ValueError(i)
    free=body('CardData_Free')
    load=re.sub(r'->unk([A-F0-9]+)',lambda m:'->'+fields[int(m[1],16)],load)
    free=re.sub(r'->f_([a-f0-9]+)',lambda m:'->'+fields[int(m[1],16)],free)
    work=body('CardData_SetWork').replace('int CardData_SetWork(void *a0)','void CardData_SetWork(DuelCardTables *a0)')
    work=work.replace('*(void **)gCardData','gCardData').replace('a0, 60','a0, sizeof *a0')
    Path('build/card-life.c').write_text('''#include "duel_card_tables.h"
extern void *File_Load(const char *,int,int);
extern void Task_InvokeLocked(void *);
extern void Fill32(int,void *,unsigned);
'''+work+'\n'+load+'\n'+free+'\n')
    idx=body('Card_GetIndex').replace('gCardData.p0->table_34','gCardData->indices')
    prop=body('Card_GetData').replace('card_entry_t *Card_GetData','void *Card_GetData').replace('gCardData.p0->entries_30','gCardData->properties')
    dialog=body('DialogText_Get').replace('card_inner2_t *p = gCardData.p0','DuelCardTables *p = gCardData')
    dialog=dialog.replace('base_14','dialog').replace('table_10','dialog_offsets')
    name=body('Card_GetName').replace('int Card_GetName','char *Card_GetName').replace('int *g =','DuelCardTables *g =')
    name=name.replace('(int *)g[2]','g->name_offsets').replace('g[1]','g->names')
    Path('build/card-views.c').write_text('#include "duel_card_tables.h"\n'+'\n'.join((idx,prop,dialog,name))+'\n')
