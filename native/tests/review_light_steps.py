"""Run from native with the EUR image and WINCC."""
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

units=['script_light','script_providers']
import sys,struct
sys.path.insert(0,str(Path.cwd()))
from overlay_data import backwards
import duel_scripts,script_pack
rom=Path(sys.argv[1]).read_bytes()
start,_,base,size=struct.unpack_from('<4I',rom,32)
image=backwards(rom[start:start+size],size+struct.unpack_from('<I',rom,start+size-4)[0])
def inspect(path,buf,scripts,offsets,edges,ends,word,rom):
    roots={p for _,parts in scripts for p,k in parts if k==2}
    assert len(roots)==6
    todo=list(roots)
    seen=set()
    while todo:
        p=todo.pop()
        if p in seen: continue
        seen.add(p)
        w=word(p)
        op=w>>24
        if op==0xf0: continue
        if op==0xf8:
            todo.append(word(p+4))
            continue
        if op==0xfb:
            todo.extend([p+12,word(p+8)])
            continue
        if op==0xfa:
            todo.append(p+8)
            continue
        if op in (0x30,0xf2):
            todo.append(p+4)
            continue
        assert op in (0x31,0x32) and (w&0xffffff)<4, (hex(p),hex(w))
        if op==0x32: assert max(word(p+4)&65535,word(p+4)>>16,word(p+8)&65535)<32
        commands.append((w,word(p+4),word(p+8)))
        todo.append(p+12)
    print(len(seen),len(commands),flush=True)
commands=[]
script_pack.write=inspect
duel_scripts.generate(image,base,rom,binary=True,shop=True,cards=True,password=True,credits=True)
pc='pc/script_light.c'
s=Path(pc).read_text()
reset=s[s.index('static void reset_lights'):s.index('void *func_02024024')]
prefix='../src/main/func_'
ref=body(prefix+'020240bc.c','func_020240bc').replace('func_020240bc','eur')
ref=ref.replace('(Obj *)o','(Obj *)&o->slots')
defaults=body(prefix+'02024368.c','func_02024368')
free=body(prefix+'020240a0.c','func_020240a0').replace('int *p','unsigned **p').replace('func_020240a0','release_eur')
source=defaults+ref+free+reset+body(pc,'pc_update_light')+body(pc,'func_020240a0')+body('pc/script_providers.c','func_020240bc')
src=Path(__file__).with_suffix(".inc").read_text().replace("/* SOURCE */",source)
assert len(commands)==124
for token,values in [("WORDS",commands),("VECTORS",[struct.unpack_from("<12h",image,0x020be73c-base)]),("COLORS",[struct.unpack_from("<4H",image,0x020be724-base)])]:
    src=src.replace("/* "+token+" */",",".join("{"+",".join(map(str,row))+"}" for row in values))
pair(src,[])
