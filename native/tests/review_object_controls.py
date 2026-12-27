"""Positive and negative controls for review_objects.compare."""
from pathlib import Path
from tempfile import TemporaryDirectory
from review_objects import TARGETS, build, compare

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
            status, _ = compare(base, compile_one(tag, code))
            if (tag == 'same') != (status == 'equal'):
                raise ValueError((target,tag,status))
            print(target,tag,status)
