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

units=['ov011_scene','ov011_view','ov011_highlight']
import re,sys
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
base,data=overlay(Path(sys.argv[1]).read_bytes(),11)
centres=data[0x21d2fbe-base:0x21d2fbe-base+10]
def extract(file,name):
    text=Path(file).read_text()
    i=text.index('void Ov011_'+name+'(')
    return text[i:text.index('\n}',i)+2]+'\n'
root='../src/overlay011/ov011_'
ref=body(root+'scene.c','Ov011_UpdateMap').replace('Ov011_UpdateMap','eur_map').replace('Ov011_ZoomIntoArea','eur_zoom')
pc=body('pc/ov011_scene.c','Ov011_UpdateMap')
parts=''
for file,names in [('pc/ov011_highlight.c','HideHighlight ZoomIntoArea StopHighlight FadeHighlight'),
                   (root+'choice.c','ChooseSpot UpdateChoice'),('pc/ov011_input.c','LeaveArea'),('pc/ov011_view.c','ChangeView OpenViewWithPlayer OpenView'),
                   (root+'phases.c','FinishViewChange UpdateViewChange')]:
    parts+=''.join(extract(file,name) for name in names.split())
goal=Path(root+'goal.c').read_text()
parts+=goal[goal.index('#define IS_VIEW_READY'):goal.index('void Ov011_UpdateGoal')].split('/*')[0]+extract(root+'goal.c','UpdateGoal')
# Isolate view transitions. Keep the actual choice, layer, fade and timer code.
preserve=set(re.findall(r'void (Ov011_\w+)\(',parts))
preserve.update('Ov000_HidePlanes Ov000_ShowPlanes Ov011_UpdateArrival Ov011_UpdateChoosing Ov000_IsWindowMoving Ov011_GetHitMapColour'.split())
macros=[]
for key in sorted(set(re.findall(r'\b((?:Ov0\w+|SpriteList_(?:Send|Clear)|GX_SetGraphicsMode))\(',pc+parts))-preserve-{'Ov011_UpdateMap'}):
    macros.append(f'#define {key}(...) ignore()')
src=Path(__file__).with_suffix('.inc').read_text()
src=src.replace('/* CENTRES */',','.join('{%d,%d}'%(a,b) for a,b in zip(centres[::2],centres[1::2])))
src=src.replace('/* SOURCE */','\n'.join(macros)+'\n'+parts+ref+pc)
pair(src,[])
# Keep the separate whole UpdateMap observer for child order and return values.
calls=re.findall(r'(\w+)\(([^()]*)\);',body(root+'scene.c','Ov011_UpdateMap'))
decl=[]
for i,(call,args) in enumerate(dict(calls).items()):
    if call=='Ov011_ZoomIntoArea':
        decl.append('#define Ov011_ZoomIntoArea(x) observe_zoom(x)')
    else:
        decl.append('#define '+call+'(x) observe('+str(i)+(','+'x)' if args else ',0)'))
src=Path(__file__).with_name('review_solo_map.inc').read_text()
pair(src.replace('/* SOURCES */','\n'.join(decl)+'\n'+ref.replace('eur_zoom','Ov011_ZoomIntoArea')+pc),[])
