"""Reconstruct EUR links from original predicate bodies, never a DS behavior oracle."""
from pathlib import Path
import re
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prepare import read_file
from overlay_data import backwards

rom=Path(sys.argv[1]).read_bytes()
off,_,base,n=struct.unpack_from('<4I',rom,32)
arm=rom[off:off+n]
arm=backwards(arm,n+int.from_bytes(arm[-4:],'little'))
symbols=Path('../config/eur/arm9/symbols.txt').read_text()
table=struct.unpack_from('<35I',arm,0x020be794-base)
for path,anchor in [('pc/deck/Card_ListLinked.c','tests[TESTS]'),('tests/review_related.c','predicates[35]')]:
    block=Path(path).read_text().split(anchor+' = {')[1].split('};')[0]
    names=re.findall(r'\w+',block)
    assert len(names)==35
    for name,value in zip(names,table):
        match=re.findall('^'+name+r' kind:function\((arm|thumb),.*?addr:(0x[0-9a-f]+)',symbols,re.M)
        assert len(match)==1
        mode,addr=match[0]
        assert int(addr,16)+(mode=='thumb')==value,(name,addr,value)

def data(key):
    return read_file(rom,'bin/CARD_'+key+'.bin')

pairs=list(struct.iter_unpack('<HH',data('Link')))
cards=[x&8191 for x,_ in struct.iter_unpack('<II',data('Prop'))]
codes=struct.unpack('<1460i',data('Pass'))
prices=struct.unpack('<1460H',data('PwCost'))
assert len(pairs)==412 and len(set(cards))==1460 and cards[0]==0
assert all(a in cards[1:] and (b<35 or b in cards[1:]) for a,b in pairs)
first={0:-1}
for code,card in zip(codes[1:],cards[1:]):
    first.setdefault(code,card)

def body(name):
    text=Path('../src/main',name+'.c').read_text()
    text=re.sub(r'/\*.*?\*/','',text,flags=re.S)
    return ''.join(text[text.index('{'):].split())

def constants(text):
    return {int(x,16) for x in re.findall(r'0x[0-9a-fA-F]+',text)}

def classes():
    raw=body('Card_HasSameName')
    assert raw.startswith('{if(a==b)return1;switch(a){') and raw.endswith('}return0;}')
    result={}
    for group in raw.split('switch(a){')[1].removesuffix('}return0;}').split('break;'):
        if not group:
            continue
        left,right=group.split('if(')
        assert re.fullmatch(r'(case0x[0-9a-f]+:)+',left)
        assert re.fullmatch(r'b==0x[0-9a-f]+(\|\|b==0x[0-9a-f]+)*\)return1;',right)
        ids=constants(left)
        assert ids==constants(right) and ids.isdisjoint(result)
        result.update(dict.fromkeys(ids,ids))
    return result

def predicates():
    sets={}
    synonyms=classes()
    for name in names:
        text=body(name)
        alias=re.fullmatch(r'\{returnCard_HasSameName\((0x[0-9a-f]+),arg\);\}',text)
        pair=re.fullmatch(r'\{returnid==(0x[0-9a-f]+)\|\|id==\1\+(0x[0-9a-f]+);\}',text)
        if alias:
            ids=synonyms[int(alias[1],16)]
        elif pair:
            a,b=(int(v,16) for v in pair.groups())
            ids={a,a+b}
        elif text=='{if(Card_IsElementalHero(self)!=0)return1;returnCard_IsDestinyHero(self);}':
            ids=sets['Card_IsElementalHero']|sets['Card_IsDestinyHero']
        else:
            if text=='{returnCard_GetLvFamily(arg0)>0;}':
                text=body('Card_GetLvFamily')
            assert re.fullmatch(r'\{switch\(\w+\)\{((case0x[\da-fA-F]+:)+return[1-9]\d*;)+(default:return0;\}|\}return0;)\}',text),name
            ids=constants(text)
        sets[name]=ids
    return list(sets.values())

groups=predicates()

def verify(trace):
    lines=iter(trace.read_text().splitlines())
    masks={}
    for i,card in enumerate(cards):
        a,b,c,d,mask=next(lines).split()
        assert list(map(int,(a,b,c,d)))==[card,codes[i],first[codes[i]],prices[i]]
        masks[card]=int(mask,16)
        assert masks[card]==sum(1<<bit for bit,group in enumerate(groups) if card in group)
    ordered_groups=[[x for x in cards[1:] if x in group] for group in groups]
    links={x:[] for x in cards[1:]}
    for a,b in pairs:
        targets=ordered_groups[b] if b<35 else [b]
        links[a].extend(targets)
        for t in targets:
            if t!=a:
                links[t].append(a)
    peak=max(map(len,links.values()))
    unique=max(len(set(v)) for v in links.values())
    assert peak<=1520 and unique<=64
    for mode in range(4):
        owned={x for i,x in enumerate(cards[1:],1) if mode==3 or i%2==mode-1}
        for card in cards[1:]:
            ordered=[x for x in links[card] if x in owned]
            distinct=sorted(set(ordered))
            row=[mode,card,len(ordered),*ordered,len(distinct),*distinct]
            assert list(map(int,next(lines).split()))==row,(mode,card)
    assert next(lines,None) is None
    print(trace, '5836 lists, peak raw/unique',peak,unique,'1460 password/price checks')
    return masks

assert verify(Path(sys.argv[2]))==verify(Path(sys.argv[3]))
