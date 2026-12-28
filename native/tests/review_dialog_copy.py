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

units=['request/func_ov002_02269ba0','commands/show_prompt','request/text','request/number']
n='func_ov002_02269ba0'
eur=body('../src/overlay002/'+n+'.c',n).replace(n,'original')
for key,value in [('022d016c.state','requestState'),('022d016c.result','dialogResult'),('022d016c.player','turnPlayer'),('022d0e6c.result','replyValues[0]')]:
    eur=eur.replace('data_ov002_'+key,'duel.'+value)
eur=eur.replace('data_ov002_022cf178','((char*)&duel+12)').replace('data_ov002_022cf16c','((char*)&duel)')
eur=eur.replace('func_ov002_021ae430','pc_request_name').replace('(const char *)0x1ac','DialogText_Get(0x1ac)').replace('(const char *)0x129','DialogText_Get(0x129)')
eur=eur.replace('func_ov002_0229cf10','pc_request_number').replace('func_ov002_021ae400(player,(int)buf2)','pc_request_text(player,buf2)')
eur=eur.replace('func_ov002_021ae4bc','eur_prompt')
name='func_ov002_021ae4bc'
prompt=body('../src/overlay002/'+name+'.c',name).replace(name,'eur_prompt')
prompt=prompt.replace('int result','char *result').replace('Ov002_FormatText(buf, self, result);','pc_expand_text(buf,DialogText_Get(self),"%s",result);').replace('return func_ov002_0229ade0(0x31, 1, (int)buf, idx);','pc_show_prompt_text(1,buf,idx);return 1;')
pc=body('pc/commands/show_prompt.c',name)
s=Path('pc/menu/update.c').read_text()
mask=s[s.index('        s->mask |='):s.index('        break;',s.index('        s->mask |='))]
mask=mask.replace('func_ov002_0229f788(s);','return 1;')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',prompt+pc+eur).replace('/* CONFIRM */',mask),[])
