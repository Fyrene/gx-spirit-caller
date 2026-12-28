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

units=['message/board_update']
import sys,re,json
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
pc=Path('pc/message/board_update.c').read_text()
raw=Path('../src/overlay002/func_ov002_022b595c.c').read_text()
ref=raw[raw.index('typedef struct { u16 a'):raw.index('extern Zone')]+raw[raw.index('#define GET'):raw.index('extern int func_ov002_022b95cc')]+raw[raw.index('static inline int sameZone'):]
ref=ref.replace('(int)self','self').replace('(unsigned char *)','(char *)')
for symbol in ['Context','Zone','Vec','Card','data_ov002_022cccbc','data_ov002_022d1410','data_ov002_022d28fc','func_ov002_022b595c','func_ov002_022b9420','func_ov002_022b94b8']:
    ref=re.sub(r'\b'+symbol+r'\b','ref_'+symbol,ref)
ref=ref.replace('data_ov002_022cd73c.player','data_ov002_022cd73c[1]').replace('data_ov002_022d0f2c.music','33')
ref=ref.replace('    void *handle;', '', 1)
ref=ref.replace('name,data_ov002_022ccfec);','name,"%s",data_ov002_022ccfec);')
types,ref=ref.split('#define GET')
src=Path(__file__).with_suffix('.inc').read_text()
names=re.findall(r'case (\d+): (func_ov002_\w+)\(',ref.split('if (self->d44')[0])
assert len(names)==27
dispatch='\n'.join(f'#define {fn}(p) advance((p),{idx})' for idx,fn in names)
src=src.replace('/* HEAD */',pc[:pc.index('#define SET')]+types+dispatch)
src=src.replace('/* EUR */','#define GET'+ref).replace('/* PC */',pc[pc.index('#define SET'):])
for n in [0x022ccfd8,0x022ccfec,0x022cd000]:
    fmt=data[n-base:].split(b'\0',1)[0].decode()
    if n!=0x022ccfec:assert all(len(fmt%i)<32 for i in range(8192))
    else:assert '%' not in fmt and len(fmt)<32
    src=src.replace('/* %08x */'%n,json.dumps(fmt))
src=src.replace('/* TABLE */',','.join(map(str,data[0x022cccbc-base:0x022cccbc-base+102])))
pair(src,['-Ipc/message'])
