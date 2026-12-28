"""From native with WINCC. Compare the whole kind-3 command loop."""
from pathlib import Path
import sys,os,shlex,subprocess as sp,tempfile,re

def body(path,name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

graph={}
exec(Path('tests/review_dispatch_steps.py').read_text().split('from pathlib import Path')[0],graph)
sites=sorted(i for i,k in graph['sites'] if k==3 and 0x40<=graph['a'][i]>>24<=0x6e)
ops=list(range(0x40,0x6b))+[0x6e]
assert len(sites)==2409
assert {graph['a'][i]>>24 for i in sites}==set(ops)-{0x4c,0x5c}
base=Path('../src/main')
source=(base/'func_02024630.c').read_text()
flags=next(l for l in source.splitlines() if l.endswith('} Flags;')).replace('Flags;','EurFlags;')
ref=source[source.index('#define EVAL'):]
ref=ref.replace('func_02024630(Obj *o)','eur(PcCardObject *o)').replace('Settings *settings = &data_0219a8ec;', '')
ref=ref.replace('o->flags.', '((EurFlags *)&o->flags)->').replace('o->target->busy.b1','o->target->active')
ref=ref.replace('o->pc','o->state.pc').replace('o->timer','o->state.timer')
ref=ref.replace('q.id=(int)o','q.id=o').replace('Vec *pos','PcCardVector *pos').replace('<<4;','*16;')
for old,new in [('pos','position'),('rot','rotation'),('v3','delta[0]'),('v4','delta[1]'),('v5','delta[2]'),
                ('h162','attributes[1]'),('h164','attributes[2]'),('h166','attributes[3]'),
                ('w6c','shape.vertices'),('w70','shape.uv'),('w74','shape.texture')]:
    ref=ref.replace('o->'+old,'o->'+new)
for i in range(6):
    ref=ref.replace('o->s%d'%i,'o->axes[%d]'%i)
ref=ref.replace('].v=','].vector=').replace('].flag)','].active)')
ref=ref.replace('(Entry **)o','&o->state').replace('(char *)o,','&o->state,')
# Adapt the 32-bit relocation operands without using PC cursor logic.
ref=ref.replace('((Config *)o->state.pc[1])[n].w[1]','shapes[n].vertices')
ref=ref.replace('((Config *)o->state.pc[1])[n].w[2]','shapes[n].uv')
ref=ref.replace('Config *c=(Config *)o->state.pc[1]','PcCardInput *c=inputs')
ref=ref.replace('(Info *)&((Config *)o->state.pc[2])[n]','inputs+n')
ref=ref.replace('((Config *)o->state.pc[1])[n]','shapes[n]').replace('Config c=','PcCardShape c=')
ref=ref.replace('c.w[5]','c.texture_address').replace('c.w[6]','c.palette')
ref=ref.replace('((void **)o->state.pc[1])[n]','paths[n]').replace('(void *)o->state.pc[1]','paths[0]')
ref=ref.replace('unsigned char *c=(unsigned char *)&shapes[n];','unsigned char *c=(unsigned char *)&shapes[n].format;')
for i in range(4):ref=ref.replace('c[0x1%d]'%i,'c[%d]'%i)
for old,new in [('id','mode'),('x','width'),('y','height'),('enabled','values[5]')]:
    ref=ref.replace('settings->rec.'+old,'data_0219a8ec.work.'+new)
ref=ref.replace('(Rec_0200bff4 *)&settings->rec','&data_0219a8ec')
ref=re.sub(r'\((?:struct Obj0200c\w+|state_0200c\w+|Obj_0200c79c|Table_0200c23c|char) \*\)o->target','o->target',ref)
ref=re.sub(r'\(struct Obj02026\w+ \*\)o,','o,',ref)
ref=ref.replace('func_0200c824(o->target,n,o->state.pc[1])','func_0200c824(o->target,n,(const unsigned *)paths[0])')
for name,field in [('02026e38','flags'),('02026ed8','parameters[0]'),('02026f28','parameters[1]')]:
    fn='func_'+name
    fnbody=body(base/(fn+'.c'),fn)
    fnbody=re.sub(r'struct \w+ \*obj','PcCardObject *obj',fnbody)
    if field=='flags':
        fnbody=fnbody.replace('obj->flags','((Top *)&obj->flags)->bits')
    else:fnbody=fnbody.replace('obj->flags','obj->'+field)
    ref=fnbody+ref
for name,field,index,mask,table in [('0200c078','addr','index',0x4000000,'textures[idx].w18'),
                                    ('0200c284','addr2','index2',0x8000000,'palettes[idx].f8')]:
    fn='func_'+name
    fnbody=body(base/(fn+'.c'),fn).replace('void *a','Context *a')
    fnbody=re.sub('unsigned int v = .*;', 'unsigned int v = '+table+';',fnbody)
    fnbody=fnbody[:fnbody.index('    *(unsigned int *)')]+f'''    a->{field}=val; a->{index}=idx;
    a->flags2 |= {mask}; unsigned v1=1; memcpy(gSharedState.pad020,&v1,4);
    return 1;
}}
'''
    ref=fnbody+ref
pc=body('pc/card_model.c','pc_load_card_command')+body('pc/card_shape.c','pc_load_shape_command')
pc+=body('pc/script_providers.c','func_02024630')
src=Path(__file__).with_suffix('.inc').read_text().replace('/* SOURCE */',pc+flags+ref)
src=src.replace('/* SITES */',',\n'.join('{'+','.join(hex(x) for x in graph['a'][i:i+4])+'}' for i in sites))
units=['card_model','card_shape','card_update','script_providers']
def pair(source, flags, rom=None):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            win=target=='win64'
            args=[('Z:' if win else '')+str(rom)] if rom else []
            sp.run((['wine'] if win else [])+[exe]+args,cwd='build/solo' if rom else None,check=True)

pair(src,[])

if len(sys.argv)>1:
    import struct
    sys.path.insert(0,str(Path.cwd()))
    from overlay_data import backwards
    rom=Path(sys.argv[1]).resolve()
    data=rom.read_bytes()
    s,_,base,n=struct.unpack_from('<4I',data,32)
    arm=backwards(data[s:s+n],n+struct.unpack_from('<I',data,s+n-4)[0])
    # Choose a one-node plane used by a float request.
    views=[struct.unpack_from('<hhh16xBB',arm,0x020c9694-base+i*24) for i in range(614)]
    plane,guard=next((f,g) for _,f,g,_,h in views if h&12 and g!=0)
    parts={1177:(82,2),26146:(1,10),49188:(94,6)}
    tracks=sorted({(*parts[root],i-root) for i,k,_,_,root in graph['seen'] if k==3 and graph['a'][i]>>24==0x60})
    assert len(tracks)==18
    code=Path('tests/review_card_linked.inc').read_text()
    code=code.replace('/* TRACKS */',','.join('{%d,%d,%d}'%t for t in tracks))
    code=code.replace('/* GUARD */',str(guard))
    pair(code.replace('/* PLANE */',str(plane)),[],rom)
