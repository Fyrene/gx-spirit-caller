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

units=['links/reaction','reaction_text','reaction_step','reaction']
def solo(s):
    return s[:s.index('case 20:')]+s[s.index('case 30:'):]
base='../src/overlay002/func_ov002_'
ref=solo(body(base+'022465d4.c','func_ov002_022465d4'))
ref=ref.replace('func_ov002_022465d4','eur').replace('void *player','int player').replace('(int)buf','buf')
ref=ref.replace('char buf[','_Alignas(2) char buf[').replace('022461d8(buf)','022461d8((u16 *)buf)')
ref=ref.replace('data_ov002_022ce288.','Q.').replace('Q.player.ptr','Q.player').replace('Q.player.index','Q.player')
ref=ref.replace('Q.kind;','Q.kind[0];').replace('Q.active = 0','Q.count = 0').replace('case 1:', '/* fall through */ case 1:',1)
text=Path(base+'022461d8.c').read_text()
text=text[text.index('typedef union'):]
text=text.replace('data_ov002_022ce288','((unsigned char *)&data_ov002_022ce288)').replace('*(int *)(data_ov002_022d016c+0xcec)','D.turnPlayer')
ref=(text+ref).replace('(unsigned int)data_ov002_022cacbc','999')
gate=Path(base+'0229f9a4.sp1p2.c').read_text()
gate=gate[gate.index('    if (mode == 2) {'):gate.index('    self->active = 1;')]
gate=gate.replace('data_ov002_022d1a9c.f38','preference').replace('data_ov002_022d016c.result','D.dialogResult')
step=solo(Path('pc/reaction_step.c').read_text())
step=step[step.index('static _Noreturn'):].replace('int player = q->player;', '(void)link_flags; int player = q->player;')
pc=Path('pc/links/reaction.c').read_text()
prompt=Path('pc/reaction_text.c').read_text()
prompt=prompt[prompt.index('static int prompt_id'):]
common=Path('pc/reaction.c').read_text()
nextplayer=common[common.index('void pc_next_responder'):common.index('/* The original 02245100')]
src=Path(__file__).with_suffix('.inc').read_text().replace('/* GATE */',gate)
pair(src.replace('/* SOURCE */',ref+prompt+nextplayer+body('pc/reaction.c','pc_offer_message')+step+pc),['-Ipc/links'])
