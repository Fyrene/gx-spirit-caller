"""Native views of EUR duel graphics descriptors and resource references."""
from pathlib import Path
from overlay_paths import OverlayPaths

def paths(rom):
    bank=OverlayPaths(rom,2)
    import re
    table=Path('../src/overlay002/data_ov002_022cc154.c').read_text()
    if [int(x,16) for x in re.findall(r'&data_ov002_([0-9a-f]+)',table)]!=list(bank.pointers('data_ov002_022cc154',49)):
        raise ValueError('field variants')
    table=Path('../src/overlay002/data_ov002_022cbe10.c').read_text()
    if [int(x,16) for x in re.findall(r'&data_ov002_([0-9a-f]+)',table)]!=list(bank.pointers('data_ov002_022cbe10',6)):
        raise ValueError('phase labels')
    table=Path('../src/overlay002/data_ov002_022cbe28.c').read_text()
    if [int(x,16) for x in re.findall(r'&data_ov002_([0-9a-f]+)',table)]!=list(bank.pointers('data_ov002_022cbe28',6)):
        raise ValueError('activation labels')
    labels=set(Path('build/duel_records.S').read_text().splitlines())
    with Path('build/duel-paths.c').open('w') as f:
        for suffix,count in [('4c8',2),('4d0',5),('4e4',11),('760',6),('778',6)]:
            name='data_ov002_022ca'+suffix
            values=[]
            for addr in bank.pointers(name,count):
                bank.literal(addr)
                symbol='data_ov002_%08x'%addr
                if symbol+':' not in labels: raise ValueError(symbol)
                print('extern char '+symbol+'[];',file=f)
                values.append(symbol)
            if suffix in ('760','778'):
                print('struct { const char *v[6]; } '+name+'={{'+','.join(values)+'}};',file=f)
            else:print('void *'+name+'[]={'+','.join(values)+'};',file=f)

def generate(once,regs):
    src=Path('../src/overlay002')
    for suffix in ['a37c4','aacc0','ae7b4','9f57c']:
        s=(src/f'func_ov002_022{suffix}.c').read_text()
        desc='Desc'
        if suffix=='a37c4':
            desc='Obj'
            # Win64 and SysV pack the final pair of bitfields differently.
            s=once(s,'unsigned char pad[8];','unsigned int : 16; unsigned char pad[8];')
        if suffix=='9f57c':
            s=once(s,'int f68; int f6c; int f70;', 'void *f68; int f6c; void *f70;')
            s+='\n_Static_assert(__builtin_offsetof(Self,f194)==0x1a0 && sizeof(Self)==0x208,"menu");\n'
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

def packed(s,once,buf,handle):
    """Two raw 40-byte descriptors used by four-byte File_Load handles."""
    if buf=='local':
        s=once(s,'char local[40];','_Alignas(8) char local[48];')
        s=once(s,'*(int *)(local + 0) = handle;', '*(void **)local = handle;')
    else:
        s=once(s,'u8 buf[0x28];','_Alignas(8) u8 buf[48];')
        s=once(s,'*(int *)(buf + 0x0) = h;', '*(void **)buf = h;')
    s=once(s,'int '+handle+' =','void *'+handle+' =') if handle=='handle' else once(s,'int h;', 'void *h;')
    for a,b,n in [('0x14','0x18',4),('0x10','0x14',1),('0xc','0x10',1)]:
        key=buf+' + '+a+')'
        if s.count(key)!=n:raise ValueError(key)
        s=s.replace(key,buf+' + '+b+')')
    return s

def board(ov,out,once):
    for name,buf,handle in [('0229d820','local','handle'),('022affe4','buf','h')]:
        s=(ov/f'func_ov002_{name}.c').read_text()
        s=once(s,'extern int File_Load','extern void *File_Load')
        s=once(s,'Task_Invoke(int ','Task_Invoke(void *')
        (out/f'graphics-{name}.c').write_text(packed(s,once,buf,handle))
    s=(ov/'func_ov002_0229e4e8.c').read_text()
    s=once(s,'int field_0x0;', 'void *field_0x0;')
    for i in [1,2]:s=once(s,f'(int)t{i};',f't{i};')
    (out/'graphics-0229e4e8.c').write_text(s+'\n_Static_assert(sizeof(Desc0229e4e8)==48,"deck");\n')
    s=(ov/'func_ov002_022a5d28.c').read_text()
    s=once(s,'u32 a:8,b:8;', 'u32 a:8,b:8; u32 :16;')
    (out/'graphics-022a5d28.c').write_text(s+'\n_Static_assert(sizeof(Obj)==48 && sizeof(Item)==44,"board");\n')
    # Keep the real C++ owner and virtual draw method. The full card-strip
    # draw has additional unbound callers and is not exported yet.
    s=(ov/'func_ov002_022ad5d8.cpp').read_text()
    s=once(s,'extern "C" void func_ov002_022ad7e4', 'static void func_ov002_022ad7e4')
    (out/'duel-menu.cpp').write_text(s+'''
extern "C" int duel_menu_layout(void) {
    Menu *m=&data_ov002_022d11bc;
    return (char *)&m->cards-(char *)m==0x68 && (char *)&m->ids-(char *)m==0x78 &&
           (char *)&m->slider-(char *)m==0x208;
}
extern "C" void duel_test_slider(int enabled) {
    Slider &s=data_ov002_022d11bc.slider;
    s.active=enabled;
    s.mode=3;
    s.value=8;
    s.max=32;
    Control *base=&s;
    base->draw();
}
''')
