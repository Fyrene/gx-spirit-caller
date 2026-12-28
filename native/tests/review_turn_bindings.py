"""Audit the complete EUR draw and main entries against their bound native bodies."""
from pathlib import Path
import sys
import review_objects as obj
out=Path(sys.argv[1])
out.resolve().relative_to(Path('build').resolve())
out.mkdir()
flags=obj.production_flags()
bindings=''.join(Path('pc/turn_bindings.c').read_text().split())
assert 'returnpc_draw_phase(&data_ov002_022cf16c,data_ov002_022cd744,&data_ov002_022ce288.pending);' in bindings
assert 'main_actions={func_ov002_02299c9c,func_ov002_021ae5d4,Ov002_RunBattleStep};returnpc_main_phase(data_ov002_022cd744,&main_actions);' in bindings
assert 'int(*computer_turn)(void);int(*phase_menu)(intmask);int(*battle_step)(intplayer);' in ''.join(Path('pc/main_phase.h').read_text().split())
for key,call in [('02265d24','main_phase'),('02262994','draw_phase')]:
    path=Path('pc/'+call+'.c')
    src=path.read_text()
    eur=Path('../src/overlay002/func_ov002_'+key+'.c').read_text()
    body=eur.split('int func_ov002_'+key+'(void) {')[1]
    def edit(x,y,count=1):
        global body
        assert body.count(x)==count,x
        body=body.replace(x,y)
    edit('data_ov002_022cd744','controllers',2)
    if call=='main_phase':
        edit('    case 2:', '    /* fall through */\n    case 2:')
        edit('(u32)(player << 31)','((u32)player << 31)')
        for field,target,arg,count in [('computer_turn','func_ov002_02299c9c','',1),
                                      ('phase_menu','func_ov002_021ae5d4','b',2),
                                      ('battle_step','Ov002_RunBattleStep','player',1)]:
            prefix='' if arg=='b' else 'if ('
            guard='if (!actions->'+field+') missing("'+target.removeprefix('func_ov002_')+'");'
            edit(prefix+target+'('+arg+')',guard+'\n            '+prefix+'actions->'+field+'('+arg+')',count)
        control='stepState = 30;'
    else:
        body=body.replace('data_ov002_022cf16c.','duel->')
        edit('data_ov002_022ce288.flag','*pending',2)
        edit('    case 3: {','    /* fall through */\n    case 3: {')
        edit('        u32 packed;','')
        edit('        Ov002CardWord *card3;','')
        # Same descending range. Do not form a pointer before the grave array.
        edit('''blocked=duel->players[player & 1].graveCount-1;
            if (blocked>=0) {
            card3=&base->grave[blocked];
            sign |= 0x004e1984;
            do {''','''sign |= 0x004e1984;
            for (int k=base->graveCount-1;k>=0;--k) {
                const Ov002CardWord *card3=&base->grave[k];''')
        edit('''            card3--;
            } while (--blocked>=0);''','')
        # All three outcomes also exercised against the unextracted case in review_turn.c.
        edit('''if(duel->selectionDone) {
            if(duel->selectedAction==12) { duel->stepState++; return 0; }
            duel->actionRunning=1;
            duel->stepState--;
            return 0;
        }
        duel->stepState--;''','pc_draw_selection(duel);')
        control='sign |= 0x004e1984;'
    start=src.index('{',src.index('int pc_'+call+'('))+1
    projected=src[:start]+body
    for target in obj.TARGETS:
        def build(label,s):
            o,err=obj.build(out/path.name,target,call+label,out,s,path.parent,flags[target,str(path)])
            assert o,err
            return o
        native=build('native',src)
        result=obj.compare(native,build('eur',projected))[0]
        bad=build('negative',projected.replace(control,control.replace('30','31').replace('1984','1985'),1))
        assert obj.compare(native,bad)[0]!='equal'
        print(call,target,result)
        assert result=='equal'
