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
units=['field_open','field_entry']
s=orig('a3b84')
s=s[s.index('void func_ov002_022a3b84('):].replace('func_ov002_022a3b84(Sequence','eur_start(PcFieldSequence')
s=s.replace('(int)&m','&m').replace('m._','m.m').replace('(u32)data','(uintptr_t)data')
s=s.replace('(int *)0x04000050','&H(80)').replace('(volatile u16 *)0x04000050','&H(80)').replace('*(volatile u32 *)0x04000000','W(0)')
s=s.replace('func_ov002_022a57b8(&p->state','eur_enter(&p->state')
e=orig('a57b8')
e=e[e.index('typedef struct'):e.index('extern int GraphicsLoad_Init')]+e[e.index('void func_ov002_022a57b8('):].replace('func_ov002_022a57b8','eur_enter')
e=e.replace('OS_SPrintf','sprintf').replace('GraphicsLoad_Init(&o)','memset(&o,0,sizeof o)').replace('GraphicsLoad_Run(&o)','tiles(o.task,o.bg,o.fc,o.f10)')
e=e.replace('File_Load','duel_file_load').replace('Task_Invoke','duel_free')
pc=Path('pc/field_open.c').read_text()
head=pc[:pc.index('static void load_field_image')]
pc=pc[pc.index('void func_ov002_022a3b84('):].replace('/* Opening branches','#undef func_ov002_022a392c\n#undef func_ov002_022a3f44\n/* Opening branches')
entry=body('pc/field_entry.c','func_ov002_022a57b8')
names=[string(x) for x in struct.unpack_from('<6I',data,0x022cbe28-base)]
fmt=string(0x022cbfec)
assert all(len(fmt%n)<32 for n in names)
paths='static char *data_ov002_022cbe28[]={'+','.join(map(json.dumps,names))+'};\n'
for addr in (0x022cbfec,0x022cc008):
    paths+='static char data_ov002_%08x[]=%s;\n'%(addr,json.dumps(string(addr)))
src=Path(__file__).with_suffix('.inc').read_text()
from overlay_data import backwards
image=Path(sys.argv[1]).read_bytes()
off,_,base,length=struct.unpack_from('<4I',image,32)
raw=image[off:off+length]
arm=backwards(raw,length+int.from_bytes(raw[-4:],'little'))
table=arm[0x020bef80-base:0x020c2f80-base]
assert len(table)==16384
paths+='const short gSinCosTable[]={'+','.join(map(str,struct.unpack('<8192h',table)))+'};'
pair(head+paths+chr(10)+src.replace('/* SOURCES */',e+s+pc+entry),[])

units=['board_effects']
base,data=overlay(image,2)
assert '%' not in string(0x022cd07c) and len(string(0x022cd07c))<32
assert all(len(string(0x022cd000)%i)<32 for i in range(8192))
paths=''
for addr in (0x022cd000,0x022cd07c):
    paths+='static char data_ov002_%08x[]=%s;\n'%(addr,json.dumps(string(addr)))
eur=orig('bbcb4').split('#include <runtime/stdio.h>')[1]
eur=eur[:eur.index('extern Pair')]+eur[eur.index('int func_ov002_022bbcb4'):]
eur=eur.replace('func_ov002_022bbcb4','eur_move').replace('sprintf(self + 0xab4, data','sprintf(self + 0xab4, "%s", data')
eur=eur.replace('    case 1:', '    /* fall through */\n    case 1:')
pc=Path('pc/board_effects.c').read_text()
pc=pc[pc.index('static unsigned move_flags'):]
pc=pc[:pc.index('\n}',pc.index('int func_ov002_022bbcb4'))+2]
pc=pc.replace('data_ov002_022d28fc.slots','data_ov002_022d28fc')
src=Path(__file__).with_name('review_board_move.inc').read_text()
pair(paths+src.replace('/* SOURCES */',eur+pc),[])
