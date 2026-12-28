"""Use original solo predicates against the linked owners on each target."""
from pathlib import Path
import subprocess as sp
import os,sys,shlex
from review_ai_choice import compare_batch

out=Path(sys.argv[1])
def project(key,s):
    for old,new,count in [('*(int *)(data_ov002_022d1b7c + 0xc54)','data_ov002_022d1b7c.mode',27),
                          ('data_ov002_022d1af8','&data_ov002_022d1af8',3),
                          ('data_ov002_022d1400','&data_ov002_022d1400.state',7)]:
        assert s.count(old)==count
        s=s.replace(old,new)
    return s
neg={'Ov002_IsScreenCommandBusy':('022d1b7c.mode','022d1b7c.flag')}
compare_batch(out,'shared-views',neg.keys(),project,neg)
src=Path('../src/overlay002')
gate=(src/'func_ov002_021ca6f8.c').read_text().replace('func_ov002_021ca6f8','eur_gate').replace('func_ov002_021b1cf0','eur_count')
count=(src/'func_ov002_021b1cf0.c').read_text().replace('func_ov002_021b1cf0','eur_count')
count=count.replace('#include "ov002_core.h"','''/* Only the two original word offsets. */
struct Turn { char pad[0xcec]; int f_cec; char gap[0x1c]; int f_d0c; };
extern struct Turn data_ov002_022d016c;
#define D016C (&data_ov002_022d016c)''')
(out/'gate.c').write_text(gate)
(out/'count.c').write_text(count)
for t,cc in [('host','cc'),('win64',os.environ['WINCC'])]:
    exe=out/(t+'.exe')
    sp.run(shlex.split(cc)+['-DGX_DIRECT','-std=c11','-O2','-Wall','-Wextra','-Werror',
        '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include',
        'tests/review_busy.c',out/'gate.c',out/'count.c','build/direct/'+t+'/libgxpc.a',
        '-lm','-o',exe],check=True)
    sp.run((['wine'] if t=='win64' else [])+[exe],check=True)
