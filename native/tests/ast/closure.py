"""Offline provider graph. Never feed historical COFF objects to a linker."""
import argparse
from collections import defaultdict, deque, Counter
import json
from pathlib import Path
import re
import subprocess

OVERLAY = Path('../src/overlay002')
RUNTIME = set('abort exit free malloc calloc realloc memcmp memmove memcpy memset strlen strcpy strncpy strcmp snprintf sprintf puts fprintf fwrite stderr __mingw_vfprintf __imp___acrt_iob_func __mingw_vsnprintf __mingw_vsprintf'.split())


def read_objects(objects):
    exports = defaultdict(set)
    uses = defaultdict(set)
    for start in range(0, len(objects), 100):
        batch = objects[start:start+100]
        output = subprocess.check_output(['nm','-A','-g','-P',*batch],text=True)
        for line in output.splitlines():
            obj, name, kind, *_ = line.split()
            obj = obj.removesuffix(':')
            if name.startswith(('.refptr.', '__real@', '__xmm@')):
                continue
            if kind == 'U':
                uses[obj].add(name)
            elif kind in 'TDBRS':
                exports[name].add(obj)
    return exports, uses


def history(raw):
    sources, tags = {}, {}
    for path, item in json.loads((raw/'units.json').read_text()).items():
        if not item['compiled']:
            continue
        obj = str(raw/(path[:-2].replace('/','_')+'.obj'))
        sources[obj] = str(OVERLAY/path)
        tags[obj] = item['tags']
    for path, item in json.loads((raw/'closure/units.json').read_text()).items():
        if item.get('included'):
            sources[item['obj']] = str(Path('..')/path)
            tags[item['obj']] = item['tags']
    return sources, tags


def inventory(filename):
    risks = defaultdict(set)
    definitions = defaultdict(set)
    declarations = defaultdict(list)
    for line in filename.read_text().splitlines():
        path, kind, *fields = line.split('\t')
        if kind=='def':
            definitions[fields[0]].add(fields[1])
        elif kind=='decl':
            declarations[path].append(fields)
        elif kind not in ('call','ok'):
            risks[path].add(kind)
    for path, calls in declarations.items():
        for name, signature in calls:
            if name in definitions and definitions[name]!={signature}:
                risks[path].add('signature')
    return risks, definitions


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--raw', type=Path, default=Path('build/raw34'))
    parser.add_argument('--archive',type=Path,default=Path('build/direct/win64/libgxpc.a'))
    parser.add_argument('--ast',type=Path,default=Path('build/ast-review/inventory.tsv'))
    parser.add_argument('--out',type=Path,default=Path('build/global-audit'))
    parser.add_argument('--root',default='func_ov002_0229a98c')
    parser.add_argument('--effects', action='store_true',
                        help='Also project all callback identities in the four EUR effect tables')
    args = parser.parse_args()
    args.out.mkdir(exist_ok=True,parents=True)
    sources, tags = history(args.raw)
    old, imports = read_objects(sorted(sources))
    direct, live = read_objects([args.archive])
    imports.update(live)
    exports_by_obj = defaultdict(set)
    for name, providers in old.items():
        for provider in providers:
            exports_by_obj[provider].add(name)
    risks, definitions = inventory(args.ast)
    pending = deque([(args.root,'-',0)])
    if args.effects:
        # Native identities alone create no relocations. Include pending roles
        # in the offline workload estimate even before their dispatch is wired.
        roles = ('resolve','fitsSlot','canActivate','start','choose')
        callbacks = {role: set() for role in roles}
        for suffix, size in [('be1ac',193),('bf3c4',224),('c08c4',477),('c357c',812)]:
            path = OVERLAY / ('data_ov002_022'+suffix+'.c')
            records = re.findall(r'\{ 0x[0-9a-f]+, (\w+), (\w+), (\w+), (\w+), (\w+) \}',path.read_text())
            if len(records)!=size:
                raise ValueError(path)
            for record in records:
                for role, name in zip(roles,record):
                    if name!='0':
                        callbacks[role].add(name)
        for role,names in callbacks.items():
            print(role,len(names),'exports only',len(names & direct.keys()))
            pending.extend((name,role,1) for name in sorted(names))
    seen, blocked, rows = set(), set(), []
    while pending:
        symbol, parent, depth = pending.popleft()
        if symbol in RUNTIME or symbol.startswith(('__imp_', '__chkstk', '__mingw_')):
            continue
        choices = direct.get(symbol) or old.get(symbol,set())
        if len(choices)!=1:
            blocked.add((symbol,len(choices)))
            continue
        obj, = choices
        if obj in seen:
            continue
        seen.add(obj)
        if obj in sources:
            path = sources[obj]
            flags = set(tags[obj]) | risks[path]
            if not path.startswith(str(OVERLAY)+'/'):
                flags.add('outside-overlay')
            if any(name in direct for name in exports_by_obj.get(obj,())):
                flags.add('duplicate')
            rows.append((path,symbol,parent,depth,','.join(sorted(flags)) or '-'))
        pending.extend((name,symbol,depth+1) for name in sorted(imports[obj]))
    def write(name, items):
        (args.out/name).write_text(''.join('\t'.join(map(str,row))+'\n' for row in items))
    write('providers.tsv',rows)
    write('blocked.tsv',sorted(blocked))
    print('native',len(seen)-len(rows),'candidates',len(rows),'without flags',
          sum(r[-1]=='-' for r in rows),'missing',len(blocked))
    print(Counter(k for row in rows for k in row[-1].split(',')))
    for name in ('data/data_ov002_022cad34','data_ov002_022c9ad0'):
        path = OVERLAY/(name+'.c')
        entries = re.findall(r'\{\s*0x[0-9a-f]+,\s*(\w+)\s*\}',path.read_text())
        counts = Counter()
        for fn in set(entries):
            if fn in direct:
                counts['native']+=1
            elif len(old.get(fn,()))!=1:
                counts['missing']+=1
            else:
                obj, = old[fn]
                kind = 'review' if tags[obj] or risks[sources[obj]] else 'unflagged'
                counts[kind]+=1
        print(path.name,len(entries),len(set(entries)),counts)


if __name__=='__main__':
    main()
