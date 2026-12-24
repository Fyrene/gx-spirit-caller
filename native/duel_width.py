"""Bind scalar arguments and a single word of the shared selection list."""
from pathlib import Path
import re
root=Path('../src/overlay002')
out=Path('build/width-abi')
out.mkdir(exist_ok=True)
def publish(p,s):
    # Stack with any earlier reviewed fit adapter. No source is edited.
    dest=out/p.name
    s=s.replace('"ov002_core.h"', '"../../../src/overlay002/ov002_core.h"')
    if not dest.exists() or dest.read_text()!=s:dest.write_text(s)

name='Ov002_CountListableCards'
if 'int Ov002_CountListableCards(int player, int arg1, int arg2)' not in (root/(name+'.c')).read_text():
    raise ValueError('provider changed')
converted=[]
for p in sorted(root.glob('*.c')):
    prior=Path('build/slot-abi')/p.name
    s=(prior if prior.exists() else p).read_text()
    before=s
    decl=r'extern int Ov002_CountListableCards\(void \*\w*,\s*int(?: \w+)?,\s*int(?: \w+)?\);'
    if re.search(decl,s):
        calls=re.findall(r'Ov002_CountListableCards\(([^,\n]+),',re.sub(r'/\*.*?\*/','',re.sub(decl,'',s),flags=re.S))
        # The four untyped "self" callers require a separate upstream proof.
        if calls and all(a.strip()!='self' for a in calls):
            s=re.sub(decl,'extern int Ov002_CountListableCards(int,int,int);',s)
            s=s.replace('Ov002_CountListableCards((void *)','Ov002_CountListableCards(')
            converted.append(p.stem)
    if p.stem=='func_ov002_021afb64':
        if s.count('*(void **)(data_ov002_022cdc78 + 0x8) = p;')!=1:raise ValueError('cursor')
        s=s.replace('021afb64(void *p)','021afb64(int p)').replace('*(void **)','*(int *)')
    elif 'extern void func_ov002_021afb64(' in s:
        s=re.sub(r'func_ov002_021afb64\(void \*p?\);','func_ov002_021afb64(int);',s)
        if p.stem=='func_ov002_022a28a0':
            # The array contains indices passed to both the selection and rank setters.
            for a,b in [('void **f68;', 'int *f68;'),('void *entry;', 'int entry;'),
                        ('(int)self->f68','self->f68'),('(int)entry','entry')]:
                if s.count(a)!=1:raise ValueError(a)
                s=s.replace(a,b)
    if before!=s:publish(p,s)
print('list argument declarations',len(converted))
# The caller passes an effect pointer. This tail call drops it on both ABIs.
p=root/'Ov002_CountFreeMonsterZonesFor.c'
s=p.read_text()
assert s.count('int unused_a, int b')==1
publish(p,s.replace('int unused_a, int b','void *unused_a, int b'))
