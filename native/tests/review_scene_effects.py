"""Run from native with WINCC and the EUR image."""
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

import sys,struct,json
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
def string(addr):
    return data[addr-base:].split(b'\0',1)[0].decode('ascii')
def orig(key):
    return Path('../src/overlay002/func_ov002_022'+key+'.c').read_text()
units=['message/field_effects']
path='pc/message/field_effects.c'
s=Path(path).read_text()
pc=s[s.index('typedef struct'):s.index('int func_ov002_022bb6fc')]
pc+=s[s.index('static void locate'):s.index('int func_ov002_022bb294(')]
eur=''
for k in ('bb294','bc4fc','bca80'):
    name='func_ov002_022'+k
    pc+=body(path,name)
    a=orig(k)
    a=a[a.index('static inline int contains'):] if 'static inline int contains' in a else a[a.index('int '+name):]
    a=a.replace(name,'eur_'+k).replace('contains','contains_'+k)
    a=a.replace('data_ov002_022d28fc','slots').replace('data_ov002_022d1af8[1]','hud')
    a=a.replace('data_ov002_022d0f2c[0x36]','37').replace('entry = func_ov002_022bdf30','entry = (char *)func_ov002_022bdf30')
    a=a.replace('sprintf(self + 0x9c4, data','sprintf(self + 0x9c4, "%s", data')
    eur+=a+'\n'
a=orig('b95cc')
eur+=a[a.index('typedef union'):a.index('extern char')].replace('pad[0xc50]','pad[0xc4c]').replace('typedef struct { int active,id; } Effect;','typedef Pair Effect;')
a=a[a.index('static inline int special'):].replace('func_ov002_022b95cc','eur_popup')
a=a.replace('data_ov002_022d28fc','slots').replace('data_ov002_022d1af8[1]','hud')
a=a.replace('data_ov002_022d0f2c[0x36]','37').replace('(int)s,','s,')
eur+=a.replace('int i,found;', 'int found;').replace('0x94c,data','0x94c,"%s",data')
pc+=s[s.index('static int special_model'):s.index('int func_ov002_022b95cc(')]+body(path,'func_ov002_022b95cc')
assert '%' not in string(0x022ccfec) and len(string(0x022ccfec))<32
assert all(len(string(0x022ccfd8)%i)<32 for i in range(8192))
paths='static int data_ov002_022ccc48[]={'+','.join(map(str,struct.unpack_from('<5i',data,0x022ccc48-base)))+'};\n'
for addr in (0x022ccfd8,0x022ccfec):
    paths+='static char data_ov002_%08x[]=%s;\n'%(addr,json.dumps(string(addr)))
src=Path(__file__).with_suffix('.inc').read_text()
pair(paths+src.replace('/* TYPES */',orig('bb294').split('extern char')[0]).replace('/* SOURCES */',eur+pc),['-Ipc/message'])
