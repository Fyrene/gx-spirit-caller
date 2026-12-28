"""Run from native with WINCC."""
from pathlib import Path
import sys, os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(source, flags, rom=None):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            win=target=='win64'
            args=[('Z:' if win else '')+str(rom)] if rom else []
            sp.run((['wine'] if win else [])+[exe]+args,cwd='build/solo' if rom else None,check=True)

name='func_ov002_022555a4'
units=['links/'+name,'queue_flag']
base='../src/overlay002/'
pc=Path('pc/'+units[0]+'.c').read_text()
ref=Path(base+name+'.c').read_text()
types=ref[0:ref.index('extern char')]
ref=body(base+name+'.c',name).replace(name,'eur').replace(' char *base;','')
ref=ref.replace('data_ov002_022d016c.w','D.turnPlayer').replace('data_ov002_022cf16c','((char *)&D)').replace('(int)&n','&n')
wrap=''
for n in ['Ov002_DestroySlots','Ov002_DestroySlot','func_ov002_021ded54']:
    wrap+=body(base+n+'.c',n).replace('int arg0','struct Node *arg0').replace('int a,','struct Node *a,').replace('Ov002_MoveSlotsByEffect','observed')
inc=Path(__file__).with_suffix('.inc').read_text()
inc=inc.replace('/* FIND */',Path(base+'Ov002_FindCard.c').read_text().replace('card->index*2','card->index*2u').replace('int p, j;', 'int p; unsigned j;'))
# Keep the original byte offsets while using the fixture's duel object.
flag=Path(base+'Ov002_QueueSetSlotFlag.c').read_text()
flag=flag[flag.index('void Ov002_QueueSetSlotFlag('):].replace('Ov002_QueueSetSlotFlag','eur_flag')
flag=flag.replace('(char *)data_ov002_022cf1ac','(char *)&D + 0x40').replace('if (arg3 !=','if ((unsigned)arg3 !=')
write=Path(base+'Ov002_WriteSlotFlag.c').read_text()
write=write[write.index('void Ov002_WriteSlotFlag('):].replace('(char *)data_ov002_022cf1ac','(char *)&D + 0x40')
ref=ref.replace('Ov002_QueueSetSlotFlag','eur_flag')
inc=inc.replace('/* FLAGS */',write+flag+Path('pc/queue_flag.c').read_text())
pair(types+inc.replace('/* SOURCE */',wrap+ref+pc),['-Ipc/links'])

if len(sys.argv)>1:
    # Feed the EUR wrappers to the same linked movement engine as the port.
    linked=Path('tests/review_trap_linked.inc').read_text()
    decl=Path(base+name+'.c').read_text()
    decl=decl[decl.index('extern unsigned int Card_GetIcon'):decl.index('extern int Ov002_DestroySlot')]
    decl+='extern int Ov002_SendSlotToGraveByCardId(int,int,int,u16);'
    bridge='''static int observed(struct Node *node,u32 mask,int kind,int flags){
        Card021c1e44 prefix;
        memcpy(&prefix,node,sizeof prefix);
        return (int)Ov002_MoveSlotsByEffect(&prefix,mask,kind,flags);
    }'''
    original=types+decl+bridge+wrap+flag+ref
    original=original.replace('Ov002_DestroySlot','eur_destroy').replace('func_ov002_021ded54','eur_move')
    pair(linked.replace('/* REFERENCE */',original),[],Path(sys.argv[1]).resolve())
