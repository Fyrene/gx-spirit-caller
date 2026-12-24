"""Unify the main module's partial card-table views in the isolated x64 build."""
from pathlib import Path
import re

def generate(image,base,rom,read_file):
    main=Path('../src/main')
    files=[]
    for a in re.findall(r'File_Load\(&data_([0-9a-f]+), 4, 0\)',(main/"CardData_Load.c").read_text()):
        off=int(a,16)-base
        path=image[off:off+64].split(b'\0',1)[0].decode('ascii')
        if not re.fullmatch(r'(bin|card)/CARD_\w+(?:_#)?\.bin|bin/DLG_\w+_#\.bin',path):raise ValueError(path)
        files.append(path)
        name=path.replace('#','F')
        data=read_file(rom,name)
        Path('build',name.split('/')[1]).write_bytes(data)
    if len(set(files))!=8:raise ValueError(files)
    names=Path('build/CARD_Name_F.bin').read_bytes()
    offsets=Path('build/CARD_Indx_F.bin').read_bytes()
    if len(offsets)!=1461*8:raise ValueError('name offsets')
    for i in range(1460):
        pos=int.from_bytes(offsets[i*8:i*8+4],'little')
        if pos>=len(names) or names.find(b'\0',pos)<0:raise ValueError(i)

def adapt(p,s):
    if p.stem=="func_ov002_0229a19c":
        from duel_readers import adapt as adapt_init
        return adapt_init(s)
    if 'Card_GetName(' not in s and 'Ov002_FormatText(' not in s:return s
    s='#include <stdint.h>\n'+s
    s=s.replace('extern int Card_GetName(', 'extern char *Card_GetName(')
    s=re.sub(r'extern void Ov002_FormatText\([^;]+;', 'extern void Ov002_FormatText(char *,const char *,const char *);',s)
    # Numeric formats here are DLG indices. Three nested formats reuse an
    # intermediate stack string instead of an index.
    s=re.sub(r'(Ov002_FormatText\(\w+,\s*)(0x[0-9a-f]+|[78]|self),',r'\1(const char *)(uintptr_t)\2,',s)
    s=s.replace('Ov002_FormatText(a, (const char *)id,','Ov002_FormatText(a, (const char *)(uintptr_t)id,')
    s=re.sub(r'(Ov002_FormatText\(\w+,\s*)\(int\)(buf1|buffer|text),',r'\1\2,',s)
    if p.stem=='Ov002_ChooseFormationUnion':
        s=s.replace('int val;', 'char *val;')
    if p.stem=='Ov002_ResolveChosenOne':
        s=s.replace('int i,idx;', 'int i,idx;\n char *name;').replace('idx=Card_GetName','name=Card_GetName')
        s=s.replace('021ae430(self->side,(const char *)idx)','021ae430(self->side,name)')
    if p.stem=='func_ov002_021ae4bc':
        s=s.replace('int result = Card_GetName', 'char *result = Card_GetName')
    if p.stem=='func_ov002_022ab0a4':
        s=s.replace('Arg_02005188 *a0, int a1, int a2,','Arg_02005188 *a0, char *a1, void *a2,')
        s=s.replace('Card_GetName(value), (int)(base + 64)','Card_GetName(value), base + 64')
    if p.stem=='func_ov002_022ac67c':
        s=s.replace('const int *name = (const int *)Card_GetName','const char *name = Card_GetName')
        s=s.replace('*(int *)text = *name;', '__builtin_memcpy(text,name,4);')
    return s
