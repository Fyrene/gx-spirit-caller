"""Offline EUR address projections for the field, queue, and battle readers."""
from pathlib import Path
import sys
import re
from review_ai_choice import compare_batch

def project(key,s):
    def edit(x,y,count=1):
        nonlocal s
        assert s.count(x)==count,(key,x,s.count(x))
        s=s.replace(x,y)
    if key=='021ab874':
        edit('a->side != gOv002_Battle.events[i].side) gOv002_Battle.actions[which].to.slot=a->slot;\n else',
             '(u32)a->player != gOv002_Battle.damage[0].amount) gOv002_Battle.actions[which].to.slot=a->slot;\n else')
        for field,new in [('actions','damage'),('events','sides'),('.active','.amount'),
                          ('.from.side','.source'),('.from.slot','.slot'),('.to.side','.target'),
                          ('.to.slot','.targetSlot'),('->side','->player'),('].side','].player')]:
            s=s.replace(field,new)
    elif key=='021c034c':
        for label in ('case 0x127d:', 'case 0x186d:'):
            edit(label,'/* fall through */\n            '+label)
        edit('int state =','const Ov002Slot *source=&data_ov002_022cf16c.players[a&1].slots[b];\n'
             '    const Ov002Slot *opposing=data_ov002_022cf16c.players[(1-a)&1].slots;\n    int state =')
        for tag,ctype,field in [('a4','unsigned short','active'),('a8','int','counter'),('ac','unsigned int','flags')]:
            prefix='*('+ctype+' *)(data_ov002_022cf1'+tag+' + '
            edit(prefix+'off + idx)','source->'+field)
            if tag!='a8':
                edit(prefix+'(a&1)*0x868 + b*20)','source->'+field,2)
        edit('int off = (a&1)*0x868;','')
        edit('int idx = b*20;','')
        edit('(struct Slot *)(data_ov002_022cf16c + ((unsigned int)(1-a)%2)*0x868 + 0x94)','opposing+5',3)
        edit('char *p=data_ov002_022cf16c + ((1-a)&1)*0x868;','')
        for i in ('4','9'):
            edit('((struct Slot *)(p+('+i+'-b)*20+0x30))->id','opposing['+i+'-b].card.id')
        edit('char *p;','')
        s,n=re.subn(r'(?:char \*)?p\s*=\s*data_ov002_022cf16c \+ \(other&1\)\*0x868;','',s)
        assert n==2
        edit('(struct Slot *)(p+0x30)','opposing',2)
        edit('struct Slot *','const Ov002Slot *',5)
        edit(',p+=20','',2)
        for v in ('q','s'):
            s=s.replace(v+'->id',v+'->card.id')
            s=s.replace('*(unsigned short *)(p+0x38)',v+'->active',1)
    else:
        queue='data_ov002_022ce950.'
        fields='a b c' if key=='021cb30c' else 'f0 f2 f4 f6'
        for old,new in zip(fields.split(),'number kind id flags'.split()):
            suffix=' ' if old in ('a','f0') else ';'
            edit(queue+old+suffix,queue+'current.'+new+suffix)
        s=s.replace(queue+'state',queue+'next')
        if key=='021cb30c':
            for v in ('from','to'):
                edit('*(u16 *)&'+v,'pack('+v+')')
            edit('(int)&','&',2)
            edit('0x14','sizeof(Ov002Slot)',2)
            edit('data_ov002_022cd454[gOv002_Battle ^ dest].value','gOv002_Battle.sides[gOv002_Battle.player ^ dest].unk34')
        else:
            assert key=='021d2d88'
            edit('case 1:', '/* fall through */\n    case 1:')
            edit('(Packed *)','',2)
            edit('Packed','Ov002CardWord',3)
            edit('data_ov002_022d0250','data_ov002_022cf16c.records')
            for old,new in zip('id bit13 hi mode'.split(),'id player index unk15'.split()):
                edit('b.'+old,new)
            edit('*(int *)(data_ov002_022cf180 + (flag & 1)*0x868)','(int)data_ov002_022cf16c.players[flag & 1].graveCount')
    return s

if __name__=='__main__':
    from overlay_data import overlay
    import struct
    base,data=overlay(Path(sys.argv[2]).read_bytes(),2)
    def words(addr,*expected):
        assert struct.unpack_from('<'+'I'*len(expected),data,addr-base)==expected
    # r5 starts at 0, increments until 2. Compare source side with [sides + r5*56].
    words(0x21ab934,0xe3a05000)
    words(0x21ab9b0,0xe2855001,0xe3550002,0xbaffffe1)
    words(0x21ab9e8,0xe3a00038,0xe0010095,0xe59f0064,0xe5942000,0xe7900001,0xe1520000)
    words(0x21aba5c,0x22cd420)
    words(0x21aba34,0x22cd420+2*56)
    negative={
        '021ab874':('damage[0].amount) gOv002_Battle.damage','damage[1].amount) gOv002_Battle.damage'),
        '021c034c':('opposing[4-b]', 'opposing[5-b]'),
        '021cb30c':('].unk34', '].unk30'),
        '021d2d88':('current.flags','current.kind'),
    }
    compare_batch(Path(sys.argv[1]),'battle-queue',negative.keys(),project,negative)
