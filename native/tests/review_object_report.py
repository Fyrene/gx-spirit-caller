"""Verify mechanical matches against built game objects and print a ledger snapshot."""
from collections import Counter, defaultdict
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
    sections = section_list(path,headers)
    options = [opt for section in sections for opt in ('-j',section[0])]
    def dump(flag):
        return sp.check_output(['objdump',flag,*options,path]).split(b'\n',2)[-1]
    return sections, dump('-r'), dump('-s'), dump('-d')


def section_list(path,headers):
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
    return sections

def dump_many(paths,options):
    # Do not infer file boundaries from an empty relocation or code block.
    # Require exactly the expected file names in order, even for empty sections.
    for i in range(0,len(paths),64):
        batch=paths[i:i+64]
        data=sp.check_output(['objdump',*options,*batch])
        headers=list(re.finditer(rb'\n([^\n]+): +file format (elf64-x86-64|pe-x86-64)\n',data))
        if ([m[1] for m in headers]!=[bytes(p) for p in batch] or headers[0].start()!=0
                or len({m[2] for m in headers})!=1):
            raise ValueError(('unexpected objdump headers',batch))
        for j,(path,m) in enumerate(zip(batch,headers,strict=True)):
            end=headers[j+1].start() if j+1<len(batch) else len(data)
            yield path,data[m.end():end]

def batch_load(paths):
    # Only combine objects with the same target and ordered section names.
    # All data is read afresh in this process, without a persistent cache.
    groups=defaultdict(list)
    result={}
    for path in dict.fromkeys(paths):
        groups[path.read_bytes()[:2]].append(path)
    for magic,items in groups.items():
        if magic not in (b'\x7fE',b'\x64\x86'):
            raise ValueError(magic)
        layouts=defaultdict(list)
        for path,header in dump_many(items,['-h']):
            sections=section_list(path,header.decode().splitlines())
            layouts[tuple(s[0] for s in sections)].append(path)
            result[path]=[sections]
        for names,objects in layouts.items():
            options=[opt for name in names for opt in ('-j',name)]
            for flag in ['-r','-s','-d']:
                for path,block in dump_many(objects,[flag,*options]):
                    result[path].append(block)
    return {p:tuple(data) for p,data in result.items()}

def evidence_paths(root,row,target):
    path=root/(row['module']+'-'+row['name'])/(target+'-eur.o')
    unit=row['unit'].removeprefix('native/').removeprefix('pc/')
    return path,Path('build/direct',target,Path(unit).with_suffix('.o'))

def globals_at(paths):
    result=defaultdict(list)
    files=list(paths)
    for i in range(0,len(files),64):
        batch=files[i:i+64]
        output=sp.check_output(['nm','-A','-g','--defined-only',*batch],text=True)
        for line in output.splitlines():
            match=re.fullmatch(r'(.+):([0-9a-f]+) T (.+)',line)
            if match:
                result[Path(match[1]),match[3]].append(int(match[2],16))
    return result

def verify(root, row, images, symbols):
    name = row['name']
    for target in TARGETS:
        path,prod=evidence_paths(root,row,target)
        if len(symbols[path,name])!=1 or symbols[path,name]!=symbols[prod,name]:
            raise ValueError(('missing or moved definition',name,target))
        status,digest = compare(path,path)
        if status!='equal' or digest!=row[target+'_detail']:
            raise ValueError(('candidate changed',name,target))
        actual, expected = images[path], images[prod]
        if actual!=expected:
            raise ValueError(('production mismatch',name,target,[a!=b for a,b in zip(actual,expected)]))


def main(roots):
    lookup = addresses()
    with open('../docs/batches/eur-review.tsv') as stream:
        ledger = list(csv.DictReader(stream,delimiter='\t'))
    best = {}
    stats = Counter()
    compiled = set()
    proofs_by_key={}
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
                    # Refresh a stale context only with an equal pair under
                    # the same rule, address, module, unit and export.
                    key=tuple(r[k] for k in ('module','address','unit','name','variant'))
                    proofs_by_key[key]=(root,r)
                    rank = 3
                if name not in best or rank>best[name][0]:
                    best[name] = (rank,status,r['variant'] or '-')
    proofs=list(proofs_by_key.values())
    images=batch_load(p for root,r in proofs for t in TARGETS for p in evidence_paths(root,r,t))
    symbols=globals_at(images)
    for root,r in proofs:
        verify(root,r,images,symbols)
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
