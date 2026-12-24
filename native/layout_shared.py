"""Compare named C records, including nested fields and bit ranges, by target."""
import os, re, subprocess, sys, tempfile
from pathlib import Path

def layouts(target):
    out=Path('build')/('types-'+target)
    cmd=[sys.argv[1],'cc','-target',target,'-I../include','-I../libs/nitro/include',
         '-I../libs/runtime/include','-Xclang','-fdump-record-layouts','-S',
         'layout_shared.c','-o',str(out.with_suffix('.s'))]
    with tempfile.TemporaryDirectory(dir="build") as cache, out.with_suffix(".err").open("w") as log:
        raw=subprocess.check_output(cmd,text=True,stderr=log,env=dict(os.environ,ZIG_GLOBAL_CACHE_DIR=str(Path(cache).resolve())))
    out.with_suffix('.txt').write_text(raw)
    result={}
    for block in raw.split('*** Dumping AST Record Layout'):
        m=re.match(r'\s*0 \| (\w+)\n',block)
        if not m: continue
        size=re.search(r'\[sizeof=(\d+), align=(\d+)\]',block)
        fields=[]
        for line in block[m.end():].splitlines():
            pos,_,field=line.partition('|')
            if pos.strip(): fields.append((pos.strip(),field.rstrip()))
        if m[1] in result: raise ValueError(m[1])
        result[m[1]]=(size.groups(),fields)
    return result

a=layouts('arm-freestanding-eabi')
b=layouts('x86_64-windows-gnu')
if a.keys()!=b.keys(): raise ValueError(a.keys()^b.keys())
with open('build/layouts.tsv','w') as out:
    print('type','arm_size_align','win_size_align','different','pointer_fields',sep='\t',file=out)
    for name in sorted(a):
        pointers=[field.strip() for pos,field in b[name][1] if '*' in field]
        print(name,*('/'.join(d[name][0]) for d in (a,b)),int(a[name]!=b[name]),', '.join(pointers),sep='\t',file=out)
print('shared layouts',len(a),'different',sum(a[k]!=b[k] for k in a))
if a["CardEffect"][0][0]!="24" or b["CardEffect"][0][0]!="48": raise ValueError("review CardEffect")
for name in ('Ov002CardWord','Ov002Slot','Ov002Player','Ov002CardRecord','Ov002Node',
             'Ov002Duel','Ov002Battle','Ov002BattleCard','Ov002BattleDamage'):
    if a[name]!=b[name] or any('*' in field for pos,field in b[name][1]):
        raise ValueError('review required: '+name)
