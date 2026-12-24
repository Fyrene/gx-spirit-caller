"""Select only one-to-one compiler aliases with unique EUR provenance."""
from collections import defaultdict
import re

identifier=re.compile(r'[A-Za-z_]\w*',re.ASCII)

def aliases(rows):
    by_new,by_old=defaultdict(set),defaultdict(set)
    for row in rows:
        key=(row['module'],row['addr'],row['kind'])
        by_new[row['new']].add((key,row['old']))
        by_old[row['old']].add((key,row['new']))
    result={}
    for new,entries in by_new.items():
        if not any(old!=new for _,old in entries):
            continue
        if len(entries)!=1:
            raise ValueError(f'ambiguous EUR symbol {new}: {entries}')
        key,old=next(iter(entries))
        if len(by_old[old])!=1 or old in by_new or new in by_old:
            raise ValueError(f'alias collision {new} to {old} at {key}')
        if not identifier.fullmatch(new) or not identifier.fullmatch(old):
            raise ValueError(f'invalid C alias {new} to {old}')
        result[new]=old
    return result

def definitions(source, mapping):
    words=set(identifier.findall(source))
    args=[]
    for name in sorted(words & mapping.keys()):
        if mapping[name] in words:
            raise ValueError(f'both names present: {name}, {mapping[name]}')
        args.append('-D'+name+'='+mapping[name])
    return args
