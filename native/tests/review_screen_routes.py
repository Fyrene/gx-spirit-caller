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
            for unit in units: sp.run([x for x in cc if x not in flags]+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],check=True)

units=['screen_dispatch','commands/show_prompt']
name='func_ov002_0229ade0'
pc=Path('pc/screen_dispatch.c').read_text()
eur=body('../src/overlay002/'+name+'.c',name).replace(name,'reference')
eur=eur.replace('(int)BASE','BASE').replace('(State *)BASE','BASE+0x5a0')
eur=eur.replace('data_ov002_022d1af8.b','I(GUI,0x40)').replace('data_ov002_022d1af8.a','I(GUI,0x3c)')
eur=eur.replace('(void *)data_ov002_022d11bc','&menu')
assert 'return &data_ov002_022d11bc.state;' in Path('pc/menu/owner.cpp').read_text()
prompt=Path('pc/commands/show_prompt.c').read_text().split('void pc_show_prompt_text',1)[1].split('\n}',1)[0]
music=Path('pc/board_storage.c').read_text().split('void pc_set_board_music',1)[1].split('\n}',1)[0]
prefix=pc[:pc.index('int '+name)]
prefix=prefix.replace('extern state_t data_ov002_022d1690[][4];','state_t data_ov002_022d1690[2][4];')
prefix=prefix.replace('extern struct {','struct {').replace('extern Card data_ov002_022d0250[];', 'Card data_ov002_022d0250[256];')
prefix=prefix.replace('extern char gSharedState','_Alignas(8) char gSharedState').replace('[]','[4096]')
# Scalar observations use ARM word width. Retain owners and text pointers at host width.
macros=[]
for arity,group in enumerate(['02299d34','Card_IsMonster Card_IsPlacedByEffectOnly Ov002_FindCard 0229a060 0229a414 0229e64c 022a822c',
    'func_0202bb40 021b9e00 021b9e48 Ov002_CountMagicReflectorCounters 0229a68c 0229e0bc 022a82d4 022ae9c0 022b8424 022aacbc 022ac2fc 022a8190 022aab4c',
    'Ov002_GetRawCardIdAt 022b005c 022b3720 022b3760 022b809c 022a57b8 022a8668 022b36f0',
    'Sound_PlayMusic 022a60f4 022a6c34 022a8084 022b3784','022a7e00 022a7f54']):
    for fn in group.split():
        key=('func_ov002_'+fn if fn.startswith('0') else fn)
        args='ABCDE'[:arity]
        obs=[('(uintptr_t)' if i==0 and fn.startswith(('022a','022b','0229e')) else '(uint32_t)')+'('+x+')' for i,x in enumerate(args)]
        macros.append('#define '+key+'('+','.join(args)+') record('+','.join([str(len(macros)+1)]+obs+['0']*(5-arity))+')')
src=Path(__file__).with_suffix('.inc').read_text()
src=src.replace('/* HEAD */',prefix+'void pc_set_board_music'+music+'\n}\n'+'\n'.join(macros))
src=src.replace('/* EUR */',eur).replace('/* PC */',body('pc/screen_dispatch.c',name)+'void pc_show_prompt_text'+prompt+'\n}\n')
pair(src,['-Wno-misleading-indentation','-Wno-implicit-fallthrough'])
units=['board_message','board_request']
request=Path('../src/overlay002/func_ov002_022b809c.c').read_text()
src=Path(__file__).with_name('review_owner_repeat.inc').read_text()
pair(src.replace('/* EUR */',request.replace('func_ov002_022b809c','reference')),[])
