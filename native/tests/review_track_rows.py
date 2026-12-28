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
            import shutil
            lib=Path(tmp)/'libgxpc.a'
            shutil.copyfile(f'build/direct/{target}/libgxpc.a',lib)
            obj=Path(tmp)/'script_data.o'
            sp.run(cc+['-c','pc/script_data.c','-o',obj],check=True)
            sp.run(['ar','rcs',lib,obj],check=True)
            sp.run(cc+[test,lib,'-lm','-o',exe],check=True)
            win=target=='win64'
            for pack in sys.argv[2:] or ['build/solo/pc-scripts.bin']:
                prefix='Z:' if win else ''
                sp.run((['wine'] if win else [])+[exe,prefix+rom,prefix+str(Path(pack).resolve())],
                       cwd='build/solo',check=True)

import sys
rom=str(Path(sys.argv[1]).resolve())
import json,struct
sys.path.insert(0,str(Path.cwd()))
from overlay_data import backwards
from prepare import word
graph={}
exec(Path('tests/review_dispatch_steps.py').read_text().split('from pathlib import Path')[0],graph)
a=graph['a']
owners={}
for i,k,stack,events,root in graph['seen']:
    if k==3:owners.setdefault(root,set()).add(i)
tracked={r for r,z in owners.items() if any(a[i]>>24==0x60 for i in z)}
assert tracked=={1177,26146,49188}
ops=set()
for r in tracked:
    loads=[]
    for i in owners[r]:
        op=a[i]>>24
        assert op!=0x43
        if op==0x42:loads.append(a[i+1])
        if op==0x60:
            ops.add(i)
            assert (a[i+1]>>16,a[i+2]) in [(0xff01,0x20f0de0),(0xff05,0x20f0de0),
                (4,0x20f7768),(5,0x20f7768),(0x181,0x20f79d0)]
    assert loads==[0x20f0de0]
assert len(ops)==18
for site in ops:
    if a[site+2]==0x20f79d0:
        slot=0x2e if site>=49188 else 0x2d
        if site<2000:
            assert a[site-3]==(0xfb002000|slot) and a[site-2] in (4,8)
            continue
        assert a[site-5]==(0xfb001000|slot) and a[site-4] in (4,8)
        assert graph['edge'](site-3)==site
data=Path(rom).read_bytes()
s,_,base,n=struct.unpack_from('<4I',data,32)
arm=backwards(data[s:s+n],n+word(data,s+n-4))
def name(p):
    ptr=word(arm,p-base)
    if not ptr:return 'NULL'
    return json.dumps(arm[ptr-base:ptr-base+48].split(b'\0')[0].decode('ascii'))
rows=[]
for p,l in [(0x020f0de0,614),(0x020f7768,14),(0x020f79d0,1)]:
    for i in range(l):
        fields=[name(p+44*i+j*4) for j in (0,1,2,4)]
        rows.append('{.file=%s,.model=%s,.animations={%s,NULL,%s}}'%tuple(fields))
views=[struct.unpack_from('<hhh16xBB',arm,0x020c9694-base+i*24) for i in range(614)]
assert sorted(r[1] for r in views)==list(range(614))
unit='pc/card_model.c'
fn='func_02026b38'
ref=body('../src/main/'+fn+'.c',fn).replace(fn,'reference')
ref=ref.replace('Main *o','PcCardObject *o').replace('Info *info','const PcCardInput *info')
ref=ref.replace('P *p = &o->p;','').replace('Archive archive;','')
ref=ref[:ref.index('    if (p->b0)')]+'    assert(!o->borrowed);\n    if (idx < 0)'+ref.split('} else if (idx < 0)')[1]
ref=ref.replace('p->arr[idx]','o->resources[1+idx]').replace('p->w0','o->resources[0]').replace('p->flags','o->animation')
ref=ref.replace('p->w10->w80','o->target->f80').replace('p->w10->w88','o->target->animdata')
ref=ref.replace('info->resource','info->file').replace('info->name80','info->animations[0]').replace('info->name88','info->animations[2]')
ref=ref.replace('func_0207dd20(&archive, data_020c68ec, (Header *)v)','(v!=NULL)').replace('func_0207dcf8(&archive);','')
ref=ref.replace('func_0200b59c((Src13 *)func_0207dca8((int)name))','lookup(v,name,0)')
ref=ref.replace('(Cont0200afc8 *)func_0200b614((Header *)func_0207dca8((int)name))','lookup(v,name,1)')
pc=Path(unit).read_text()
member=pc[pc.index('static void *archive_member'):pc.index('static PcCardObject *related')]
detach=pc[pc.index('static void detach_track'):pc.index('/* Main 02026b38')]
units=['card_model','animation_loader']
src=Path(__file__).with_suffix('.inc').read_text()
src=src.replace('/* TABLE */',',\n'.join(rows)).replace('/* VIEWS */',','.join('{%d,%d,%d}'%(f,g,h) for _,f,g,_,h in views))
pair(src.replace('/* EUR */',ref).replace('/* PC */',member+detach+body(unit,fn)),[])
