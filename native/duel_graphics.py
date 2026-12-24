"""Native views of EUR duel graphics descriptors and resource references."""
from pathlib import Path
from overlay_paths import OverlayPaths

def paths(rom):
    bank=OverlayPaths(rom,2)
    labels=set(Path('build/duel_records.S').read_text().splitlines())
    with Path('build/duel-paths.c').open('w') as f:
        for suffix,count in [('4c8',2),('4d0',5),('4e4',11)]:
            name='data_ov002_022ca'+suffix
            values=[]
            for addr in bank.pointers(name,count):
                bank.literal(addr)
                symbol='data_ov002_%08x'%addr
                if symbol+':' not in labels: raise ValueError(symbol)
                print('extern char '+symbol+'[];',file=f)
                values.append(symbol)
            print('void *'+name+'[]={'+','.join(values)+'};',file=f)

def generate(once,regs):
    src=Path('../src/overlay002')
    for suffix in ['a37c4','aacc0','ae7b4','9f57c']:
        s=(src/f'func_ov002_022{suffix}.c').read_text()
        desc='Desc'
        if suffix=='a37c4':
            desc='Obj'
            # Win64 and SysV pack the final pair of bitfields differently.
            s=once(s,'unsigned char pad[8];','unsigned int : 16; unsigned char pad[8];')
        if suffix=='aacc0':
            s=regs(s,[0x1010]+[0x1008]*4)
            s=once(s,'int unused0','void *unused0')
        if suffix=='ae7b4':
            s='extern unsigned char host_palette[2048];\n#include <stdio.h>\n'+s
            s=once(s,'(int *)0x050006e0','host_palette+0x6e0')
            s=once(s,'OS_SPrintf(name,','sprintf(name,')
            s=once(s,'data_ov002_022ca4d0[j]);','(char *)data_ov002_022ca4d0[j]);')
        # Shared BackgroundLoad has an 8-byte file pointer and 36 bytes
        # after it, rounded to pointer alignment. Check every local view.
        flags='kind' if suffix=='9f57c' else 'flags'
        size='size' if suffix=='aacc0' else 'f10'
        s+='\n#include <stddef.h>\n'
        s+=f'_Static_assert(sizeof({desc})==48 && offsetof({desc},{size})==20,"graphics descriptor");\n'
        if flags!='kind':
            s+=f'_Static_assert(offsetof({desc},flags)==24,"graphics flags");\n'
        Path(f'build/graphics-{suffix}.c').write_text(s)
