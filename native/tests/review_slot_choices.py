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

units=['resolve/func_ov002_02229b54','resolve/func_ov002_02240f88']
def source(i):
    name=units[i].split('/')[1]
    return body('../src/overlay002/'+name+'.c',name).replace(name,'eur'+str(i))
a=source(0).replace('(int)self','self').replace('(int (*)(void *, int, int))','')
a=a.replace('(int)func_ov002_','func_ov002_').replace('func_ov002_021','fit_func_ov002_021').replace('fit_func_ov002_021ae400','func_ov002_021ae400')
a=a.replace('data_ov002_022d0e6c','((char *)&data_ov002_022cf16c+0x1d00)').replace('data_ov002_022d016c','((char *)&data_ov002_022cf16c+0x1000)')
b=source(1).replace('struct Self *self','PcTrigger *self').replace('self->code','self->id').replace('self->flags.side','self->side')
b=b.replace('int callback;', 'PcFit *callback=NULL;').replace('(int)func_ov002_', 'func_ov002_')
b=b.replace('data_ov002_022ce288.step','step').replace('data_ov002_022ce288.current','current')
b=b.replace('func_ov002_021ae400(self->side, (int)buffer)','pc_request_text(self->side,buffer)')
import re
catalog=Path('pc/effects/catalog.c').read_text()
assert set(re.findall(r'\{ (0x\w+),.*Choose_(?:func_ov002_02240f88|Ov002_ChooseShift) ',catalog))=={'0x1327','0x140a','0x1719'}
assert 'return func_ov002_02240f88(self, other)' in Path('pc/resolve/Ov002_ChooseShift.c').read_text()
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* A */',a).replace('/* B */',b),[])
