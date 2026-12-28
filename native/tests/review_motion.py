"""Offline EUR reference for both motion entry points. Never used by a game build."""
from pathlib import Path
import tempfile,sys,struct,os,shlex,subprocess
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import backwards
raw=Path(sys.argv[1]).read_bytes()
pos,_,base,n=struct.unpack_from('<4I',raw,32)
arm=raw[pos:pos+n]
image=backwards(arm,n+int.from_bytes(arm[-4:],'little'))
assert struct.unpack_from('<II',image,0x020c6894-base)==(0x02022a80,0x02022af4)
for addr in (0x02022908,0x02022a7c):
    assert struct.unpack_from('<I',image,addr-base)[0]==0x020c6894
# Conservative superset of every aligned command for the five motion owners.
# Include operands and data. Any unsupported nonzero-duration selector must
# instead belong to a NUL-delimited EUR asset name (never a command root).
import zlib
pack=Path('build/solo/pc-scripts.bin').read_bytes()
assert struct.unpack_from('<4sII',pack)==(b'GXS6',199660,6940)
assert zlib.crc32(pack)==0x3de5feb5
stream=pack[12:199672]
edges={t for _,_,t in struct.iter_unpack('<III',pack[199672:199672+12*6940])}
offset=199672+12*6940
starts=set()
for _ in range(103):
    count,size=struct.unpack_from('<II',pack,offset)
    offset+=8
    assert count<=size<=128
    for _ in range(size):
        addr,kind=struct.unpack_from('<II',pack,offset)
        assert kind<7 and addr%4==0
        starts.add(addr)
        offset+=8
names=0
for i,(w,) in enumerate(struct.iter_unpack('<I',stream)):
    if w>>24 not in (0x23,0x25,0x26,*range(0x47,0x4d),0x77,0x8a,0xa0,0xa4,0xa5,0xa8):
        continue
    if not (w&65535) or ((w>>16)&15)<=2:
        continue
    j=4*i
    l=stream.rfind(b'\0',0,j)+1
    r=stream.find(b'\0',j)
    name=stream[l:r]
    assert r>=j+4 and name.isascii() and name.decode().isprintable(),(j,name[:32])
    assert name.startswith((b'/',b'duel_win_')) and name+b'\0' in image
    assert l in edges or name==b'/effect/e0003_hikari.narc.LZ'
    assert not starts.intersection(range(l,r)) and not edges.intersection(range(l+1,r))
    names+=1
print(names,'unsupported selector candidates all in EUR asset names')
out=Path(tempfile.mkdtemp(dir='build',prefix='review-motion-')).resolve()
print(out,flush=True)
refs=[]
for key in ('02022644','0202290c'):
    s=Path('../src/main/func_'+key+'.c').read_text()
    def edit(old,new,n=1):
        global s
        assert s.count(old)==n,(key,old)
        s=s.replace(old,new)
    edit('extern void *Script_GetFrame','extern unsigned Script_GetFrame')
    edit('extern void *func_02022608','extern int *func_02022608')
    edit(' << 4;', ' * 16;',3)
    edit('extern int (*data_020c6894[])(int, int, State *, Vec *, Vec *);','''
#include <string.h>
_Static_assert(sizeof(State)==16 && sizeof(Vec)==12 && sizeof(Entry)==12,"EUR motion");
extern int Vector_Interpolate(int,int,int *,int *,int *);
extern int func_02022af4(int,int,int,int *,int *);
static int linear(int a,int b,State *s,Vec *v,Vec *result){
    int p[3],q[3],r[3];
    memcpy(p,&s->v,12); memcpy(q,v,12);
    int ret=Vector_Interpolate(a,b,p,q,r);
    memcpy(result,r,12); return ret;
}
static int shake(int a,int b,State *s,Vec *v,Vec *result){
    int q[3],r[3]; (void)s;
    memcpy(q,v,12);
    int ret=func_02022af4(a,b,0,q,r);
    memcpy(result,r,12); return ret;
}
static int (*const data_020c6894[])(int,int,State *,Vec *,Vec *)={linear,shake};
''')
    edit('int func_'+key+'(', 'static int reference(')
    if key=='02022644':
        edit('extern int func_020225b4(int idx, int *src, int n);','')
        edit('func_020225b4(state->id, (int *)script, 1);',
             'memcpy(func_02022608(state->id,NULL),script,sizeof *script);')
    else:
        edit('Entry **slot;', 'int *slot;')
        edit('entry = *slot;', 'memcpy(&entry,slot,sizeof entry);')
    s+='''
int eur_KEY(void *base,void *state,void *output){
    State local; Vec vector;
    memcpy(&local,state,sizeof local); memcpy(&vector,output,sizeof vector);
    int ret=reference(base,&local,&vector);
    memcpy(state,&local,sizeof local); memcpy(output,&vector,sizeof vector);
    return ret;
}
'''.replace('KEY',key)
    file=out/(key+'.c')
    file.write_text(s)
    refs.append(str(file))
for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
    win=target=='win64'
    exe=out/('motion.exe' if win else 'motion')
    subprocess.run(shlex.split(compiler)+['-std=c11','-DGX_DIRECT','-O2','-Wall','-Wextra','-Werror',
        '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include',
        'tests/review_motion.c',*refs,'build/direct/'+target+'/libgxpc.a','-lm','-o',exe],check=True)
    subprocess.run((['wine'] if win else [])+[exe],check=True)
