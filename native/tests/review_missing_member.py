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

base='../src/main/'
pc='pc/card_model.c'
m='func_02025fe4'
# Project the initialization prefix onto the native object.
ref=body(base+m+'.c',m).split(' data_02186af0=')[0]+' abort();}\n'
ref=ref.replace(m,'eur_model').replace('Obj *o,Input *in','PcCardObject *o,const PcCardInput *in')
ref=ref.replace('Saved saved; Archive archive; char path[32];','PcScriptState saved; (void)parent;').replace('Result *model; List *anim;','')
ref=ref.replace('o->saved','o->state').replace('Fill32(0,o,0x16c)','memset(o,0,sizeof *o)')
for i,k in enumerate(['154','158']):
    ref=ref.replace('*(int *)((char *)o+0x'+k+')',f'o->parameters[{i}]')
ref=ref.replace('o->pos','o->position').replace('in->pos','in->position').replace('o->rot.','o->rotation.')
ref=ref.replace('o->alpha','o->delta[0].x').replace('o->d4','o->delta[0].y').replace('o->d8','o->delta[0].z').replace('o->h162','o->attributes[1]')
ref=ref.replace('o->slots','o->axes').replace('.on=0','.active=0')
ref=ref.replace('o->b2=0; o->b1=1; o->b0=1; o->b5=1; o->top=15;','o->flags=2|1|32|(15<<12);').replace('o->b0=0','o->flags&=~1u')
ref=ref.replace('*(int *)((char *)o+0x94)','o->resources[0]').replace('*(int *)(Script_FindObject((Lookup *)Script_GetCurrent(),3,id)+0x94)','related(id)->resources[0]')
ref=ref.replace('o->a8','o->index').replace('o->loaded','o->borrowed')
ref=ref.replace('func_0207dd20(&archive,data_020c68ec,*(Header **)((char *)o+0x94))','mount(o->resources[0])')
units=['card_model','model_archive']
# Stop on entry to the EUR decoder. No null or dummy model bytes are consumed.
segment=body(base+m+'.c',m).split(' data_02186af0=')[1].split(' if(in->d)')[0]
segment=' data_02186af0='+segment
for i,k in enumerate(['154','158']):
    segment=segment.replace('*(int *)((char *)o+0x'+k+')',f'o->parameters[{i}]')
segment=segment.replace('data_02186af0','gObject3dState.flags').replace('data_02186af8','gObject3dState.reserved')
segment=segment.replace('o->a0','o->resources[3]').replace('(unsigned long)path','path').replace('model=func_0200b384((Source *)','return decode(')
ref=ref.split(' abort();}')[0]+' char path[32];'+segment+'}\n'
assert 'd->f20=s->f38;' in Path(base+'func_0200b384.c').read_text()
lookup=body(base+'func_0207dca8.c','func_0207dca8')
assert 'result = 0;' in lookup and 'if (FS_OpenFile(&buf, arg) != 0)' in lookup
raw=Path(pc).read_text()
member=raw[raw.index('static void *archive_member'):raw.index('static PcCardObject *related')]
model=body(pc,m).split('    Result *model =')[0]+'    return decode(o->resources[3]);}\n'
model=model.replace('PcScriptState state =', '(void)parent; PcScriptState state =')
model='\n'.join(line for line in model.splitlines() if 'fprintf' not in line)+'\n'
pair(Path(__file__).with_suffix('.inc').read_text().replace('/* SOURCE */',member+ref+model),[])
