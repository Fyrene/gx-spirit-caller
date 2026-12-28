"""Successful slot domain only. Never conflate a header with the returned slot."""
from review_script_ports import rewrite as resolve, registry

SLOTS = {
    'PC_SHOP_CARD':'gOv008_InfoPointer->picture',
    'PC_SHOP_PACK':'gOv008_InfoPointer->picture',
    'PC_SHOP_BACKGROUND':'gOv008_InfoPointer->background',
    'PC_CREDIT_ROLL':'roll->script'
}


def rewrite(module,body,roots):
    if module not in ('overlay008','overlay021') or body.count('Script_Open(')!=1:
        return body,'original'
    new,rule=resolve(module,body,roots)
    for key,slot in SLOTS.items():
        credits=key=='PC_CREDIT_ROLL'
        if credits!=(module=='overlay021'):
            continue
        opening=slot+' = Script_Open(duel_script_header('+key+'));'
        start='Script_Start('+slot+')'
        if opening not in new or new.split(opening)[1].lstrip().find(start+';')!=0:
            continue
        if new.count('Script_Start(')!=1:
            continue
        guard='!'+slot+' || ' if credits else ''
        new=new.replace(start+';', 'if ('+guard+'!'+start+') abort();')
        if credits:
            obj='Script_FindObject(roll->script, OBJECT_BACKGROUND, 0)'
            new=new.replace('ScriptObject_SetValue((void *)'+obj+',','ScriptObject_SetValue('+obj+',')
        return new,'started-'+rule
    return body,'original'


if __name__=='__main__':
    roots=registry()
    for key,slot in SLOTS.items():
        module='overlay021' if key=='PC_CREDIT_ROLL' else 'overlay008'
        [label]=[n for n,k in roots.items() if k==key]
        opening=slot+' = Script_Open('+label+');'
        call='Script_Start('+slot+');'
        assert rewrite(module,opening+call,roots)[1]!='original'
        for bad in [opening+'close();'+call,opening+call+call,opening+'Script_Start('+label+');',
                    opening.replace(label,'data_00000000')+call]:
            assert rewrite(module,bad,roots)[1]=='original'
    print('16 script start negatives OK')
