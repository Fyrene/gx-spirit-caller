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

# Clang must expose the same widening rule at a real comparison. Refuse
# macro expansions, smaller source widths and unrelated build failures.
from review_signed import rewrite
with TemporaryDirectory(dir='build') as temp:
    folder=Path(temp)
    for name, expr, ok in [('plain','value < limit',True), ('sum','value+1 < limit',True),
                           ('macro','PRED',False), ('other','value < limit || missing',False),
                           ('narrow','(unsigned short)value < limit',False),
                           ('shift','value << limit',False)]:
        src='#define PRED (value < limit)\nint check(int value,unsigned limit) {return '+expr+';}'
        flags=['-std=c11','-Wall','-Wextra','-Werror','-O2']
        path=folder/'signed.c'
        changed=rewrite('check',path,src,folder,flags,src.index('{'),len(src))
        if bool(changed)!=ok:
            raise ValueError((name,changed))
        if ok:
            expected=src.replace('return '+expr,'return ((unsigned int)('+expr.split(' < ')[0]+')) < limit')
            if changed!=expected:
                raise ValueError((name,changed,expected))
        print('sign',name,'accepted' if changed else 'refused')

from review_unused import remove
for decl in ('int tmp = effect();','int tmp[bound()];','volatile int tmp;',
             'static int tmp;', 'int tmp; tmp=1;', 'int tmp;\nint tmp;',
             '/*\nint tmp;\n*/', 'int *tmp, i;'):
    if remove('{\n'+decl+'\n}',{'tmp'}) is not None:
        raise ValueError(decl)
if remove('{\nint i, tmp, k;\nstruct Obj *dead;\n}',{'tmp','dead'})!='{\nint i, k;\n\n}':
    raise ValueError('failed declaration split')
print('dead locals: declaration split and 8 refusals OK')

from review_objects import bindings
request='func_ov002_022592ec((int)func_ov002_02270ba0)'
native='func_ov002_022592ec(pc_request_reference(func_ov002_02270ba0))'
if bindings('f',request,native)!=(native,'filter7'):
    raise ValueError('request round trip')
for other in (native.replace('ba0','ca8'),native.replace('592ec','59324')):
    if bindings('f',request,other)!=(request,'original'):
        raise ValueError('changed request provider')
stat='int info[11]; func_ov002_0227b090(player, slot, (int)info); return info[5];'
typed='Ov002CardStats info; func_ov002_0227b090(player, slot, &info); return info.attack;'
if bindings('func_ov002_0228c584',stat,typed)!=(typed,'stat-output'):
    raise ValueError('attack type')
for other in (stat.replace('[11]','[10]'),stat.replace('[5]','[7]'),stat.replace('slot','other')):
    if bindings('func_ov002_0228c584',other,typed)!=(other,'original'):
        raise ValueError('unknown output')
print('request and stat controls OK')
