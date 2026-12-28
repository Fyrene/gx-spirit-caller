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
