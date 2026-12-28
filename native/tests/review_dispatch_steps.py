"""Run from native with the private solo pack and WINCC."""
import zlib
import struct
b=open("build/solo/pc-scripts.bin","rb").read()
assert zlib.crc32(b)==0x3de5feb5
a=list(struct.unpack_from('<49915I',b,12))
edges={i:(v,t) for i,v,t in struct.iter_unpack('<III',b[199672:199672+12*6940])}
o=199672+12*6940
roots=set()
credits=[]
for group in range(103):
 n,l=struct.unpack_from('<II',b,o);o+=8
 for j in range(l):
  addr,k=struct.unpack_from('<II',b,o);o+=8
  if group==101 and k==3:credits.append(addr//4)
  roots.add((addr//4,k))
def edge(i):
 return edges[i*4][1]//4
seen=set()
todo=[(i,k,(),(),i) for i,k in roots]
unknown=set()
replace=set()
sites=set()
while todo:
 t=todo.pop()
 if t in seen:continue
 seen.add(t)
 i,k,stack,events,root=t
 assert len(stack)<=4,t
 w=a[i];op=w>>24
 sites.add((i,k))
 def add(j,st=stack):
  todo.append((j,k,st,events,root))
 for j in events:todo.append((j,k,stack,(),root))
 if op==0xf0:continue
 if op==0x10:add(edge(i+1),stack+(i+2,));continue
 if op==0x11:
  if not stack:unknown.add((k,i,"empty"));continue
  add(stack[-1],stack[:-1]);continue
 if op==0xf8:add(edge(i+1));continue
 if op==0xf9:
  count=w&255
  mode=w>>16&255
  for j in range(count):
   if mode==2:replace.add(edge(i+j+1))
   else:add(edge(i+1+j),stack+(i+1+count,) if mode==1 else stack)
  add(i+1+count);continue
 if op==0xfe:replace.add(edge(i+1));continue
 if root==443 and i==568:
  assert not stack and w==0xfb002020 and a[i+1]==8
  add(edge(i+2));continue
 if op==0xfb:add(edge(i+2))
 if op==0xfc:events=tuple(sorted(set(events+(edge(i+2),))))
 if op==0xfd:events=()
 length={0x80:2,0x81:4,0x82:2,0x83:4,0x84:3,0x85:3,0x86:1,0x87:1,0x88:1,0x89:3,0x8a:3,0x8b:2,0x8c:1,0x8d:1,0x8e:3,0x8f:2,0x90:1,0x4e:1 if w>>16&15==2 else 2,0x6b:4,0x6c:5,0x6d:2,0x6e:1,0x12:1,0xf2:1,0xf5:1,0xf6:1,0xf7:2,0xfa:2,0xfb:3,0xfc:3,0xfd:1,0xff:1}
 length.update({0x20:1,0x21:1,0x22:3,0x23:3,0x24:3,0x25:3,0x26:3,0x27:1,0x28:1,0x29:3,0x30:1,0x31:3,0x32:3,
 0x40:2,0x41:4,0x42:2,0x43:3,0x44:1,0x45:1,0x46:3,0x4d:2,0x4f:2,0x50:2,
 0x56:2,0x58:1,0x60:3,0x61:1,0x67:3,0x68:3,0x69:3,0x6a:2,
 0x70:2,0x71:4,0x72:3,0x73:1,0x74:1,0x75:1,0x76:3,0x77:3,0x78:1,
 0xa0:3,0xa1:1,0xa2:1,0xa3:3,0xa4:3,0xa5:3,0xa6:1,0xa7:1,0xa8:3,0xa9:2,0xaa:1})
 for v in range(0x47,0x4d):length[v]=3
 for v in range(0x51,0x56):length[v]=1
 for v in range(0x57,0x67):length.setdefault(v,2)
 if op not in length:unknown.add((k,i,hex(w)));continue
 add(i+length[op])
print(len(roots),"roots",len(sites),"command sites, max depth",max(len(t[2]) for t in seen),flush=True)
assert len(roots)==458 and len(sites)==8264 and not unknown and not replace
assert max(len(t[2]) for t in seen)==2
for i,k in sites:
    w=a[i];op=w>>24;mode=w>>16&255
    if op in (245,246):assert mode<64
    if op in (246,247,250,251):assert w&255<64
    if op==249:assert (w>>8&255)<64 and mode<2
    if mode==1 and op in (242,255):assert w&65535<64
    if mode==1 and op in (247,250,251):assert a[i+1]&65535<64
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
units=['script_command','script_dispatch','script_slots']
# The shared routine has a return for tiles leaving the board. The
# cursor enters via a jump, never with OBJECT_LEAVE.
rules=Path('../include/game/ov021_core.h').read_text()
assert 'OBJECT_LEAVE = 8' in rules and 'PAIR_OBJECT_CURSOR = 2' in rules
assert 'OBJECT_ON | OBJECT_MOVE' in Path('../src/overlay021/Ov021_DealCards.c').read_text()
assert 'i + PAIR_OBJECT_TILE' in Path('../src/overlay021/Ov021_CompareCards.c').read_text()
assert 'VALUE_FLAGS) | OBJECT_MOVE' in Path('../src/overlay021/Ov021_ChooseCard.c').read_text()
assert credits[2]==443 and credits[5:15]==[479]+[490]*9
assert {(a[i],a[i+1]) for i,k,stack,e,r in seen if r==443 and a[i]>>24 in [245,246,247]}=={(0xf7000520,0xffef),(0xf7000520,0xff7f)}
assert all(x in rules for x in ["OBJECT_ON = 1,", "OBJECT_MOVE = 0x10,", "PAIR_OBJECT_TILE = 5,"])
assert {stack for i,k,stack,events,root in seen if i==596}=={(485,),(497,)}
def original(n):return body('../src/main/'+n+'.c',n)
make=original('Script_CreateObjects').replace('Rec *','PcScriptEntry *').replace('base + 0x18','base + offsetof(PcScriptSlot,entries)')
make=make.replace('r->arg = w','r->unk = token(w)').replace('r->kind','r->type').replace('r->result','r->ptr').replace('r->arg','r->unk')
drop=original('func_020214ac').replace('Obj *','PcScriptSlot *').replace('Rec *','PcScriptEntry *')
drop=drop[:drop.index('    char *base')]+'    if(!obj)obj=Script_GetCurrent();\n'+drop[drop.index('    for (i = 0;'):]
drop=drop.replace('obj->n','obj->count').replace('entry->kind','entry->type').replace('entry->value','entry->ptr')
drop=re.sub(r'\(Obj\d+ \*\)','',drop)
drop=drop.replace('Fill32(0, obj, 0x618)','memset(obj,0,sizeof *obj)').replace('obj->list','obj->script').replace('obj->flags','obj->unk8')
for i,(c,d) in enumerate(zip(['21c30','234f8','24024','24574','270d0','28790','2a27c'],['21cbc','23574','240a0','245e8','27144','28804','2a2f8'])):
    make=make.replace('func_020'+c,'create'+str(i))
    drop=drop.replace('func_020'+d,'release'+str(i))
ref=original('ScriptObject_RunCommand').replace('State *s','PcScriptState *s').replace('ScriptObject_RunCommand','eur')
ref=re.sub(r'\(unsigned \*\)s->pc\[(.*?)\]',r'token(s->pc[\1])',ref).replace('(unsigned *)*s->pc','token(*s->pc)')
ref=ref.replace('int mode, count, val; unsigned short timeout;','int val;').replace('int count, val; unsigned short timeout;','int val;')
ref=ref.replace('mode9 =','int count; mode9 =').replace('timeout =','unsigned short timeout =')
ref=ref.replace('int val;\n            mode5 =','mode5 =')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCE */',make+drop+ref+Path('pc/script_command.c').read_text()+Path('pc/script_dispatch.c').read_text()),[])
