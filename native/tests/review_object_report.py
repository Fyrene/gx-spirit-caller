"""Verify mechanical matches against built game objects and print a ledger snapshot."""
from collections import Counter
import csv
from pathlib import Path
import re
import subprocess as sp
import sys
from review_objects import addresses, compare, TARGETS


def loaded(path):
    # Zig normally emits CodeView. Compare every allocated section plus
    # directives, including unwind tables and COFF inline addends.
    headers = sp.check_output(['objdump','-h',path],text=True).splitlines()
    sections = []
    for i, line in enumerate(headers):
        columns = line.split()
        if len(columns)<7 or not columns[0].isdigit():
            continue
        flags = headers[i+1].strip()
        if 'ALLOC' in flags or columns[1]=='.drectve':
            flags = re.sub(r'(COMDAT .*?) \d+\)',r'\1)',flags)
            sections.append((columns[1],columns[2],columns[-1],flags))
    if not sections or not any(s[0]=='.text' for s in sections):
        raise ValueError(path)
    options = [opt for section in sections for opt in ('-j',section[0])]
    def dump(flag):
        return sp.check_output(['objdump',flag,*options,path]).split(b'\n',2)[-1]
    return sections, dump('-r'), dump('-s'), dump('-d')


def verify(root, row):
    name = row['name']
    for target in TARGETS:
        path = root/(row['module']+'-'+name)/(target+'-eur.o')
        source = row['unit'].removeprefix('native/').removeprefix('pc/')
        prod = Path('build/direct',target,Path(source).with_suffix('.o'))
        if not re.search(r' T '+name+r'$',sp.check_output(['nm','-g',path],text=True),re.M):
            raise ValueError(('missing definition',name,target))
        status,digest = compare(path,path)
        if status!='equal' or digest!=row[target+'_detail']:
            raise ValueError(('candidate changed',name,target))
        actual, expected = loaded(path), loaded(prod)
        if actual!=expected:
            raise ValueError(('production mismatch',name,target,[a!=b for a,b in zip(actual,expected)]))


def main(roots):
    lookup = addresses()
    with open('../docs/batches/eur-review.tsv') as stream:
        ledger = list(csv.DictReader(stream,delimiter='\t'))
    best = {}
    stats = Counter()
    compiled = set()
    for root in roots:
        with (root/'report.tsv').open() as stream:
            for r in csv.DictReader(stream,delimiter='\t'):
                name = r['name']
                if [r['address']]!=lookup[r['module'],name]:
                    raise ValueError(name)
                pair = r['host'],r['win64']
                if 'no-rule' in pair:
                    continue
                if 'baseline' in pair or 'no-plan' in pair:
                    raise ValueError(r)
                status = '/'.join(pair)
                rank = 0
                if 'compile' not in pair and r['variant']:
                    compiled.add(name)
                    rank = 2
                elif pair.count('compile')==1:
                    rank = 1
                if pair==('equal','equal'):
                    verify(root,r)
                    rank = 3
                if name not in best or rank>best[name][0]:
                    best[name] = (rank,status,r['variant'] or '-')
    writer = csv.writer(sys.stdout,delimiter='\t',lineterminator='\n')
    writer.writerow(['module','address','name','comparison','rule'])
    for row in ledger:
        name, module = row['name'],row['module']
        address, = lookup[module,name]
        rank,status,rule = best.get(name,(-1,'outside','-'))
        stats[rank]+=1
        writer.writerow([module,address,name,status,rule])
    print(len(compiled),'compiled on both, ranks',stats,file=sys.stderr)


if __name__=='__main__':
    main(list(map(Path,sys.argv[1:])))
