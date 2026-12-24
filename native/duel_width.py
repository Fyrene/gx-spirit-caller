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
import duel_selection
targets=Path("build/selection-targets.txt").read_text().splitlines()
import duel_card_tables
import duel_display,affine_abi,queue_abi
duel_display.header()
required={
    'Ov002_ResolveSolemnJudgment':'func_ov002_02216f3c',
    'func_ov002_022107b4':'Ov002_CountListableCards',
    'func_ov002_0221bdb0':'Ov002_ReturnSlotToDeck',
    'func_ov002_02249c28':'func_ov002_021c33e4',
    'func_ov002_0224a120':'func_ov002_021ca3f0',
    'func_ov002_02293418':'Ov002_GetChosenListCard',
}
converted=[]
for p in sorted(root.glob('*.c')):
    prior=Path('build/slot-abi')/p.name
    if p.stem=='func_ov002_0229ade0':prior=Path('build/screen-abi')/p.name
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
    # Stat keys are indices into the 53-word maximum table, never addresses.
    if 'func_ov002_021b0bdc(' in s:
        s=re.sub(r'(func_ov002_021b0bdc\()void \*(?:self)?,',r'\1int self,',s)
        s=s.replace('021b0bdc((void *)','021b0bdc(')
        if p.stem=='func_ov002_021b0bdc':
            s=s.replace('021b0b0c(void *self)','021b0b0c(int self)').replace('021b0b54(void *self','021b0b54(int self')
        if p.stem=='func_ov002_021aba60':
            s=s.replace('Ov002_AddPlayerEffect(void *,','Ov002_AddPlayerEffect(int,')
    # IDs smaller than 2^17 and literal addresses use the same argument.
    # Keep all high bits of an address, including those of the stack.
    if 'func_ov002_0229cd88(' in s or 'func_ov002_0229cdb8(' in s:
        s='#include <stdint.h>\n'+s
        s=re.sub(r'extern void (func_ov002_0229cd(?:88|b8))\([^;]+;',r'extern void \1(void *,uintptr_t);',s)
        if p.stem in ('func_ov002_0229cd88','func_ov002_0229cdb8'):
            op='strcpy' if p.stem.endswith('88') else 'strcat'
            s=s.replace('extern int DialogText_Get(unsigned int v);','extern char *DialogText_Get(int);')
            s=s.replace('unsigned int arg1) {','uintptr_t arg1) {')
            start=s.index('    int x = arg1;')
            end=s.index('}',start)
            s=s[:start]+('    const char *x = arg1 < 0x20000 ? DialogText_Get((int)arg1) : (const char *)arg1;\n'
                '    '+op+'(self, x);\n')+s[end:]
        else:
            s=re.sub(r'(func_ov002_0229cdb8\(\w+, *)\((?:u32|unsigned int)\)',r'\1(uintptr_t)',s)
            s=s.replace('0229cdb8(a, &buf[i])','0229cdb8(a, (uintptr_t)&buf[i])')
            s=s.replace('0229cdb8(dst, fmt + 2)','0229cdb8(dst, (uintptr_t)(fmt + 2))')
            for arg in ('fmt','str'):
                s=re.sub(r'\(\(unsigned int\)'+arg+r' & 0x[fF]{3}[Ee]0000\) == 0', '(uintptr_t)'+arg+' < 0x20000',s)
                s=s.replace('DialogText_Get((int)'+arg+')','DialogText_Get((int)(uintptr_t)'+arg+')')
    # A copy key and a hand index are integers. The resolved word is a
    # borrowed pointer, even for a deck selection in the scratch list.
    if p.stem=='Ov002_GetCardWordByCopy':
        s=s.replace('extern int Ov002_FindCard(int)','extern unsigned Ov002_FindCard(unsigned)')
        s=s.replace('int Ov002_GetCardWord','void *Ov002_GetCardWord')
    if p.stem=='Ov002_ResolveChosenOne':
        s=s.replace('idx=Ov002_GetCardWordByCopy','card=Ov002_GetCardWordByCopy')
        s=s.replace('SendHandCardToGrave(self->side,idx,','SendHandCardToGrave(self->side,card,')
    if p.stem=='Ov002_ResolveAnte':
        s=s.replace('int result;', 'void *result;')
    if p.stem in ('Ov002_ResolveChosenOne','Ov002_ResolveAnte','Ov002_ResolvePainfulChoice','func_ov002_0222d464'):
        s=re.sub(r'extern int Ov002_GetCardWordByCopy\([^)]+\);','extern void *Ov002_GetCardWordByCopy(int);',s)
    if p.stem=='Ov002_SendHandCardToGrave':
        s=s.replace('void *a, void *b, void *c','int a, void *b, int c')
    if p.stem=='Ov002_DestroyHandCard':
        s=s.replace('void *self,','int self,').replace('int b, int c','void *b, int c')
    if p.stem=='Ov002_AddDeckCardToHand':
        s=s.replace('int a, int b','int a, void *b')
    if p.stem=='Ov002_ResolveElementalHeroAquaNeos':
        s=s.replace('(int)(data_ov002_022cf16c + (idx','(data_ov002_022cf16c + (idx')
    # Pending side is a word, immediately followed by the action code.
    if p.stem in ('Ov002_StartManticoreOfDarkness','func_ov002_0226a928',
                  'func_ov002_0226b400','func_ov002_0226b73c'):
        s=s.replace('void *side','int side')
        if p.stem=='func_ov002_0226b400':
            s=s.replace('void *arg0','int arg0')
    if p.stem in ('Ov002_DiscardHandCard','func_ov002_021d7a1c',
                  'func_ov002_021d7c40','Ov002_DiscardHandCardForHandLimit'):
        s=s.replace('void *arg0','int arg0').replace('extern int Ov002_GetCardWord','extern void *Ov002_GetCardWord')
        s=s.replace('Departure(int arg0, int b','Departure(int arg0, void *b')
    for fn,proto in [('AddDeckCardToHand','int,void *'),('SendHandCardToGrave','int,void *,int'),
                     ('DestroyHandCard','int,int,void *,int'),('DiscardHandCard','int,int,int')]:
        f='Ov002_'+fn
        if f+'(' not in s: continue
        s=re.sub(r'(extern (?:int|void) '+f+r'\()[^;()]*\);',r'\g<1>'+proto+');',s)
        s=s.replace(f+'((void *)',f+'(')
        if fn=='SendHandCardToGrave':
            s=re.sub(r'(Ov002_SendHandCardToGrave\([^;\n]+, *)\(void \*\)',r'\1',s)
        if fn in ('AddDeckCardToHand','DestroyHandCard'):
            s=re.sub(r'('+f+r'\([^;\n]+, *)\(int\)(?=&|Ov002_GetChosenListCard|val\b|v\b)',r'\1',s)
    if p.stem in ('func_ov002_0226db7c','func_ov002_0226f4dc'):
        s=s.replace('0226db7c(void *arg0','0226db7c(int arg0')
        for fn in ('Ov002_CountInHand','func_ov002_0226daec'):
            s=s.replace(fn+'(void *a,',fn+'(int a,')
    if p.stem=='func_ov002_021d7c88':
        s=s.replace('void *self,','int self,').replace('extern int Ov002_GetCardWord','extern void *Ov002_GetCardWord')
    # All three callers pass a context even though the hit gate ignores it.
    s=s.replace('022a8694(int unused0)','022a8694(char *unused0)')
    if p.stem=='func_ov002_022bca80':
        s=s.replace('func_02037dc0(int modeArg, void *arg1, void *arg2)','func_02037dc0(int modeArg, int arg1, int arg2)')
    if p.stem=='func_ov002_021b87f8':
        s=s.replace('Card_HasGenre(void *arg0','Card_HasGenre(int arg0')
    if p.stem=='Ov002_CanActivateOrderToCharge':
        s=s.replace('OrderToCharge(int x)','OrderToCharge(void *x)')
    if p.stem=='func_ov002_022b5180':
        # Use the SDK header only in this unit. Other graphics APIs still
        # have conflicting declarations. The script handle needs a host owner.
        s=s.replace('<nitro/g3.h>', '"../../../libs/nitro/include/nitro/g3.h"')
    # Old style implicit declarations rejected in C11. Read the definition
    # rather than inferring the result (notably the chosen word pointer).
    if p.stem in required:
        fn=required[p.stem]
        provider=(root/(fn+'.c')).read_text()
        decl=re.findall(r'^int \*?'+fn+r'\([^;{]*?\)(?=\s*\{)',provider,re.M)
        if len(decl)!=1 or fn+'(' not in s: raise ValueError(fn)
        tag='struct Self02216f3c;\n' if 'struct Self02216f3c' in decl[0] else ''
        s=tag+'extern '+decl[0]+';\n'+s
    # Both downstream evaluators consume a player and a numeric flag.
    for fn in ('func_ov002_02285dd0','func_ov002_02297c80'):
        if fn+'(' in s:
            s=re.sub(r'(int '+fn+r'\()void \*(?:self|thing)?,\s*(?:void \*|int)(?:arg1| flag)?\)',r'\1int player,int flag)',s) if p.stem!=fn else s
            s=s.replace(fn+'((void *)a,',fn+'(a,')
    if p.stem=='func_ov002_02285dd0':
        s=s.replace('void *self','int self').replace('void *arg1','int arg1')
    if p.stem=='func_ov002_02297c80':
        s=s.replace('void *thing','int thing')
    # Slot bytes are addressed relative to a native owner, not the low
    # word of its address. The optional result is a full int or NULL.
    if p.stem=='Ov002_IsTargetStillThere':
        s=s.replace('unsigned base;', 'char *base;')
        s=s.replace('offset + (unsigned)data_ov002_022cf16c','data_ov002_022cf16c + offset')
    if 'Ov002_IsTargetStillThere(' in s:
        s=re.sub(r'(extern int Ov002_IsTargetStillThere\([^,;]+,\s*int \w+,\s*)int \w+\);',
                 r'\1int *out);',s)
    s=duel_card_tables.adapt(p,s)
    s=duel_display.adapt(p.stem.removeprefix('func_ov002_'),s)
    s=queue_abi.copy_view(affine_abi.adapt(s))
    s=duel_selection.adapt(p,s,targets)
    if before!=s:publish(p,s)
print('list argument declarations',len(converted))
# The caller passes an effect pointer. This tail call drops it on both ABIs.
p=root/'Ov002_CountFreeMonsterZonesFor.c'
s=p.read_text()
assert s.count('int unused_a, int b')==1
publish(p,s.replace('int unused_a, int b','void *unused_a, int b'))

# Immutable CARD_Genre records are mounted by the owner of CardData.
# Keep the ID lookup, record size and bit test from the original sources.
main=root.parent/'main'
read=(main/'Card_ReadGenres.c').read_text()
lookup=read[read.index('    off ='):read.index('    FS_InitFile')]
if 'Card_GetIndex(arg0) << 3' not in lookup:raise ValueError('genre layout')
has=(main/'Card_HasGenre.c').read_text()
has=has[has.index('int Card_HasGenre'):].replace('void *arg0','int arg0')
Path('build/duel_genre.c').write_text('''#include <stdlib.h>
#include <string.h>
extern unsigned short Card_GetIndex(int);
static const unsigned char *genre;
int duel_mount_genre(const void *data, size_t size) {
    genre = data && size == 1460*8 ? data : NULL;
    return genre!=NULL;
}
void Card_ReadGenres(int arg0,unsigned *out) {
    if(!genre || arg0<0 || arg0>=7040)abort();
    int off;
'''+lookup+'''    if((unsigned)off>=1460*8)abort();
    memcpy(out,genre+off,8);
}
'''+has)
