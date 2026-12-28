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

units=['standby_phase','turn_bindings','standby_checks','target_filter']
n='func_ov002_02267fd4'
p='../src/overlay002/'+n+'.c'
eur=body(p,n).replace(n,'original')
s=Path(p).read_text()
types=s[s.index('struct Card {'):s.index('extern struct Global')]
eur=eur.replace('Ov002_AskYesNo((int)msg','ask(msg').replace('func_ov002_022592ec((int)func_','request(func_')
eur=eur.replace('    case 101:', '    /* fall through */\n    case 101:')
scan=body('pc/standby_checks.c','pc_standby_scan')
src=Path(__file__).with_suffix('.inc').read_text()
names=['gate'+str(i) for i in range(71)]
funcs=''.join('static int '+n+'(int p){return gate(p,'+str(i)+');}\n' for i,n in enumerate(names))
funcs+='const StandbyCheck pc_standby_checks[4]={'+','.join(names[:4])+'};\n'
funcs+='const StandbyCheck pc_standby_effects[67]={'+','.join(names[4:])+'};\n'
src=src.replace('/* TABLE */',funcs+scan).replace('/* ORIGINAL */',types+eur)
import re
names=re.findall(r'^(?:void|int|u32|char [*]) *([a-zA-Z0-9_]+)\(',src,re.M)
src=''.join('#define '+n+' test_'+n+'\n' for n in names if n.startswith(('Ov002_','func_','Card_','DialogText_')))+src
pair(src,[])
