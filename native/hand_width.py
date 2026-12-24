"""Shared scalar and hand card ABI repairs for whole duel units."""
import re

def adapt(p,s):
    # Stat keys are indices into the 53-word maximum table, never addresses.
    if 'func_ov002_021b0bdc(' in s:
        s=re.sub(r'(func_ov002_021b0bdc\()void \*(?:self)?,',r'\1int self,',s)
        s=s.replace('021b0bdc((void *)','021b0bdc(')
        if p.stem=='func_ov002_021b0bdc':
            s=s.replace('021b0b0c(void *self)','021b0b0c(int self)').replace('021b0b54(void *self','021b0b54(int self')
        if p.stem=='func_ov002_021aba60':
            s=s.replace('Ov002_AddPlayerEffect(void *,','Ov002_AddPlayerEffect(int,')
    if p.stem=='Ov002_DestroyHandCard':
        s=s.replace('void *self,','int self,').replace('int b, int c','void *b, int c')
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
    if p.stem in ('Ov002_DiscardHandCard','func_ov002_021d7a1c',
                  'func_ov002_021d7c40','Ov002_DiscardHandCardForHandLimit'):
        s=s.replace('void *arg0','int arg0').replace('extern int Ov002_GetCardWord','extern void *Ov002_GetCardWord')
        s=s.replace('Departure(int arg0, int b','Departure(int arg0, void *b')
    return s

def selection(p,s,converted=None):
    decl=r'extern int Ov002_CountListableCards\(void \*\w*,\s*int(?: \w+)?,\s*int(?: \w+)?\);'
    if re.search(decl,s):
        calls=re.findall(r'Ov002_CountListableCards\(([^,\n]+),',re.sub(r'/\*.*?\*/','',re.sub(decl,'',s),flags=re.S))
        # The four untyped "self" callers require a separate upstream proof.
        if calls and all(a.strip()!='self' for a in calls):
            s=re.sub(decl,'extern int Ov002_CountListableCards(int,int,int);',s)
            s=s.replace('Ov002_CountListableCards((void *)','Ov002_CountListableCards(')
            if converted is not None:converted.append(p.stem)
    if p.stem in ('func_ov002_0226db7c','func_ov002_0226f4dc'):
        s=s.replace('0226db7c(void *arg0','0226db7c(int arg0')
        for fn in ('Ov002_CountInHand','func_ov002_0226daec'):
            s=s.replace(fn+'(void *a,',fn+'(int a,')
    if p.stem=='Ov002_CountFreeMonsterZonesFor':
        if s.count('int unused_a, int b')!=1:raise ValueError(p)
        s=s.replace('int unused_a, int b','void *unused_a, int b')
    return s
