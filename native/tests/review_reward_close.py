"""Run from native with WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(source, flags):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],check=True)

units=['menu/update','menu/rewards']
import sys,struct
if len(sys.argv)>1:
    sys.path.insert(0,str(Path.cwd()))
    from overlay_data import overlay
    base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
    assert struct.unpack_from('<3I',data,0x22a2260-base)==(0xe1d009b4,0xe2400004,0xeb003875)
    assert struct.unpack_from('<16I',data,0x22b0444-base)==(
        0xe92d4008,0xe3500007,0xd8bd8008,0xe1a01240,0xe0801da1,0xe1a02fa0,
        0xe0620d80,0xe59fe018,0xe1a0c2c1,0xe79e310c,0xe0820de0,0xe3a01001,
        0xe1830011,0xe78e010c,0xe8bd8008,0x21064a8)
    words={0x21064a8+4*((0x8000+k-4)//32) for k in range(1,118)}
    assert sorted(words)==list(range(0x21074a4,0x21074b8,4))
    assert all(0x600<=w-0x2106a58<0xc00 for w in words)
root=Path('../src/overlay002')
raw=(root/'func_ov002_022a215c.c').read_text()
hardware=next(line for line in raw.splitlines() if '} Hardware;' in line)
eur=raw[raw.index(' if(!s->active)'):raw.index(' j=0; if(s->options')]
eur=eur.replace('0x04001000','(host_io+0x1000)').replace('s->ids','s->icons').replace('s->task','s->ids')
pc=Path('pc/menu/update.c').read_text()
finish=pc[pc.index('static void finish('):pc.index('static void toggle(')]
pc=pc[pc.index('void func_ov002_022a215c'):pc.index('    for (int i = 0; i < s->options;',pc.index('void func_ov002_022a215c'))]+'}\n'
draw=(root/'func_ov002_022b1bac.c').read_text()
native=Path('pc/menu/rewards.c').read_text()
# Extract the line-count predicates for a fresh row and append both emitted IDs.
guard=next(l.strip() for l in draw.splitlines() if 'width >= 182' in l)
other=next(l.strip() for l in native.splitlines() if 'x >= 182' in l)
payout=(root/'func_ov002_022b2048.c').read_text()
emit=payout[payout.index('p->rows[p->n++]'):payout.index('p->stage++;',payout.index('p->rows[p->n++]'))]
emit=emit.replace('p->rows','p->icons').replace('p->n++','p->count++').replace('p->stage+1','kind')
append=native[native.index('p->icons[p->count++]'):native.index('p->total++;',native.index('p->icons[p->count++]'))]
src=Path(__file__).with_suffix('.inc').read_text()
src=src.replace('/* SOURCE */',hardware+'\nstatic void ref(PcMenu *s){int i;\n'+eur+'}\n'+finish+pc)
src=src.replace('/* EUR */',guard+' result++; }\n'+emit).replace('/* PC */',other+' rows++; }\n'+append)
pair(src,[])

# Compare the full update and both private helpers, adapting pointer
# fields to PcMenu and mapping MMIO to host_io in the reference only.
original=raw[raw.index('typedef struct { u32 low:8'):]
original=original[:original.index('static inline int canfade')]+original[original.index('static inline int busy'):]
original=original.replace('  } break;', '  }\n  break;')
original=original.replace('case 11: func_ov002_022b2048(s);','case 11: func_ov002_022b2048(s); /* fall through */')
original=original.replace('func_ov002_022a215c','original').replace('0x04001000','(host_io+0x1000)')
original=original.replace('s->ids','s->icons').replace('s->task','s->ids').replace('s->changed','s->cursor')
original=original.replace('data_ov002_022d016c.value','data_ov002_022cf16c.dialogResult')
original=original.replace('Menu *','PcMenu *').replace('Obj *','PcMenuButton *')
for cast in ['(struct S *)','(ObjA16 *)','(int *)','(Self *)','(struct S022abf88 *)','(state_ov002_022ac028_t *)']:
    original=original.replace(cast,'')
rank=(root/'func_ov002_021aff90.c').read_text()
rank=rank[rank.index('void func_ov002_021aff90('):].replace('*(unsigned int *)(data_ov002_022cdc78 + 0xc)','data_ov002_022cdc78.count')
confirm=(root/'func_ov002_022a28a0.c').read_text()
confirm=confirm[confirm.index('void func_ov002_022a28a0('):].replace('struct S022abf88 *','PcMenu *')
confirm=confirm.replace('void *entry;','int entry;').replace('*(int *)(data_ov002_022d016c + 0xd44)','data_ov002_022cf16c.dialogResult')
for field,name in [('f4c','total'),('f68','entries'),('f20','index'),('f4','mode'),('fc','mask'),('f8','bits')]:
    confirm=confirm.replace('self->'+field,'self->'+name)
port=Path('pc/menu/update.c').read_text()
src=Path(__file__).with_name('review_menu_steps.inc').read_text()
pair(src.replace('/* BODIES */',rank+confirm+original+port[port.index('static void remove_rank'):]),[])
