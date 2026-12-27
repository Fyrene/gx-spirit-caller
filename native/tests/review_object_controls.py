"""Positive and negative controls for review_objects.compare."""
from pathlib import Path
from tempfile import TemporaryDirectory
from review_objects import TARGETS, build, compare, layout_pass
from review_diagnostics import difference
from review_object_report import batch_load, loaded, globals_at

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
    objects=[]
    for target in TARGETS:
        def compile_one(tag, code):
            obj, error = build(folder/'probe.c', target, tag, folder, code, folder,
                               ['-std=c11','-O2','-Wall','-Wextra','-Werror','-fno-strict-aliasing'])
            if not obj:
                raise RuntimeError(error)
            objects.append(obj)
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
    images=batch_load(objects+objects[:1])
    symbols=globals_at(images)
    for path in objects:
        if images[path]!=loaded(path) or len(symbols[path,'f'])!=1 or symbols[path,'first']:
            raise ValueError(('batched object drift',path))
    print(len(images),'individual and grouped section/relocation/code dumps identical')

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

from review_objects import duel_fields
core='#include "ov002_core.h"'
sample='{ D016C->f_d44 = 7; }'
converted,tag=duel_fields('f',sample,core)
assert tag=='duel-subview' and 'dialogResult)==7492' in converted
assert 'data_ov002_022cf16c.dialogResult = 7;' in converted
for bad in ('f_d10','f_d440','f_d28','f_d44x','f_d44 + D016C->bad'):
    assert duel_fields('f',sample.replace('f_d44',bad),core)[1]=='original'
for header in ('',core+'\n#define D016C ptr'):
    assert duel_fields('f',sample,header)[1]=='original'

from review_objects import duel_words
for suffix,old in [('0226baf8','idx * 4'),('0226c884','a1 * 20'),('0226c884','0xa2')]:
    key='func_ov002_'+suffix
    unit=Path('../src/overlay002',key+'.c').read_text()
    fragment=unit[unit.index('{'):]
    assert duel_words(key,fragment,unit)[1]=='duel-words'
    assert duel_words(key,fragment.replace(old,old+' + 1'),unit)[1]=='original'
print('D016C fields, strides and request index controls OK')

from review_objects import single_record
old=[('struct S *','self'),('int','arg')]
caller='{return leaf(self,arg);}'
one='{return leaf(self);}'
assert single_record(old,old[:1],caller,one,{'leaf'})==(one,'unused-forward')
for bad in ('{return leaf(self,arg+1);}','{return leaf(other,arg);}',
            '{return leaf(self,arg)+arg;}','{return other(self,arg);}'):
    assert single_record(old,old[:1],bad,one,{'leaf'})==(bad,'original')
assert single_record(old,old[:1],caller,one,set())[1]=='original'
assert single_record(old,old[:1],caller,'{return other(self);}',{'leaf'})[1]=='original'
assert single_record(old,old,caller,one,{'leaf'})[1]=='original'
assert single_record([old[0],('void *','arg')],old[:1],caller,one,{'leaf'})[1]=='original'
print('single-record forwarding and 8 refusals OK')

from review_objects import forward_pointer
key='Ov002_ResolveChthonianBlast'
call='Ov002_DealEffectDamage(card, card->side, (unsigned)card->pad[1] >> 1);'
test='{int result; Ov002_DestroySlots((int)card, m); result = '+call+'}'
direct='{ Ov002_DestroySlots(card, m); '+call+'}'
assert forward_pointer(key,test,direct)==(direct,'unused-forward+pointer')
for bad in (test+'return result;',test.replace('(int)card','(int)other'),
            test.replace('card->side','other'),test.replace('result = ','result += ')):
    assert forward_pointer(key,bad,direct)[1]=='original'
assert forward_pointer(key,test,direct.replace('DestroySlots','Other'))[1]=='original'
print('forwarded pointer, retained damage call and 5 refusals OK')

from review_objects import typed_owner
def view(assignment='source',field='int',tail='int',body='{return self->id;}'):
    return typed_owner([('struct Rec *','self'),('int','k')],
                       [('void *','source'),(tail,'k')],body,
                       '{ struct Rec *self = '+assignment+'; (void)k; return self->id;}',
                       'struct Rec { int id; };','struct Rec { '+field+' id; };')
assert view()==('{\n    struct Rec *self = source;\n    (void)k;return self->id;}','private-view')
for refused in (view('source + 1'),view('(struct Rec *)source'),view(field='short'),
                view(tail='unsigned'),view(body='{return source(self);}')):
    assert refused[1]=='original'

def alias_view(definition):
    return typed_owner([('Rec *','self')],[('void *','arg')],'{return self->id;}',
                       '{ Rec *self = arg; return self->id;}',
                       'typedef struct { int id; } Rec;',definition)
assert alias_view('typedef struct { int id; } Rec;')[1]=='private-view'
for definition in ('typedef struct { short id; } Rec;', 'typedef struct { int id; } Other;',
                   'typedef struct { int id; } *Rec;', 'typedef int Rec;'):
    assert alias_view(definition)[1]=='original'

from review_reuse import dead_context, stats
old=[('void *','p'),('int','n')]
new=[('void *','p'),('void *','n')]
assert dead_context('leaf(p,n)',old,new,{'leaf'})=='leaf(p,n != 0)'
for call in ('leaf(p,n++)','other(p,n)','leaf(q,n)','leaf(p,n,0)','leaf(p,get(n))'):
    assert dead_context(call,old,new,{'leaf'})==call
assert dead_context('leaf(p,n)',old,old,{'leaf'})=='leaf(p,n)'
trial='int buf[11]; Ov002_ComputeCardStats(a,b,buf); return buf[5];'
assert stats(trial)=='Ov002CardStats buf; Ov002_ComputeCardStats(a,b,&buf); return buf.attack;'
for bad in (trial.replace('[11]','[10]'),trial.replace('[5]','[3]'),
            trial.replace('[5]','[i]'),trial.replace('Compute','Fake')):
    assert stats(bad)==bad
print('context and stats: two positives and ten refusals')

from review_reuse import selection
for ident,oldtext,badtext in (
        ('02280b74','0x868','0x864'), ('02280b74','0x14','0x10'),
        ('0228cdc0','0xcf8','0xcf4'), ('0228cdc0','count = 0','count = j'),
        ('0228df3c','func_ov002_0228c81c((int)self','other((int)self')):
    name='func_ov002_'+ident
    text=Path('../src/overlay002',name+'.c').read_text()
    body=text[text.index('{',text.index('int '+name+'(')):]
    assert selection(name,[],[],body,set())[1]!='original'
    assert oldtext in body
    try:
        selection(name,[],[],body.replace(oldtext,badtext,1),set())
    except ValueError:
        continue
    raise AssertionError((name,oldtext))
print('selection: reject changed offsets, live locals and callee')

from review_reuse import row_addresses
for name in ('Ov002_ComputeSlotLevel','Ov002_GetSlotAttributeWithPriority',
             'func_ov002_021ebacc','func_ov002_0223c918','func_ov002_0223cf18','func_ov002_022979bc'):
    text=Path('../src/overlay002',name+'.c').read_text()
    body=text[text.index('{',text.index(name+'(')):]
    assert row_addresses(name,[],[],body,set())[1]=='row-address'
    assert row_addresses(name,[],['extra'],body,set())[1]=='original'
    for token in ('0x868','data_ov002_022cf16c'):
        try:
            row_addresses(name,[],[],body.replace(token,'other'),set())
        except ValueError:
            continue
        raise AssertionError((name,token))
print('player rows: six positives and 18 refusals')
