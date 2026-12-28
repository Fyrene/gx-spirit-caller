"""Run from native with WINCC. No resource loading or live map zoom."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(unit, directory, source, flags):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            sp.run(cc+['-c','pc/'+directory+unit+'.c','-o',Path(tmp)/'unit.o'],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],check=True)

name='Ov006_MoveSelectedCard'
eur=body('../src/overlay006/'+name+'.c',name).replace(name,'eur_move')
# For trunk the limit is dead by short circuit. No trade requests.
eur=eur.replace('int limit;', 'int limit = -1;')
pair(name,'deck/',Path(__file__).with_name('review_solo_move.inc').read_text().replace('/* EUR */',eur),['-Ipc/deck'])

import re
name='Ov011_UpdateMap'
eur=body('../src/overlay011/ov011_scene.c',name).replace(name,'eur_map')
pc=body('pc/ov011_scene.c',name)
calls=re.findall(r'(\w+)\(([^()]*)\);',eur)
decl=[]
for i,(call,args) in enumerate(dict(calls).items()):
    if call=='Ov011_ZoomIntoArea':
        decl.append('#define Ov011_ZoomIntoArea(x) observe_zoom(x)')
    else:
        decl.append('#define '+call+'(x) observe('+str(i)+(','+'x)' if args else ',0)'))
src=Path(__file__).with_name('review_solo_map.inc').read_text()
src=src.replace('/* SOURCES */','\n'.join(decl)+'\n'+eur+pc)
pair('ov011_scene','',src,[])

import sys,json
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),14)
symbols=Path('../config/eur/arm9/overlays/ov014/symbols.txt').read_text()
checks=[]
for symbol,address in re.findall(r'^(gOv014_Path(?:Hair|Face|Wear|Disk)N\w+) .*addr:(0x\w+)',symbols,re.M):
    path=data[int(address,16)-base:].split(b'\0',1)[0].decode('ascii')
    if 'Wear' in symbol or 'Disk' in symbol:
        assert '%' not in path and len(path)<64
    else:
        assert all(len(path%i)<64 for i in range(1,11))
    checks.append('assert(!strcmp('+symbol+','+json.dumps(path)+'));')
assert len(checks)==16
name='Ov014_InitPlayer'
eur=body('../src/overlay014/'+name+'.c',name).replace(name,'eur_player')
eur=re.sub(r'OS_SPrintf\((paths\[.\]), (gOv014_Path(?:Wear|Disk)N\w+)\)', r'OS_SPrintf(\1, "%s", \2)', eur)
src=Path(__file__).with_name('review_solo_player.inc').read_text()
pair(name,'creation/',src.replace('/* EUR */',eur).replace('/* CHECKS */','\n'.join(checks)),['-Ipc/creation'])
