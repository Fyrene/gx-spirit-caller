"""Run from native with WINCC and the EUR image."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('void '+name+'(')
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
units=['field_keys']
s=orig('a74e0')
s=s[s.index('struct State'):s.index('typedef struct { unsigned short f0')]+s[s.index('static inline void CopyBits'):]
s=s.replace('func_ov002_022a74e0','eur_key').replace('gKeys','pad_input')
s=s.replace('data_ov002_022d0f2c.busy','busy').replace('data_ov002_022d0f2c.fc8','mode')
s=s.replace('data_ov002_022cd73c.player','data_ov002_022cd73c[1]').replace('.f0','.active')
s=s.replace('data_02104f50.page','opts.page').replace('(int)board','0')
column=orig('a6fec')
column=column[column.index('s32 func_'):].replace('s32','int').replace('gSave.unk4','options').replace('data_ov002_022cd73c.unk4','data_ov002_022cd73c[1]').replace('    int v;', '    (void)a; int v;')
tables=''
for p in range(0x022ca480,0x022ca4c0,16):
    tables+='const signed char data_ov002_%08x[]={%s};\n'%(p,','.join(map(str,struct.unpack_from('<16b',data,p-base))))
pc=Path('pc/field_keys.c').read_text().replace('extern struct {','static struct {')
src=Path(__file__).with_suffix('.inc').read_text().replace('/* PC */',pc)
pair(tables+src.replace('/* EUR */',column+s),[])
