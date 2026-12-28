"""Solo payout state, run from native with WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile
template=Path(__file__).with_suffix('.inc').read_text()
s=Path('../src/overlay002/func_ov002_022b2048.c').read_text()
s=s[s.index('typedef unsigned short'):s.index('extern u16 data_ov002_022cc822')]+s[s.index('void func_ov002_022b2048('):]
s=s.replace('typedef unsigned short u16;','').replace('extern int gSharedState[];','').replace('extern u16 gKeys[];','')
s=s.replace('u16 rows[1]','u16 rows[128]').replace('} Save;','} RawSave;').replace('extern Save gSave;', 'static RawSave raw;')
s=s.replace('gSave.', 'raw.').replace('func_ov002_022b2048','eur_step').replace('gKeys[0x2a]','gKeys.pressed')
s=s.replace('gSharedState[14]', 'gSharedState.frame').replace('gSharedState[0x2eb]', 'gSharedState.opponentFriend')
s=s.replace('rank = &raw.ranks[idx];','rank = player ? &raw.ranks[idx] : NULL;')
s=s.replace('u32 *rankExp;', '').replace('rankExp = &raw.ranks[0].exp;', '').replace('rankExp[idx * 2]', 'rank->exp')
s=s.replace('data_ov002_022cc822[player][rank->level]','data_ov002_022cc822[player*4+rank->level]')
s=s.replace('data_ov002_022d0f2c[0x35]','busy_word').replace('data_ov002_022d1400','&field.state')
s=s.replace('func_ov002_022b18a0(p,','amount(').replace('func_ov002_022b1bac(p,','row(')
s=s.replace('PlayerTitle_Unlock','unlock_title')
pc=Path('pc/menu/rewards.c').read_text()
pc=pc[pc.index('static int partner('):pc.index('\n}',pc.index('static int partner('))+2]+'\n'+pc[pc.index('void func_ov002_022b2048('):]
pc=pc.replace('data_ov002_022d0f2c.busy','busy_word').replace('data_ov002_022d1400','field')
pc=pc.replace('func_ov002_022b18a0(p,','amount(').replace('draw_row(p,','row(')
update=Path("pc/menu/update.c").read_text()
finish=update[update.index("static void finish("):update.index("static void toggle(")]
finish=finish[finish.index("if (s->mode == 11)"):].rstrip()[:-1]
reference=Path("../src/overlay002/func_ov002_022a215c.c").read_text()
close=next(line for line in reference.splitlines() if "s->ids[i]-4" in line)
template=template.replace("/* CLOSE */",close.replace("s->ids","s->icons")).replace("/* FINISH */",finish)
template=template.replace('/* EUR */',s).replace('/* PC */',pc)

with tempfile.TemporaryDirectory() as tmp:
    test=Path(tmp)/'events.c'
    test.write_text(template)
    for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
        cc=shlex.split(compiler)+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
        for unit in ["pc/menu/rewards.c","pc/menu/update.c"]:
            sp.run(cc+['-c',unit,'-o',Path(tmp)/'full.o'],check=True)
        exe=Path(tmp)/(target+'.exe')
        sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
        win=target=='win64'
        sp.run((['wine'] if win else [])+[exe],cwd='build/solo',check=True)
