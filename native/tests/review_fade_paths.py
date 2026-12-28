"""Run from native with the EUR image, private script pack and WINCC."""
import zlib
import struct
b=open("build/solo/pc-scripts.bin","rb").read()
assert zlib.crc32(b)==0x3de5feb5
a=list(struct.unpack_from('<49915I',b,12))
edges={i:(v,t) for i,v,t in struct.iter_unpack('<III',b[199672:199672+12*6940])}
o=199672+12*6940
starts=set(); listing=[]
for s in range(103):
 n,l=struct.unpack_from('<II',b,o);o+=8
 for j in range(l):
  addr,k=struct.unpack_from('<II',b,o);o+=8
  if k==5:
   starts.add(addr)
   if s==87:listing.append(addr)
def edge(i):
 return edges[i*4][1]//4
def walk(root,restrict=False):
 todo=[(root//4,(),None,())]
 seen=set()
 while todo:
  k=todo.pop()
  if k in seen:continue
  seen.add(k)
  i,stack,src,events=k
  w=a[i];op=w>>24
  def add(j,st=stack):
   todo.append((j,st,src,events))
  for j in events:todo.append((j,stack,src,()))
  if op==0xf0:continue
  if op==0x10:add(edge(i+1),stack+(i+2,));continue
  if op==0x11:add(stack[-1],stack[:-1]);continue
  if op==0xf8:add(edge(i+1));continue
  if op==0xf9:
   assert w>>16&255==0
   for j in range(w&255):add(edge(i+1+j))
   add(i+1+(w&255));continue
  if restrict and root in listing[:43]:
   # Cursors never request replacement. Card objects never request a cursor fade.
   forbidden=512 if root in listing[:2] else 8
   if op in (0xf5,0xf6):assert w>>16&255!=32
   if op==0xf7 and w&255==32:assert w>>8&255==5
   if w==0xfb002020 and a[i+1]==forbidden:
    add(edge(i+2));continue
  if op==0xfb:add(edge(i+2))
  if op==0xfc:events=tuple(sorted(set(events+(edge(i+2),))))
  if op==0xfd:events=()
  if op==0x6d:results.add((root,i*4,src))
  if 0x80<=op<=0x84 or op==0x4e:src=i*4
  length={0x80:2,0x81:4,0x82:2,0x83:4,0x84:3,0x85:3,0x86:1,0x87:1,0x88:1,0x89:3,0x8a:3,0x8b:2,0x8c:1,0x8d:1,0x8e:3,0x8f:2,0x90:1,0x4e:1 if w>>16&15==2 else 2,0x6b:4,0x6c:5,0x6d:2,0x6e:1,0x12:1,0xf2:1,0xf5:1,0xf6:1,0xf7:2,0xfa:2,0xfb:3,0xfc:3,0xfd:1,0xff:1}
  if op not in length:unknown.add((root,hex(w)));continue
  add(i+length[op])
results=set();unknown=set()
for root in starts:walk(root)
assert not unknown and len(starts)==77 and len(results)==200
assert len({i for r,i,t in results})==21
assert {r for r,i,t in results if t==182804}==set(listing[:2]+listing[3:43])
results.clear()
for root in starts:walk(root,True)
assert len(results)==36 and len({i for r,i,t in results})==21
assert not unknown and all(t is not None and 128<=a[t//4]>>24<=132 for r,i,t in results)
print("36 source paths across 21 fade sites",flush=True)
import sys
from pathlib import Path
sys.path.insert(0,str(Path.cwd()))
from prepare import read_file,unpack
rom=Path(sys.argv[1]).read_bytes()
animated=set()
for r,i,t in results:
    w=a[t//4]
    if w>>24<130:continue
    z=edges[t+4][1]+44*(w&65535)
    p=edges[z+4][1]
    path=b[p+12:p+108].split(b'\0')[0].decode()
    assert path.startswith('/trunk/') and path.lower().endswith('.lznclr')
    raw=read_file(rom,path[1:],ignore_case=True)
    if raw[0]==16:raw=unpack(raw)
    assert raw[16:20]==b'TTLP' and struct.unpack_from('<II',raw,32)==(512,16)
    assert len(raw)>=552
    animated.add(path)
assert len(animated)==5
for t in sorted(set(t for r,i,t in results if a[t//4]>>24 in (128,129))):
 w=a[t//4]
 z=edges[t+4][1]+32*(w&65535)
 p=edges[z][1]
 name=b[p+12:p+100].split(b'\0')[0].decode()
 if "card24" in name:
  assert name=="/card24/0000.5bg"
  continue
 raw=read_file(rom,name[1:],ignore_case=True)
 if raw[0]==16:raw=unpack(raw)
 size=512 if a[z//4+1]&255==1 else 32
 assert raw[16:20]==b"PALT" and len(raw)>=28+size
 if struct.unpack_from("<I",raw,24)[0]*2<size:
  assert name=="/trunk/sort.LZ5bg" and raw[284:288]==b"OBJD"
import re
def writes(name):
 s=Path('../src/overlay006/Ov006_UpdateList'+name+'.c').read_text()
 return re.findall(r'flags (?:\|=|=) (\w+);',s)
assert writes('Cards')==['0','OBJECT_SHOWN','0xc0','0x200','OBJECT_OFF']
assert writes('Cursors')==['0x8c9','0x20','0x8c9','0x20','0']
core=Path("../include/game/ov006_core.h").read_text()
assert "#define OBJECT_SHOWN 1 " in core and "#define OBJECT_OFF 4 " in core
assert "VALUE_FLAGS, 0x2c1)" in Path("../src/overlay006/Ov006_UpdateListCards.c").read_text()
assert not (1|4|0xc0|0x200|0x2c1)&8 and not (0x8c9|0x20)&512
assert all(not (a[t//4]>>16&255) for r,i,t in results)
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

units=['sprite_palette']
eur=body('../src/main/func_02029d40.c','func_02029d40').replace('func_02029d40','eur')
eur=eur.replace('Obj *o','PcScriptSprite *o').replace('int handle;','void *handle;').replace('int src =','void *src =')
eur=eur.replace('*(unsigned char *)&o->source','o->image.mode').replace('(int)&pal, o->source','&pal, o->set.colors')
eur=eur.replace('q.id = (int)o','q.id = o')
fields=dict(zip('active buffer b2 kind name start count step'.split(),'animate palette single set.mode image.name value duration counter'.split()))
eur=re.sub(r'o->(\w+)',lambda m:'o->'+fields.get(m[1],m[1]),eur)
s=Path('pc/sprite_palette.c').read_text()
pc=s[s.index('static unsigned colors'):s.index('int func_02029f74')]+s[s.index('static void *picture'):s.index('int func_02029d40')]+body('pc/sprite_palette.c','func_02029d40')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCE */',eur+pc),[])

# Use the actual transfer and allocator for all static picture sources.
sources=set()
for r,i,t in results:
    w=a[t//4]
    if w>>24>129:continue
    z=edges[t+4][1]+32*(w&65535)
    p=edges[z][1]
    name=b[p+12:p+100].split(b'\0')[0].decode()
    if 'card24' not in name:sources.add((name,a[z//4+1]&255))
assert len(sources)==4
code='''#define main original_main
#include "tests/review_sprite_banks.c"
#undef main
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
'''
for name,mode in sorted(sources):
    assert re.fullmatch(r'/trunk/[a-z_2]+\.LZ5bg',name)
    code+='''{
    const char *path="%s";
    unsigned char *raw=File_Load(path,4,0);
    CHECK(duel_block_length(raw)>=%d && !memcmp(raw+16,"PALT",4));
    for(int s=0;s<2;s++)fade(path,1,%d,s,raw+28);
    Task_InvokeLocked(raw);
    }
'''%(name,28+(512 if mode else 32),mode)
code+='printf("live sprite source transfers %%d\\n",transfers);return 0;}\n'.replace('%%d','%d')
# The included fixture ends main with an implicit return. Give the
# renamed function an explicit return when building the isolated test.
fixture=Path('tests/review_sprite_banks.c').read_text().rstrip()
# The raw owner retains bit 15, but 02029f74 emits only RGB555 even
# at zero amount. Use the complete EUR interpolation body for output.
draw=body('../src/main/func_02029f74.c','func_02029f74')
draw=draw.replace('func_02029f74(Obj *o)','eur_draw(PcScriptSprite *o,unsigned char *expected)')
for k,v in zip('b2 dest1 dest2 kind1 kind2 buffer step amount'.split(),
               'single image.palette set.palette image.mode set.mode palette counter value'.split()):
    draw=draw.replace('o->'+k,'o->'+v)
draw=draw.replace('func_02029c80(o, out, dest, size);','memcpy(expected+512+1024*o->screen+dest,out,size);')
fixture=fixture.replace('static void fade(',draw+'static void fade(')
fixture=fixture.replace('memcpy(expected+512+1024*screen,data,size);',
    'PcScriptSprite ref=o; ref.value=0;ref.duration=2;ref.counter=1;CHECK(eur_draw(&ref,expected));')
code=code.replace('#include "tests/review_sprite_banks.c"',fixture[:-1]+'return 0;}')
with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'sources.c'
    test.write_text(code)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(Path(sys.argv[1]).resolve())],cwd='build/solo',check=True)
