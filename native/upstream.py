"""Read both EUR symbol tables and COFF inventories. Only write reports in build/."""
from collections import Counter,defaultdict
from pathlib import Path
from closure import eur_index
from duel_abi import check
import json,re,subprocess

old=Path('build/replay')
new=Path('..')
report=Path('build/comparison')
report.mkdir(exist_ok=True)
def read(base):
    owners,refs,_=eur_index(base/'config/eur/arm9')
    by_address=defaultdict(list)
    for symbol,entries in owners.items():
        for module,addr,kind,path in entries:
            if kind in ('function','data','bss'):
                by_address[module,addr,kind].append((symbol,path))
    return by_address,refs
left,lrefs=read(old)
right,rrefs=read(new)
names=defaultdict(set)
paths=defaultdict(set)
reverse=defaultdict(set)
renamed=Counter()
with (report/'eur.tsv').open('w') as f:
    print('module','addr','kind','old','new','old_file','new_file','old_refs','new_refs',sep='\t',file=f)
    for key in sorted(left.keys() & right.keys()):
        mod,addr,kind=key
        if len(left[key])!=1 or len(right[key])!=1: continue
        a,b=left[key][0],right[key][0]
        print(mod,hex(addr),kind,a[0],b[0],a[1],b[1],lrefs[mod,addr],rrefs[mod,addr],sep='\t',file=f)
        names[b[0]].add(a[0])
        if a[1] and b[1]:
            paths[a[1]].add(b[1])
            reverse[b[1]].add(a[1])
        if a[0]!=b[0]: renamed[mod,kind]+=1
translate={k:next(iter(v)) for k,v in names.items() if len(v)==1}
print('matched EUR identities',len(translate),'conflicts',sum(len(v)>1 for v in names.values()))
print('function renames',sum(v for (m,k),v in renamed.items() if k=='function'),'duel',renamed['overlay(2)','function'])
def normalize(s,t):
    return re.sub(r'\b[A-Za-z_]\w*\b',lambda m:t.get(m[0],m[0]),s)
def strip(s):
    return re.sub(r'/\*.*?\*/|//[^\n]*','',s,flags=re.S)
def tokens(s):
    return re.findall(r'"(?:\\.|[^"\\])*"|\w+|[^\s]',strip(s))
def compare_abi(base,table,audit,label):
    unit=json.loads((audit/'units.json').read_text())
    mapping={v[0][0]:f'func_ov002_{addr:08x}' for (m,addr,k),v in table.items()
             if m=='overlay(2)' and k=='function' and len(v)==1}
    uses=defaultdict(set)
    items={}
    for name,record in unit.items():
        if record['compiled']:
            obj=audit/(name.replace('/','_')[:-2]+'.obj')
            items[str(obj)]=name
    for pos in range(0,len(items),200):
        out=subprocess.check_output(['nm','-A','-P','-g',*list(items)[pos:pos+200]],text=True)
        for row in out.splitlines():
            path,symbol,kind,*_=row.split()
            if kind=='U' and symbol in mapping: uses[mapping[symbol]].add(items[path[:-1]])
    src={n:normalize(strip((base/'src/overlay002'/n).read_text()),mapping) for n in items.values()}
    dest=report/label
    dest.mkdir(exist_ok=True)
    print(label,len(items),'of',len(unit),check(src,uses,dest))
counts=Counter()
with (report/'units.tsv').open('w') as f:
    print('old','new','classification',sep='\t',file=f)
    for p in sorted((old/'src').rglob('*.c')):
        key=str(p.relative_to(old))
        providers=paths.get(key,set())
        q=next(iter(providers)) if len(providers)==1 else ''
        status='unmatched'
        if len(providers)>1: status='split'
        elif q and len(reverse[q])>1: status='merged'
        elif q.endswith('.c') and (new/q).exists():
            before=p.read_text()
            raw=(new/q).read_text()
            if before==raw: status='identical'
            elif tokens(before)==tokens(normalize(raw,translate)): status='renamed'
            else: status='changed'
        counts[status]+=1
        print(key,q,status,sep='\t',file=f)
print(counts)
compare_abi(old,left,old/'native/build/raw0','before')
compare_abi(new,right,Path('build/raw34'),'after')
