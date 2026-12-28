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

units=['card_model','card_update','script_providers']
base='../src/main/'
pc='pc/card_model.c'
m='func_02025fe4'
t='func_02026b38'
# Capture failure at the archive boundary before any model is parsed.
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
model=body(pc,m).split('    gObject3dState.flags')[0]+'    abort();}\n'
model=model.replace('PcScriptState state =', '(void)parent; PcScriptState state =')
track=body(pc,t).split('    Context *t')[0]
# For the failed mount, select a pose and use the actual native
# archive_member call instead of treating a non-null slot as success.
track=track+body(pc,t).split('    if (!*slot)\n        return 0;\n')[1].split('            if ((size_t)replacement')[0]+'abort();}}abort();}\n'
old=body(base+t+'.c',t).split('    if ((flags & 1)')[0]+'    abort();}\n'
old=old.replace(t,'eur_track').replace('Main *o','PcCardObject *o').replace('Info *info','const PcCardInput *info')
old=old.replace('P *p = &o->p;','(void)flags;').replace('Archive archive;','').replace('char name[0x20];','')
old=old.replace('p->arr[idx]','o->resources[1+idx]').replace('p->b0','o->borrowed').replace('p->w0','o->resources[0]')
old=old[:old.index('        char *base')]+'        v=related(o->index)->resources[1+idx];\n'+old[old.index('        o->resources[1+idx] = v;'):]
old=old.replace('info->resource','info->file').replace('func_0207dd20(&archive, data_020c68ec, (Header *)v)','mount(v)')
loader=body(pc,'pc_load_card_command').replace('abort();','return -1;')
loader='\n'.join(line for line in loader.splitlines() if 'fprintf' not in line)+'\n'
def branch(path,op,nxt):
    return Path(path).read_text().split('case 0x'+op+':')[1].split('case 0x'+nxt+':')[0].strip()
src=Path(__file__).with_suffix('.inc').read_text()
cases=''
for op,nxt in [('42','43'),('60','61')]:
    arm=branch(base+'func_02024630.c',op,nxt).replace('o->pc','o->state.pc')
    arm=arm.replace('(Config *)o->state.pc[1]','inputs').replace('(Info *)&((Config *)o->state.pc[2])[n]','inputs+n')
    arm=arm.replace(m,'eur_model').replace(t,'eur_track')
    cases+='case 0x'+op+':'+arm+'\n'
native=branch('pc/card_update.c','60','61').replace('invalid_command(word, "track");','return -1;')
src=src.replace('/* SOURCE */',ref+model+old+track+loader).replace('/* EUR */',cases).replace('/* TRACK */',native)
pair(src,[])
