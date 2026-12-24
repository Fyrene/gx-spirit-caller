"""Count reachable imports per original scene step, without linking substitutes."""
import csv
from pathlib import Path
import subprocess as sp
import sys
from eur_alias import aliases

def symbols(path,*options):
    lines=sp.check_output(['nm','-g',*options,path],text=True).splitlines()
    return {line.split()[-1] for line in lines if len(line.split())>=2}

ir,exe,probe,archive,*roots=sys.argv[1:]
with open('build/comparison/eur.tsv') as f:
    mapping=aliases(csv.DictReader(f,delimiter='\t'))
linked=symbols(exe,'--defined-only')
runtime={name.split('@')[0] for name in symbols(exe,'-D','-u') if '@GLIBC_' in name}
tested_binary=symbols(probe,"--defined-only")
archive_defs=symbols(archive,'--defined-only')
for root in roots:
    dest=Path('build')/('imports-'+root)
    sp.run([sys.executable,'-B','probe_dce.py',ir,dest.with_suffix('.obj'),root],check=True)
    if root not in symbols(dest.with_suffix('.obj'),'--defined-only'):
        raise ValueError('missing root '+root)
    names=symbols(dest.with_suffix('.obj'),'-u')
    groups={'linked':[],'dynamic runtime':[],'probe only':[],'archive':[],'alias candidate':[],'unknown':[]}
    with dest.with_suffix('.tsv').open('w') as f:
        print('name\tclass\tcandidate',file=f)
        for name in sorted(names):
            candidate=mapping.get(name,name)
            if name in linked: kind='linked'
            elif name in runtime: kind='dynamic runtime'
            elif name in tested_binary: kind='probe only'
            elif name in archive_defs: kind='archive'
            elif candidate in linked|tested_binary|archive_defs: kind='alias candidate'
            else: kind='unknown'
            groups[kind].append(name)
            print(name,kind,candidate,sep='\t',file=f)
    print(root,{k:len(v) for k,v in groups.items()})
