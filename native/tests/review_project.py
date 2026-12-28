"""EUR word projections for PcMenu and duel selection. Offline comparisons only."""
import re
import review_providers

MENU = {
    'struct S022abf88': 'char_pad0[4];intf4;char_pad1[0x60];int*f68;char_pad2[4];int*f70;',
    'struct S2b07': 'char_pad4[4];intf4;char_pad8[0x60];int*f68;',
    'state_ov002_022ac028_t': 'char_pad[0x68];int*f_68;'
}
WORD = 'data_ov002_022d016c'
ROOT = 'data_ov002_022cf16c'


def compact(s):
    return re.sub(r'\s+', '', s)


def rewrite(name,body,legacy,src,contracts,layout):
    for typ,fields in MENU.items():
        var = 'p' if typ.endswith('_t') else 'self'
        declaration = ('typedefstruct{'+fields+'}'+typ+';' if var=='p'
                       else compact(typ)+'{'+fields+'};')
        signature = name+'('+compact(typ)+'*'+var+',intidx)'
        if (declaration in compact(legacy) and signature in compact(legacy)
                and name+'(PcMenu*'+var+',intidx)' in compact(src)):
            for before,after in [('f4','mode'),('f68','entries'),('f70','ids'),('f_68','entries')]:
                if before+';' in fields:
                    body = re.sub(r'\b'+var+'->'+before+r'\b',var+'->'+after,body)
            return body,'project-menu'
    if WORD not in body:
        return body,'original'
    flat = compact(legacy)
    for decl,a,b in [('externstruct{charpad[0xd70];inta;intpad2;intb;}','a','b'),
                     ('structResult{charpad[0xd70];void*slot;intpad2;intindex;};externstructStatedata_ov002_022ce288;externintdata_ov002_022cd744[];externstructResult',
                      'slot','index')]:
        if decl+WORD+';' not in flat or '#include "request/request.h"' not in src:
            continue
        # The first argument is a player bit used for the hand lookup.
        call = 'func_ov002_021d7c40('+WORD+'.'+a+', '+WORD+'.'+b+')'
        if body.count(call)!=1 or body.count(WORD)!=2:
            continue
        new = body.replace(call,'func_ov002_021d7c40('+ROOT+'.selectedPlayer, '+ROOT+'.selectedIndex)')
        if a=='slot' and 'unsignedshortbit:1;' in flat:
            new = new.replace('func_ov002_021d7c40((void *)self->bit, index)',
                              'func_ov002_021d7c40(self->bit, index)')
        new,variant = review_providers.rewrite(new,*contracts)
        if 'pc_request_reference(func_ov002_022107b4)' in new:
            return new,'project-selected+'+variant
    if ('structData16c{charpad[0xcec];void*obj;};' in flat and 'externstructData16c'+WORD+';' in flat
            and body.count(WORD)==1 and body.count('obj')==5 and
            all('externintfunc_ov002_'+f+'(intobj' in compact(src)
                for f in ('022974bc','02297d68','0229979c'))):
        marker = 'void *obj = '+WORD+'.obj;'
        if marker in body:
            # Both deliberate transitions enter the immediately next case.
            new = body.replace(marker,'int obj = '+ROOT+'.turnPlayer;')
            for n in (1,2):
                suffix = 'data_ov002_022cd524.step++;'
                label = '\n    case '+str(n)+':'
                explicit = suffix+'\n        /* fall through */'+label
                if explicit not in src or new.count(suffix+label)!=1:
                    return body,'original'
                new = new.replace(suffix+label,explicit)
            return new,'project-turn'
    state = 'data_ov002_022cd524'
    if ('extern int '+state+';' in legacy and 'extern int '+state+'[];' in src and
            body.count(state)==1 and state+' = a;' in body):
        new,n = layout(legacy,body,src)
        if n and ROOT+'.dialogResult' in new:
            return new.replace(state+' = a;',state+'[0] = a;'),'project-first'
    return body,'original'


if __name__ == '__main__':
    import csv
    from pathlib import Path
    from review_objects import layout_pass
    rows = {r['name']:r for r in csv.DictReader(open('../docs/batches/eur-review.tsv'),delimiter='\t')}
    refs = ({('7','func_ov002_022107b4')},{})
    for key,field in [('022abf88','0x60'),('022abfc0','0x60'),('022abff4','0x60'),
                      ('022ac028','0x68'),('021fb488','0xd70'),('021f8d10','0xd70'),
                      ('02299a98','0xcec'),('022806a4','0xd44')]:
        name = 'func_ov002_'+key
        row = rows[name]
        eur,src = [Path('..',row[k]).read_text() for k in ('eur','native')]
        def rule(text,contracts=refs):
            body = text[text.index('{',text.index('\nint '+name+'(')):]
            return rewrite(name,body,text,src,contracts,layout_pass)[1]
        assert rule(eur)!='original', name
        assert rule(eur.replace(field,'0x138'))=='original', name
        if key.startswith('021'):
            assert rule(eur,(set(),{}))=='original'
    print('8 offset and 2 missing filter controls OK')
