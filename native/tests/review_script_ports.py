"""Derive direct script owners from the independent ARM9 entry test."""
from pathlib import Path
import re

def registry():
    oracle=Path('tests/review_headers.py').read_text()
    table=oracle.split('roots.extend((a,0) for a in (')[1].split('))')[0]
    addresses=[a.strip() for a in table.split(',')]
    header=Path('pc/script_lifecycle.h').read_text()
    enum=header.split('PC_FOCUS_SCRIPT=80,')[1].split(', PC_SCRIPT_COUNT')[0]
    entries=['PC_FOCUS_SCRIPT']+[x.strip() for x in enum.split(',')]
    symbols=Path('../config/eur/arm9/symbols.txt').read_text().splitlines()
    assert len(set(entries))==len(set(addresses))==23
    result={}
    for address,key in zip(addresses,entries,strict=True):
        assert re.fullmatch('PC_[A-Z_]+',key)
        label='data_'+address[2:]
        assert symbols.count(f'{label} kind:data(any) addr:{address}')==1
        result[label]=key
    return result

PATHS={
    'overlay006':('FILE_CARD_PICTURE, (int)info->picturePath','0, (int)info->picturePath','0, (int)page->noPath'),
    'overlay008':('PATH_PICTURE, (int)gOv008_InfoPointer->path','i + 2, (int)gOv008_OpeningPage.paths[i]'),
    'overlay009':('PATH_CARD, (int)display->path',)
}

def loop(limit,clear,index):
    return f"""path = page->cardPaths[0];
    for (i = 0; i < {limit}; i++) {{
        {clear} = 0;
        Script_SetPath({index}, (int)path);
        path += sizeof(page->cardPaths[0]);
    }}"""

ROWS=[loop('RECIPE_CARDS','path[0]','i'),loop('LIST_ROWS * LIST_COLUMNS','*path','i + 1')]

def rewrite(module,body,labels):
    def open_header(match):
        key=labels.get(match[1])
        return f'Script_Open(duel_script_header({key}))' if key else match[0]
    new=re.sub(r'\bScript_Open\((data_[0-9a-f]{8})\)',open_header,body)
    facts=['script-root'] if new!=body else []
    for arg in PATHS.get(module,()):
        old='Script_SetPath('+arg+');'
        expr=arg.split('(int)')[1]
        assertion=f'_Static_assert(__builtin_types_compatible_p(__typeof__({expr}),char[32]),"path"); '
        pat=r'(?m)^([ \t]*)'+re.escape(old)+r'(?=[ \t]*(?:$|/\*))'
        new,n=re.subn(pat,lambda m:m[1]+assertion+old.replace('(int)',''),new)
        if n:
            facts.append('script-path')
    if module=='overlay006' and body.count('char *path;')==1:
        for original in ROWS:
            if body.count(original)==1:
                guard=('_Static_assert(__builtin_types_compatible_p(__typeof__(page->cardPaths[0]),'
                       'char[32]),"row"); ')
                new=new.replace(original,guard+original.replace('(int)path','path'))
                facts.append('script-row')
    return new,'+'.join(facts) or 'original'

if __name__=='__main__':
    labels=registry()
    for name,key in labels.items():
        assert rewrite('main',f'Script_Open({name})',labels)[0]==f'Script_Open(duel_script_header({key}))'
        for bad in [name+' + 1','&'+name,'data_00000000']:
            assert rewrite('main',f'Script_Open({bad})',labels)[1]=='original'
    for module,args in PATHS.items():
        for arg in args:
            line=f'Script_SetPath({arg});'
            assert rewrite(module,line,labels)[1]=='script-path'
            assert rewrite('main',line,labels)[1]=='original'
            assert rewrite(module,line.replace(');','+1);'),labels)[1]=='original'
    for row in ROWS:
        case='char *path; '+row
        assert rewrite('overlay006',case,labels)[1]=='script-row'
        for bad in [row,case.replace('sizeof','2*sizeof'),case.replace('char *','int *')]:
            assert rewrite('overlay006',bad,labels)==(bad,'original')
    print('23 roots, 6 paths, 2 loops, 87 negatives')
