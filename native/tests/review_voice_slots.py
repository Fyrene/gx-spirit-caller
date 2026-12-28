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

units=['sound']
main=Path('../src/main')
def get(n):return body(main/(n+'.c'),n)
play=(main/'func_02037414.c').read_text()
play=play[play.index('u8 *func_02037414('):]
sel=get('func_0203724c').replace('Entry *entry = data_0219b344[i]','Entry *entry = (Entry*)data_0219b344[i]').replace('gSound[2]','gSound.current')
link=(main/'func_02037780.c').read_text()
link=link[link.index('Node *func_02037780('):].replace('Node *','u8 *')
link=link.replace('q->flags','H(q,0x68)').replace('p->flags','H(p,0x68)').replace('q->f5c','partners[slotof(q)]').replace('p->f5c','partners[slotof(p)]')
partner=get('func_02037378').replace('gSound.array','((u8 *)records)')
music=get('Sound_PlayMusic').replace('int Sound_PlayMusic','u8 *original')
effect=get('Sound_PlayEffect').replace('int Sound_PlayEffect','u8 *effect').replace('gSound[0x12/2]','gSound.flags')
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* ORIGINAL */',sel+play+link+partner+music+effect),[])

# Automatic and explicit one-shot selection, with real pool replacement and release.
units=['effect_audio']
select=(main/'func_0203694c.c').read_text()
select=select.replace('extern unsigned char gSound[];', 'static Info groups[64];')
select=select.replace('extern Entry gSoundEntries[];', 'static Entry gSoundEntries[28];')
select=select.replace('extern void *func_02088d7c','static void *func_02088d7c')
select=select.replace('(*(Info **)(gSound + 0x34))','groups')
# Stop before the EUR null dereference if no ID matches at a full slot.
select=select.replace('result = best->active;', 'return best ? best->active : -2;')
rank=(main/'func_02036c6c.c').read_text()
rank=rank[rank.index('void func_02036c6c'):].replace('->slot','->active').replace('->group','->age').replace('->same','->priority')
rank=rank.replace('int id;', 'unsigned int id;')
priority=get('func_020366b0').replace('gSoundEntries +','(unsigned char *)gSoundEntries +')
priority=priority.replace('*(unsigned char **)(gSound + 0x34)','(unsigned char *)records')
block=(main/'func_020353cc.c').read_text().replace('extern char gSoundEntries[];', '')
block=block.replace('extern Data0219b2e0_t gSound;', 'static Data0219b2e0_t gSound = {.f_34=(void *)records};')
block=block.replace('extern int func_02037dc0(Obj_020353cc *self, int val, int zero);','')
block=block.replace('func_02037dc0(self, e->f_26, 0);','abort();').replace('func_02036298(e, -1);','abort();')
src=Path('tests/review_effect_slots.inc').read_text()
pair(src.replace('/* ORIGINAL */',select+rank+priority+block),[])

# Isolate the signed byte and elapsed halfword in the resident path.
units=['sound','effect_audio']
blank=(main/'func_020351e8.c').read_text().replace('extern state_020351e8_t','static state_020351e8_t')
step=(main/'func_02035954.c').read_text()
clamp=step[step.index('i = gSound.tick;'):step.index('changed = 0;')]
subtract=next(line.strip() for line in step.splitlines() if 'p->delay -=' in line)
reset=step[step.rindex('gSound.tick = 0;'):].splitlines()[0]
request=(main/'func_02036d7c.c').read_text()
guard=request[request.index('if (iscard && H(entry,0x74)'):request.index('    switch (kind)')]
guard=guard.replace('H(gSound,6)','gSound.f_6').replace('H(entry,0x74)','entry->original')
init=next(line.strip() for line in request.splitlines() if 'B(entry,0x2b) = ' in line)
src=Path('tests/review_repeat_delay.inc').read_text()
src=src.replace('/* BLANK */',blank).replace('/* STEP */',(clamp+subtract+'\n'+reset).replace('gSound.tick','gSound.f_6'))
pair(src.replace('/* REQUEST */',(guard+init).replace('B(entry,0x2b)','entry->delay')),[])
