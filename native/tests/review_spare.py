"""Audit only: EUR calls passing a spare second register to a one-input leaf."""
from pathlib import Path
import re
from review_inventory import definitions, exports

def leaf(old,body,new):
    return (old and new and len(new)==1 and old[0][0].endswith('*') and new[0][0].endswith('*')
            and (len(old)==1 or (old[1:]==[('int','unused1')] and
                                  not re.search(r'\bunused1\b',body))))

def registry(flags,targets,span,parameters):
    files={}
    for addr in ('021f49d0','022205f8','022117e0','0221074c','022287c4','02223d48'):
        fn='func_ov002_'+addr
        eur='../src/overlay002/'+fn+'.c'
        unit='pc/links/trigger_actions.c' if addr=='021f49d0' else 'pc/resolve/'+fn+'.c'
        native=unit
        if addr=='02223d48':
            assert Path(unit).read_text().splitlines()[0]=='#include "../../'+eur+'"'
            native=eur
        files[fn]=eur,native,unit
    loc=definitions({p for pair in files.values() for p in pair[:2]},set(files))
    for target in targets:
        lib=exports(Path('build/direct',target,'libgxpc.a'))
        for fn,(_,_,unit) in files.items():
            assert lib[fn]==1 and (target,unit) in flags
    for fn,(eur,native,_) in files.items():
        old,new=Path(eur).read_text(),Path(native).read_text()
        a,b=span(old,loc[eur,fn]),span(new,loc[native,fn])
        assert leaf(parameters(fn,old,a),old[slice(*a)],parameters(fn,new,b)),fn
    return set(files)

def rewrite(body,old,new,leaves):
    skip=body,'original'
    if (not old or not new or len(old)!=2 or new not in (old,old[:1]) or
            not old[0][0].endswith('*') or old[1][0] not in ('void *','int')):
        return skip
    owner,spare=old[0][1],old[1][1]
    # Do not eliminate a volatile read, increment, local shadow or expression.
    if re.search(r'[\w*]\s+'+spare+r'\b|[&*]\s*'+spare+r'\b',body):
        return skip
    result=body
    for fn in sorted(leaves):
        pat=(r'(\b'+fn+r'\(\s*(?:\(struct \w+ \*\))?'+owner+r')\s*,\s*'+spare+r'\s*\)')
        result=re.sub(pat,r'\1)',result)
    if result==body or (len(new)==1 and re.search(r'\b'+spare+r'\b',result)):
        return skip
    return result,'spare-register'

if __name__=='__main__':
    one=[('void *','self')]
    two=one+[('int','arg')]
    assert leaf(one,'{}',one)
    assert leaf(one+[('int','unused1')],'{}',one)
    for bad in ['return unused1;', 'f(unused1);', '(void)&unused1;']:
        assert not leaf(one+[('int','unused1')],bad,one)
    assert not leaf(two,'{}',two)
    assert not leaf([('int','self')],'{}',one)
    for case in ['f(self,arg)','f((struct S *)self, arg)']:
        assert rewrite(case,two,one,{'f'})[1]=='spare-register'
    assert rewrite('f(self,arg); g(self,arg);',two,two,{'f'})[0]=='f(self); g(self,arg);'
    for bad in ['f(self,arg++)','f(self,++arg)','g(self,arg)','f(self,arg+1)',
                'f(self,arg); g(self,arg);','f(self,&arg)','f(self->q,arg)',
                'int arg; f(self,arg);','f(self,arg); return arg;']:
        assert rewrite(bad,two,one,{'f'})==(bad,'original')
    print('5 positive, 14 negative provider/caller cases')
