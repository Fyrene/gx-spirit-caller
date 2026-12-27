"""Positive and negative controls for review_objects.compare."""
from pathlib import Path
from tempfile import TemporaryDirectory
from review_objects import TARGETS, build, compare, layout_pass
from review_diagnostics import difference

source = """
extern int first(int), second(int);
extern int array[];
int *ref = array+1;
int f(int x) { return first(x)+37; }
"""
variants = {
    'same': source,
    'call': source.replace('first(x)', 'second(x)'),
    'addend': source.replace('array+1', 'array+2'),
    'constant': source.replace('+37', '+39'),
    'operation': source.replace('+37', '^37'),
    'width': source.replace('int *ref', 'int **ref').replace('array+1', '&other')
                   .replace('extern int array[];', 'extern int *other;'),
}

with TemporaryDirectory(dir='build') as temp:
    folder = Path(temp)
    for target in TARGETS:
        def compile_one(tag, code):
            obj, error = build(folder/'probe.c', target, tag, folder, code, folder,
                               ['-std=c11','-O2','-Wall','-Wextra','-Werror','-fno-strict-aliasing'])
            if not obj:
                raise RuntimeError(error)
            return obj
        base = compile_one('base', source)
        for tag, code in variants.items():
            obj = compile_one(tag, code)
            status, _ = compare(base, obj)
            if (tag == 'same') != (status == 'equal'):
                raise ValueError((target,tag,status))
            if tag == 'call' and difference(base, obj) != 'target-or-count':
                raise ValueError('lost call target')
            print(target,tag,status)

decl = 'extern char data_ov002_022d016c[];'
load = '*(int *)(data_ov002_022d016c + 0xd74)'
for expression in (load.replace('int','short'), load.replace('int','void *'),
                   load.replace('74','75'), load.replace('74','74 + i'),
                   '"'+load+'"', '/*'+load+'*/', load+' = 1;', load+'[i]'):
    if layout_pass(decl,expression,'') != (expression,0):
        raise ValueError(expression)
if layout_pass(decl,load+';', '') != ('((int)data_ov002_022cf16c.selectedArea);',1):
    raise ValueError('lost signed read')
if layout_pass(decl.replace('char','int'), load, '') != (load,0):
    raise ValueError('word index mistaken for byte offset')
