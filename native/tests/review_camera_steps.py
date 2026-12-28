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

import re
units=['script_camera','script_providers','script_motion']
def ref(id):
    fn='func_02023'+id
    s=body('../src/main/'+fn+'.c',fn)
    fields=dict(zip('pc timer a b c d sa sb sc c8 ca cc b0 b1'.split(),
                    'state.pc state.timer eye target up offset move_eye move_target move_offset priority alpha color active visible'.split()))
    s=re.sub(r'o->(\w+)',lambda m:'o->'+fields[m[1]],s)
    s=s.replace('Obj *','PcCameraScript *').replace('Vec *','PcMotionVector *').replace('.v=','.vector=')
    s=s.replace('0x4000008','(host_io+8)').replace('0x4000000','host_io')
    s=s.replace('*(signed short *)(p + 0xc8)','((PcCameraScript *)p)->priority')
    s=s.replace('struct F02023f4c','PcCameraScript').replace('self->fcc','self->color').replace('self->fca','self->alpha')
    s=s.replace('((char *)o,','(&o->state,').replace(' << 4;',' * 16;').replace('0x6800000','host_vram')
    return s.replace('func_0202359c','eur')
pc=Path('pc/script_camera.c').read_text()
pc=pc[pc.index('static void layers'):pc.index('int func_02023478')]+pc[pc.index('static int operand'):]
pc+=body('pc/script_providers.c','func_0202359c')
video=Path('video_memory.c').read_text()
i=video.index('void pc_reset_camera_banks')
reset=video[i:video.index('\n}',i)+2]
assert 'host_vram[0xa4000]' in Path('video_transfer.h').read_text()
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCE */',reset+pc+''.join(map(ref,['eb8','f28','f4c','59c']))),[])
