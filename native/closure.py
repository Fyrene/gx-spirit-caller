"""Measure a transitive COFF link. Never install candidates into a game build."""
from bisect import bisect_right
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import json
import re
import subprocess


def eur_index(config):
    """Map names to owning units, keeping overlay address spaces separate."""
    owners=defaultdict(set)
    refs=Counter()
    outgoing=defaultdict(set)
    for symbols in sorted(config.rglob('symbols.txt')):
        d=symbols.parent
        module='main' if d==config else d.name
        if module.startswith('ov'):
            module=f'overlay({int(module[2:])})'
        spans=[]
        unit=None
        for line in (d/'delinks.txt').read_text().splitlines():
            if line and not line[0].isspace():
                unit=line.split(':')[0] if ':' in line else None
            elif unit:
                m=re.search(r'start:(0x\w+) end:(0x\w+)',line)
                if m: spans.append((int(m[1],16),int(m[2],16),unit))
        spans.sort()
        starts=[x[0] for x in spans]
        def owner(addr):
            i=bisect_right(starts,addr)-1
            return spans[i][2] if i>=0 and addr<spans[i][1] else ''
        for line in symbols.read_text().splitlines():
            m=re.match(r'(\S+) kind:(\w+).*?addr:(0x[0-9a-fA-F]+)',line)
            if m:
                addr=int(m[3],16)
                owners[m[1]].add((module,addr,m[2],owner(addr)))
        for line in (d/'relocs.txt').read_text().splitlines():
            m=re.match(r'from:(0x\w+) kind:(\w+) to:(0x\w+).*?module:(\S+)',line)
            if not m: continue
            refs[m[4],int(m[3],16)]+=1
            if m[2]=='load' and owner(int(m[1],16)):
                outgoing[owner(int(m[1],16))].add((m[4],int(m[3],16)))
    return owners,refs,outgoing


def run(opts,flags,objects,support,defs,uses,records,sources,diagnostics):
    dest=opts.out/('closure-platform' if opts.host_exports else 'closure')
    host=set()
    if opts.host_exports:
        for line in subprocess.check_output(['nm','-P','-g',opts.host_exports],text=True).splitlines():
            sym,kind,*_=line.split()
            if kind in 'TDRBCS': host.add(sym)
    # Do not substitute DS implementations for the host C runtime.
    crt=set('abort exit strlen _tls_index malloc free mbtowc memcmp memcpy memmove memset memchr nan scalbn fprintf sprintf sscanf strcat strcmp strcpy strncmp strncpy vsnprintf vsscanf fopen fclose ferror fread fgetc'.split())
    dest.mkdir(exist_ok=True)
    index,refs,loads=eur_index(Path('../config/eur/arm9'))
    with (dest/'owners.tsv').open('w') as f:
        print('symbol','module','addr','kind','unit','incoming','loads',sep='\t',file=f)
        for sym,entries in sorted(index.items()):
            for mod,addr,kind,unit in sorted(entries):
                print(sym,mod,hex(addr),kind,unit,refs[mod,addr],len(loads[unit]),sep='\t',file=f)
    paths=list(objects)+list(support)
    defined=set(defs)
    needed=set(uses)
    initial=needed-defined
    tried={}
    all_sources=dict(sources)
    for path in support.values():
        if path.endswith('.c'): all_sources[path]=Path(path).read_text()
    scope='overlay('+str(int(opts.root.name[-3:]))+')'
    banks={'main',scope}
    if opts.story_overlay: banks.add('overlay(0)')
    def candidate(sym):
        entries=index.get(sym,set())
        if sym in crt or sym.startswith('__'): return 'host runtime',''
        if not entries: return 'unindexed',''
        if len(entries)!=1: return 'ambiguous provider',''
        mod,addr,kind,unit=next(iter(entries))
        if mod not in banks: return 'other overlay or memory bank',unit
        if sym in host: return 'existing host export to review',unit
        if not unit: return 'unassigned EUR '+kind,unit
        if not (Path('..')/unit).is_file(): return 'missing source',unit
        if unit.endswith(('.s','.S')):
            return ('ARM' if kind=='function' else 'assembly data'),unit
        if not unit.endswith('.c'): return 'non-C',unit
        if unit.startswith('src/'+opts.root.name+'/'):
            row=records.get(unit.split('/',2)[2])
            if row: return ('missing export' if row['compiled'] else 'compile '+','.join(row['errors'])),unit
        if '../'+unit in support.values(): return 'missing export',unit
        if unit in tried: return tried[unit]['reason'],unit
        return 'candidate',unit

    data_units={(k,u) for entries in index.values() for _,_,k,u in entries if k in ('data','bss') and u}
    # Batch order must not determine conflicts or silently alias object names.
    object_names=set()
    def compile_one(unit):
        p=Path('..')/unit
        obj=dest/(unit.replace('/','_')+'.obj')
        proc=opts.batch.compile(flags,p,obj)
        obj.with_suffix('.log').write_text(proc.stdout)
        tags=set()
        for line in proc.stdout.splitlines():
            if 'warning:' in line or 'error:' in line: tags.update(diagnostics(line))
        if proc.returncode:
            if 'error:' not in proc.stdout: raise RuntimeError(proc.stdout[:300])
            return dict(reason='compile '+','.join(sorted(tags)),tags=sorted(tags))
        src=re.sub(r'/\*.*?\*/|//[^\n]*','',p.read_text(),flags=re.S)
        if re.search(r'\b0x0?[4567][0-9a-f]{6}\b|\bREG_\w+',src,re.I): tags.add('hardware')
        if re.search(r'\b0x0?2[0-9a-f]{6}\b',src,re.I): tags.add('DS RAM')
        if loads[unit]: tags.add('EUR load')
        if (('data',unit) in data_units or ('bss',unit) in data_units) and loads[unit]:
            tags.add('data with relocations')
        exports=set()
        imports=set()
        for line in subprocess.check_output(['nm','-g','-P',str(obj)],text=True).splitlines():
            name,kind,*_=line.split()
            if name.startswith(('.refptr.','__real@','__xmm@')): continue
            if kind=='U': imports.add(name)
            if kind in 'TDRBCS': exports.add(name)
        return dict(reason='missing export',obj=str(obj),tags=sorted(tags),exports=sorted(exports),imports=sorted(imports))

    rounds=[]
    while True:
        missing=needed-defined
        batch=defaultdict(set)
        for sym in sorted(missing):
            status,unit=candidate(sym)
            if status=='candidate': batch[unit].add(sym)
        if not batch: break
        names={unit.replace('/','_') for unit in batch}
        if len(names)!=len(batch) or object_names & names: raise ValueError('object name collision')
        object_names.update(names)
        with ThreadPoolExecutor(max_workers=opts.j) as pool:
            results=dict(zip(batch,pool.map(compile_one,batch)))
        counts=Counter(name for row in results.values() for name in row.get('exports',[]))
        for unit,row in results.items():
            tried[unit]=row
            row['round']=len(rounds)+1
            row['requested']=sorted(batch[unit])
            exports=set(row.get('exports',[]))
            if not exports & batch[unit]: continue
            conflicts={s for s in exports if s in defined or s in host or s in crt or counts[s]>1}
            if conflicts:
                row.update(reason='duplicate provider',conflicts=sorted(conflicts))
                continue
            paths.append(row['obj'])
            row['included']=True
            row['reason']='COFF only'
            defined.update(exports)
            needed.update(row['imports'])
            all_sources[unit]=(Path('..')/unit).read_text()
            for sym in row['imports']: uses[sym].add(unit)
        link=subprocess.run([opts.zig,'lld-link','/dll','/noentry','/nodefaultlib','/opt:noref','/errorlimit:0',
                             '/out:'+str(dest/'probe.dll'),*paths],text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
        (dest/f'link-{len(rounds)+1}.log').write_text(link.stdout)
        remaining=needed-defined
        # lld displays the imported function, nm reports the COFF IAT slot.
        observed={('__imp_' if imported else '')+name for imported,name in
                  re.findall(r'undefined symbol: (__declspec\(dllimport\) )?(\S+)',link.stdout)}
        if observed!=remaining or bool(link.returncode)!=bool(remaining) or 'duplicate symbol:' in link.stdout:
            raise RuntimeError(('link inventory disagreement',list(observed^remaining)[:10],link.stdout[:250]))
        row=dict(candidates=len(batch),added=sum(bool(v.get('included')) for v in results.values()),
                 resolved=len(missing-remaining),new=len(remaining-missing),remaining=len(remaining))
        rounds.append(row)
        print(len(rounds),row,flush=True)
    (dest/'units.json').write_text(json.dumps(tried,indent=2,sort_keys=True))
    with (dest/'resolved.tsv').open('w') as f:
        print('symbol','initial','round','unit','tags',sep='\t',file=f)
        for unit,row in tried.items():
            if not row.get('included'): continue
            for sym in sorted(set(row['exports']) & needed):
                print(sym,int(sym in initial),row['round'],unit,','.join(row['tags']),sep='\t',file=f)
    blocked=Counter()
    with (dest/'remaining.tsv').open('w') as f:
        print('symbol','category','unit','consumers',sep='\t',file=f)
        for sym in sorted(needed-defined):
            reason,unit=candidate(sym)
            blocked[reason]+=1
            print(sym,reason,unit,len(uses[sym]),sep='\t',file=f)
    from duel_abi import check
    named={s for s,entries in index.items() if len(entries)==1 and next(iter(entries))[2]=='function'}
    abi=check(all_sources,uses,dest,include_main=True,known_symbols=named)
    risk=defaultdict(set)
    for line in (dest/'abi.tsv').read_text().splitlines()[1:]:
        sym,caller,provider,argument,got,want=line.split('\t')
        risk[sym,argument,got,want].add(caller)
    with (dest/'abi-priority.tsv').open('w') as f:
        print('callers','symbol','argument','declared','defined',sep='\t',file=f)
        for item in sorted(risk,key=lambda k:(-len(risk[k]),k)):
            print(len(risk[item]),*item,sep='\t',file=f)
    suspect=set()
    for line in (dest/'abi.tsv').read_text().splitlines()[1:]:
        sym,caller,provider,*_=line.split('\t')
        suspect.update([caller,provider])
    included=[row for row in tried.values() if row.get('included')]
    assert not any(candidate(sym)[0]=='candidate' for sym in needed-defined)
    report=dict(initial=len(initial),initial_resolved=len(initial & defined),remaining=len(needed-defined),
                no_detected_issue=sum(not row['tags'] and unit not in suspect for unit,row in tried.items() if row.get('included')),
                added=len(included),resolved=sum(r['resolved'] for r in rounds),rounds=rounds,
                tags=Counter(t for row in included for t in row['tags']),blocked=blocked,abi=abi)
    (dest/'summary.json').write_text(json.dumps(report,indent=2))
    print({k:v for k,v in report.items() if k!='rounds'})
