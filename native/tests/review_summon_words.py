"""Rebind EUR selection words and payloads, preserving the original switch bodies."""
from pathlib import Path
import sys
from review_ai_choice import compare_batch

def project(key,s):
    def edit(x,y,count=1):
        nonlocal s
        assert s.count(x)==count,(key,x,s.count(x))
        s=s.replace(x,y)
    def fall(text):
        edit(text,'/* fall through */\n    '+text)
    if key=='02278780':
        edit('s->savedCard,3,0); break;', 's->savedCard,3,0);\n   break;',2)
        edit('struct Packed packed;', 'SummonPacket packed = {0};')
        edit('(int)s->list','s->list')
        edit('data_ov002_022cd318.phase','data_ov002_022cd300.phase',4)
        edit('*(int *)(data_ov002_022ce288+0x6a8)','pc_fusion_work.value')
        edit('*(int *)(data_ov002_022ce288+0x6a4)','pc_fusion_work.count')
        for field,new in [('one','flag15'),('zero','flag14'),('clear','flag16'),('flag','flag17'),('mode','type'),('value','id')]:
            edit('packed.'+field+'=', 'packed.'+new+'=')
        edit('(u16)packed.value','(u16)packed.id')
        edit('*(int *)&packed','summon_payload(packed)')
        edit('s->player << 31','(u32)s->player << 31')
        return s
    edit('data_ov002_022cd318.low','data_ov002_022cd300.phase',
         {'022768b4':1,'02276bb8':4,'02277e4c':5}[key])
    if key=='02276bb8':
        edit('Packet m;', 'SummonPacket m = {0};')
        for label in ('case 0x14f3:', 'case 0x156a:', 'case 0x119a:'): fall(label)
        edit('int buf[11];','Ov002CardStats buf;')
        edit('(int)self->list','self->list')
        edit(',buf);',',&buf);')
        edit('buf[7]','buf.baseAttack')
        edit('buf[8]','buf.baseDefense')
        edit('self->player<<31','(u32)self->player<<31')
        edit('*(u32 *)&m','summon_payload(m)')
        return s
    edit('Message m;', 'SummonPacket m = {0};')
    if key=='022768b4':
        edit('data_ov002_022ce288.count','data_ov002_022ce288.secondary_count')
        edit('data_ov002_022ce288.value','data_ov002_022ce288.reactions.count')
        edit('0x1c);','sizeof data_ov002_022cd300);')
        fall('case 4:')
        fall('case 7:')
    else:
        edit('*(u16 *)(data_ov002_022cf1a2+(c->player&1)*0x868+c->slot*0x14)',
             'data_ov002_022cf16c.players[c->player].slots[c->slot].value')
        edit('Card *card=&CARD(player,0);','Ov002Slot *card=data_ov002_022cf16c.players[player&1].slots;')
        edit('data_ov002_022d016c.index','data_ov002_022cf16c.turnPlayer')
        for field,dest in [('code','index'),('bit','player')]:
            edit('card->'+field,'card->card.'+dest)
            for slot in ('i','c->slot'):
                edit('CARD(c->player,'+slot+').'+field,
                     'data_ov002_022cf16c.players[c->player].slots['+slot+'].card.'+dest)
        edit('CARD(c->player,c->slot).id','data_ov002_022cf16c.players[c->player].slots[c->slot].card.id')
        edit('m.value=(m.value & ~0x200u) | ((c->player & 1) << 9);','m.player=c->player;')
        edit('((Location *)c)->','c->',4)
        edit('m.key.id','m.id')
        fall('case 0x119a:')
    return s.replace('m.f.','m.').replace('m.value','summon_payload(m)')

neg={'022768b4':('secondary_count > 1','secondary_count > 2'),
     '02276bb8':('buf.baseAttack','buf.baseDefense'),
     '02277e4c':('0x19f0','0x19f1'),
     '02278780':('pc_fusion_work.value','pc_fusion_work.count')}
compare_batch(Path(sys.argv[1]),'summon-words',neg.keys(),project,neg)
