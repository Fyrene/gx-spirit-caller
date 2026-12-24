"""Keep EUR scene and save aliases in two contiguous byte owners for the native scene and duel tests."""
from pathlib import Path
import re

def generate(image,base):
    root=Path('../src/main')
    cfg=Path('../config/eur/arm9')
    addresses={n:int(a,16) for n,a in re.findall(r'^(\w+) kind:bss addr:(0x\w+)',(cfg/'symbols.txt').read_text(),re.M)}
    sizes={}
    for p in (root/'bss').glob('*.s'):
        for name,n in re.findall(r'^\s*\.global (\w+)\n\1:\n\s*\.space (0x\w+)',p.read_text(),re.M):
            if name in sizes:raise ValueError(name)
            sizes[name]=int(n,16)
    # Three zero-filled definitions are C objects between assembly fragments.
    # Require agreement between the link map and sizeof under both compilers.
    links=(cfg/'delinks.txt').read_text()
    checks=[]
    for name in ('data_02104f58','data_02105b70','data_02105eb8'):
        row=links.split('src/main/data/'+name+'.c:\n')[1].split('\n\n')[0]
        m=re.search(r'\.bss start:(0x\w+) end:(0x\w+)',row)
        if not m or int(m[1],16)!=addresses[name] or name in sizes:raise ValueError(name)
        sizes[name]=int(m[2],16)-addresses[name]
        source=(root/'data'/(name+'.c')).read_text()
        if not re.search(r'^\w+(?: \w+)? '+name+r'(?:\[\d+\])?;',source,re.M):raise ValueError(name)
        checks.append(source.replace(name,'probe_'+name)+f'\n_Static_assert(sizeof(probe_{name})=={sizes[name]},"{name}");\n')
    Path('build/duel-main-size.h').write_text('\n'.join(checks))
    # No guessed storage between the two spans. Overlay manager and save
    # ownership state between them must have their own host representations.
    lines=['.bss']
    count=0
    for name,stop in [('gSharedState','data_02104f1c'),('gSave','data_02106a58')]:
        lines.append('.balign 16')
        start=cursor=addresses[name]
        for at,key in sorted((a,k) for k,a in addresses.items() if start<=a<addresses[stop]):
            if at!=cursor:raise ValueError((key,at,cursor))
            # Old replay units use the symbol's address as its name.
            # Both spellings denote the same allocation, even mid-read.
            if key in ('gSharedState','gKeys','gSave'):
                alias=f'data_{at:08x}'
                if alias in addresses:raise ValueError(alias)
                lines.extend(['.globl '+alias,alias+':'])
            lines.extend(['.globl '+key,key+':','.zero '+str(sizes[key])])
            count+=1
            cursor+=sizes[key]
        if cursor!=addresses[stop]:raise ValueError(stop)
    # Preserve the halfword alias inside the four-byte card-limit rows.
    raw=(root/'data/data_020be820.s').read_text()
    table=bytearray()
    lines.extend(['.data','.balign 4'])
    for line in raw.splitlines():
        line=line.strip()
        if line in ('data_020be820:','data_020be822:'):
            if int(line[5:-1],16)!=0x020be820+len(table):raise ValueError(line)
            lines.extend(['.globl '+line[:-1],line])
        if line.startswith('.byte '):
            table.extend(int(n,0) for n in line[6:].split(','))
            lines.append(line)
    if len(table)!=396 or table!=image[0x020be820-base:0x020be9ac-base]:raise ValueError('deck limits')
    lines.extend(['#ifndef _WIN32','.section .note.GNU-stack,"",@progbits','#endif'])
    Path('build/duel-main.S').write_text('\n'.join(lines)+'\n')
    print('Main BSS aliases',count,'plus both deck limit views')
