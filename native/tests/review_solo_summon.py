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

units=['links/summon']
names=['func_ov002_021fdc08','func_ov002_02218068']
pc=''.join(body('pc/links/summon.c',n) for n in names)
a,b=[Path('../src/overlay002/'+n+'.c').read_text() for n in names]
a=a.replace('extern struct State data_ov002_022ce288;', 'static struct State bank;')
a=a.replace('data_ov002_022ce288','bank').replace(names[0],'eur_check')
# EUR advances the byte cursor solely to read the next kind.
a=a.replace('struct State *cursor;', 'unsigned char *cursor;').replace('cursor = &bank;', 'cursor = bank.kinds;')
a=a.replace('count = cursor->count;', 'count = bank.count;').replace('cursor=(struct State *)((char *)cursor+1)','cursor++').replace('cursor->kinds[0]','cursor[0]')
b=b[:b.index('extern struct')]+b[b.index('int '+names[1]):]
b=b.replace('struct Card','struct SummonCard').replace(names[1],'eur_summon')
b=b.replace('data_ov002_022ce288.state','result').replace('data_ov002_022cdc78[2]','list[2]')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCES */',a+b+pc),[])
units=['battle/flip','links/func_ov002_021df2c4']
flip=Path('../src/overlay002/func_ov002_02298a98.c').read_text()
flip=flip[:flip.index('extern int')]+flip[flip.index('int func_ov002_02298a98'):]
flip=flip.replace('(int)&card','&card').replace('func_ov002_02298a98','eur_flip')
raw=Path('../src/overlay002/func_ov002_021df2c4.c').read_text()
# ARM unsigned long is 32 bits. Preserve all event fields and slot offsets.
raw=raw[:raw.index('typedef struct S')]+raw[raw.index('typedef struct { unsigned long'):raw.index('extern int')]
raw=raw.replace('unsigned long','unsigned')
drop=body('../src/overlay002/func_ov002_021df2c4.c','func_ov002_021df2c4')
drop=drop.replace('func_ov002_021df2c4','eur_drop').replace('gOv002_Battle[','((int *)&gOv002_Battle)[')
drop=drop.replace('&gOv002_SavedBattleSlots[idx]','(Obj *)&gOv002_SavedBattleSlots[idx]')
drop=drop.replace('Ov002_GetBattleCardIdBeforeAliases(obj)','Ov002_GetBattleCardIdBeforeAliases((void *)obj)')
drop=drop.replace('func_ov002_021d9828(event,obj','eur_record(event,obj')
drop=drop.replace('Ov002_QueueDependentDepartures(obj','Ov002_QueueDependentDepartures((void *)obj')
drop=drop.replace('!Ov002_GoesToGrave(packed) == 0','(!Ov002_GoesToGrave(packed)) == 0')
src=Path(__file__).with_name('review_solo_flip.inc').read_text()
pair(src.replace('/* TYPES */',raw).replace('/* SOURCES */',flip+drop),[])
