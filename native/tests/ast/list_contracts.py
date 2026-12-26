"""Offline ABI validation of the 391-entry EUR list table, never a build step."""
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import subprocess

ROOT = Path('../src/overlay002')
CLANG = Path(os.getenv('LLVM_ROOT','/usr/lib64/rocm/llvm'))/'bin/clang'
TABLE = ROOT/'data/data_ov002_022cad34.c'


def inspect(name):
    port = Path('pc/lists')/(name+'.c')
    source = ROOT/(name+'.c')
    path = port if port.exists() else source
    args = [CLANG,'-std=c11','-DGX_DIRECT','-Ipc','-I../include',
            '-I../libs/nitro/include','-iquote',ROOT,'-fsyntax-only',
            '-Xclang','-ast-dump=json','-Xclang','-ast-dump-filter',
            '-Xclang',name,path]
    node = json.loads(subprocess.check_output(args))
    if node['name']!=name or node['type']['qualType']!='void (int, int, int)':
        raise ValueError((path,node.get('type')))
    parameters = {child['name'] for child in node['inner'] if child['kind']=='ParmVarDecl'}
    if len(parameters)!=3 or node['inner'][-1]['kind']!='CompoundStmt':
        raise ValueError(path)
    if not port.exists():
        return 'original'
    code = port.read_text()
    for param in re.findall(r'^\s*\(void\)(\w+);',code,re.M):
        if param not in parameters:
            raise ValueError((path,param))
    stripped = re.sub(r'^\s*\(void\)\w+;', '', code, flags=re.M)
    if stripped.split()==source.read_text().split():
        return 'only explicit unused parameters'
    return 'adapted'


if __name__=='__main__':
    entries = re.findall(r'\{\s*0x[0-9a-f]+,\s*(\w+)\s*\}',TABLE.read_text())
    if len(entries)!=391 or len(set(entries))!=234:
        raise ValueError('Unexpected EUR list table')
    with ThreadPoolExecutor(3) as workers:
        print(Counter(workers.map(inspect, sorted(set(entries)))))
