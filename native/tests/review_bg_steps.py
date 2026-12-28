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

import struct,zlib
units=['script_providers','bg_update','bg_input','script_bg']
pack=Path('build/solo/pc-scripts.bin').read_bytes()
assert zlib.crc32(pack)==0x3de5feb5
stream=struct.unpack_from('<49915I',pack,12)
assert [stream[i+2] for i,v in enumerate(stream) if v>>24==0x6c and not v&65535]==[128,128]
edges={i:t for i,v,t in struct.iter_unpack('<III',pack[199672:199672+12*6940])}
roots={t for i,t in edges.items() if stream[i//4-1]>>24 in (112,113)}
assert roots=={864,186608}
rows=[]
labels=Path("../config/eur/arm9/symbols.txt").read_text()
for start,end,r in [(0x020c70e0,0x020c7260,864),(0x020fa8e0,0x020faca0,186608)]:
    for addr in [start,end]:assert f"data_{addr:08x} kind:data(any)" in labels
    for off in range(r,r+end-start,32):
        assert off in edges
        row=struct.unpack_from("<8i",pack,off+12)
        assert row[1]&255<=1 and (row[1]>>8)&255<=3 and not row[7]&~15
        rows.append("{0,"+",".join(map(str,row[1:]))+"}")
assert len(rows)==42
fn='func_02027180'
s=body('../src/main/'+fn+'.c',fn).replace(fn,'eur').replace('Obj *','PcScriptBg *')
s=s.replace('o->state','o->motion').replace('o->script','o->state.pc').replace('o->count','o->state.timer')
s=s.replace('State *state','PcMotionState *state').replace('Vec *pos','PcMotionVector *pos').replace('o->pos','o->position')
s=s.replace('state->v','state->vector').replace('motion.flag','motion.active').replace(' << 4',' * 16')
s=s.replace('(Entry **)o','&o->state').replace('(char *)o','&o->state').replace('q.id=(int)o','q.id=o')
s=s.replace('o->d4','o->layer').replace('o->d6','o->priority').replace('o->x','o->input.offset').replace('o->y','o->input.palette')
s=s.replace('(Record *)o->state.pc[1]','records').replace('o->record = r','o->record = (unsigned *)r')
s=s.replace('o->record = saved','o->record = (unsigned *)saved').replace('o->record->','((Record *)o->record)->')
s=s.replace('func_020278dc','load_record').replace('o->resource','o->input.name')
s=s.replace('((void **)o->state.pc[1])[idx]','paths[idx]').replace('(void *)o->state.pc[1]','paths[o->state.pc[1]]')
s=s.replace('int a,b,c,buf;', 'int a,b,c; void *buf;').replace('void *size = *(void **)&o->state.pc[2]','unsigned size = o->state.pc[2]')
bg=Path('pc/bg_input.c').read_text()
bg=bg[bg.index('int func_02027e44'):bg.index('int func_02028238')]
layers=Path('pc/script_bg.c').read_text()
layers=layers[layers.index('int func_02027ee4'):layers.index('int func_02027144')]
pc=Path('pc/bg_update.c').read_text()
pc=pc[pc.index('static int operand'):]+body('pc/script_providers.c',fn)
src=Path(__file__).with_suffix('.inc').read_text()
src=src.replace('/* ROWS */',','.join(rows))
pair(src.replace('/* SOURCE */',layers+bg+s+pc),[])
