"""Rank open solo cases by edited contracts. No ledger writes or equivalence claims."""
from collections import Counter
import csv
from difflib import SequenceMatcher
from pathlib import Path
import re
import sys
import review_families as fam
import review_objects as obj

ROOT = Path('../docs/batches')
HOLD = {'func_ov002_'+x for x in
        '021ae89c 022b809c 022b84c0 022b859c 0228dbe4 0221e194 021e2e80 021e72a8'.split()}
CONTROL = set('switch case if default goto break while for return else continue do'.split())

def held(r):
    if r['name'] in HOLD or Path(r['native']).name in obj.EXCLUDED:
        return 'hold'
    if re.search('^Link_|TradeList|RunReceivedCommand',r['name']):
        return 'offline'
    if r['evidence']!='pending':
        return 'special'

def opened(replay=()):
    rows=[r for r in fam.read(ROOT/'eur-review.tsv') if r['status']=='unproven' or r['evidence'] in replay]
    for r in rows:
        if r['evidence'] in replay:
            r['evidence']='pending'
    skip={r['native'] for r in rows if held(r)}
    work=[r for r in rows if r['native'] not in skip]
    paths={'../'+r[k] for r in work for k in ('eur','native')}
    loc=obj.definitions(paths,{r['name'] for r in work})
    for r in rows:
        pair=[]
        if r in work:
            for k in ('eur','native'):
                path='../'+r[k]
                text=Path(path).read_text()
                bounds=obj.span(text,loc[path,r['name']])
                if bounds:
                    pair.append((text,bounds))
        yield r,pair

def tokens(source,bounds):
    return [t for t in obj.token.findall(source[slice(*bounds)]) if not t.startswith(('//','/*'))]

def rank(a,b):
    edits=fam.deltas(a,b)
    delta=Counter()
    for op,i,j,k,l in SequenceMatcher(None,a,b,autojunk=False).get_opcodes():
        if op!='equal':
            delta.update(a[i:j]+b[k:l])
    providers=sorted(t for t in delta if re.fullmatch(r'(?:pc_|host_|[A-Z]\w*_|func_|data_)\w+',t))
    if 'guard' in edits:
        group='guard'
    elif CONTROL.intersection(delta):
        group='flow'
    elif providers or edits[0] in ('video-memory','text-resource','archive','sprite-bank','allocator','provider'):
        group='providers'
    elif set(edits)&{'global-owner','field','scene-save','duel-state','card-storage','address'}:
        group='layout'
    else:
        group='expressions'
    return group,edits[0],sum(delta.values()),providers

def main():
    addr=obj.addresses()
    counts=Counter()
    contracts=Counter()
    writer=csv.writer(sys.stdout,delimiter='\t',lineterminator='\n')
    writer.writerow(['module','address','name','group','edit','tokens','providers'])
    for r,pair in opened():
        name,mod=r['name'],r['module']
        group,key,n,providers=held(r) or 'shared-unit','-',0,[]
        if len(pair)==2:
            group,key,n,providers=rank(*(tokens(*p) for p in pair))
        counts[group]+=1
        contracts.update(providers)
        writer.writerow([mod,','.join(addr[mod,name]),name,group,key,n,','.join(providers)])
    print(counts,contracts.most_common(12),file=sys.stderr)

if __name__=='__main__':
    main()
