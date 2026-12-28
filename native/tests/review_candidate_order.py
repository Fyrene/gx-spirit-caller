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
name='func_ov002_0227f03c'
units=['request/'+name]
pc=Path('pc/'+units[0]+'.c').read_text()
ref=body('../src/overlay002/'+name+'.c',name)
ids=sorted(set(re.findall('0x[0-9a-f]+',ref)))
ref=ref.replace(name,'eur').replace('int unused) {','int unused) { (void)unused;')
ref=ref.replace('data_ov002_022cdc78.types','data_ov002_022ce088')
ref=ref.replace('data_ov002_022cdc88','((struct Card *)data_ov002_022cdc88)')
ref=ref.replace('k<data_ov002_022cf16c','(u32)k<data_ov002_022cf16c')
ref=ref.replace('func_ov002_0227af30','stat_words')
pc=pc.replace('extern struct {','struct {')
ref=ref.replace('++(u32)k','(u32)++k').replace('case 0x100c:', '/* fall through */ case 0x100c:')
helpers=''
for i,(kind,fn,args) in enumerate(re.findall(r'extern (unsigned int|int) (\w+)\(([^)]*)\);',pc)):
    types=[a.strip().split()[0] for a in args.split(',')]
    params=','.join(t+' '+v for t,v in zip(types,'abc'))
    abc=','.join(v if j<len(types) else '0' for j,v in enumerate('abc'))
    ans='(seed+a+b+c)&1' if len(types)==3 else '(seed+a+b)&1' if len(types)==2 else '(seed+a)&1'
    if fn.endswith('1920'): ans='retry_only?0:((seed+a+b)&1)'
    if fn.endswith('e76c'): ans='blocked(a)'
    if fn.endswith('e784'): ans='find(a)'
    if fn[-4:] in ('e88c','e9d4','ecb4','edc4','e7e8'): ans='seed%7==1?first():-1'
    if fn=='Ov002_Random': ans='draw++%a'
    if fn in ('Card_GetAttack','Card_GetDefence'): ans='seed&4?1500:((seed+a+'+str(i)+')%6)*500'
    if fn=='Card_GetIcon': ans='(seed+a)%8'
    if fn=='Card_GetDeckLimit': ans='(seed+a)%4'
    helpers+=f'{kind} {fn}({params}){{record({i},{abc});return {ans};}}\n'
src=Path(__file__).with_suffix('.inc').read_text().replace('/* IDS */',','.join(ids))
pair(src.replace('/* SOURCE */',helpers+pc+ref),[])
