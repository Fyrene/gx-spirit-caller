"""Cross-check common resource signatures. Never classifies a caller as equivalent."""
from collections import Counter,defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import subprocess as sp
import sys,time
from review_triage import opened,obj,rank,tokens
from review_duel_bank import function_tree,walk

contracts={
    'Task_Invoke':('pc/resources.c','void(void *)'),
    'Task_InvokeLocked':('duel_heap.c','void(void *)'),
    'GraphicsLoad_Run':('pc/graphics.c','int(BackgroundLoad *)'),
    'GraphicsLoad_Init':('pc/resources.c','int(BackgroundLoad *)'),
    'ScriptObject_ReadOperand':('../src/main/ScriptObject_ReadOperand.c','int(void *,int,int)'),
    'File_Load':('pc/resources.c','void *(const char *,int,int)'),
    'host_io':('video_memory.c','unsigned char[8192]'),
}

def main(out):
    start=time.monotonic()
    out.resolve().relative_to(Path('build').resolve())
    out.mkdir()
    flags=obj.production_flags()
    units=defaultdict(set)
    jobs=[]
    for name,(unit,_) in contracts.items():
        units[Path(unit)].add(name)
    for r,pair in opened():
        if len(pair)!=2:
            continue
        a,b=(tokens(*p) for p in pair)
        if not set(rank(a,b)[3]).intersection(contracts):
            continue
        jobs.append((Path(r['native']).relative_to('native'),r['name'],a,b))
    def analyze(job):
        unit,name,a,b=job
        tree=function_tree(unit,name,flags['win64',str(unit)])
        seen=Counter(d['name'] for n in walk(tree) if n.get('kind')=='DeclRefExpr'
                     and (d:=n['referencedDecl']).get('name') in contracts)
        return unit,name,seen,[(k,a.count(k),b.count(k),seen[k]) for k in contracts if k in a or k in b or k in seen]
    with ThreadPoolExecutor(3) as pool, (out/'sites.tsv').open('w') as stream:
        for unit,name,seen,sites in pool.map(analyze,jobs):
            units[unit].update(seen)
            for k,x,y,z in sites:
                print(name,unit,k,x,y,z,sep='\t',file=stream)
    # A wrapper with no direct call does not prove that the service was lost.
    # Include every real operand reader, even when it moved into another helper.
    reader='ScriptObject_ReadOperand'
    callers=[]
    for t in obj.TARGETS:
        lib=Path('build/direct',t,'libgxpc.a')
        lines=sp.check_output(['nm','-A','-u',lib],text=True).splitlines()
        callers.append({Path(line.split(':')[-2]).stem for line in lines if line.endswith(' U '+reader)})
    assert callers[0] and callers[0]==callers[1]
    for stem in sorted(callers[0]):
        unit,=[Path(k) for t,k in flags if t=='host' and Path(k).stem==stem]
        assert unit.parent==Path('pc') or unit==Path('../src/main/ScriptObject_Compare.c')
        assert unit.name not in obj.EXCLUDED and reader in unit.read_text()
        units[unit].add(reader)
    print(len(callers[0]),'operand importers per archive')
    def check(unit):
        directory=out/unit.stem
        directory.mkdir()
        source=unit.read_text()
        names=sorted(units[unit])
        if not names:
            return unit,'no direct references',0
        suffix=''.join('\n_Static_assert(__builtin_types_compatible_p(__typeof__(' + k + '),'
                       + contracts[k][1]+'),"'+k+'");\n' for k in names)
        results=[]
        for t in obj.TARGETS:
            def build(label,s):
                return obj.build(directory/unit.name,t,label,directory,s,unit.parent,flags[t,str(unit)])
            before,e=build('base',source)
            after,f=build('checked',source+suffix)
            if not before or not after:
                results.append('error: '+(e or f))
            else:
                results.append(obj.compare(before,after)[0])
            if unit==Path('pc/resources.c'):
                wrong,msg=build('wrong',source+suffix.replace('void *(const char *,int,int)','int(const char *,int,int)'))
                assert wrong is None and 'File_Load' in msg,msg
        return unit,'/'.join(results),len(names)
    counts=Counter()
    with ThreadPoolExecutor(3) as pool,(out/'units.tsv').open('w') as stream:
        for unit,status,n in pool.map(check,units):
            counts[status]+=1
            print(unit,status,n,sep='\t',file=stream)
            if status!='equal/equal':
                print(unit,status)
    assert set(counts)<={'equal/equal','no direct references'},counts
    print(len(jobs),'functions',len(units),'units',counts,round(time.monotonic()-start,2),'seconds')

if __name__=='__main__':
    main(Path(sys.argv[1]))
