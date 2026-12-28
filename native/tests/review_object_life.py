"""Constrain the whole animation loop to its three representation changes."""
from pathlib import Path
from review_inventory import token

def loop(path):
    body=Path(path).read_text().split('void Object3d_Update(void)')
    assert len(body)==2
    return [t for t in token.findall(body[1]) if not t.startswith(('//','/*'))]

def check():
    eur=loop('../src/main/Object3d_Update.c')
    pc=loop('pc/object_update.c')
    assert eur.count('Obj')==1 and eur.count('disabled')==2
    candidate=[{'Obj':'Context','disabled':'active'}.get(t,t) for t in eur]
    # The RHS is unsigned int. The explicit conversion already occurs in EUR.
    expr=token.findall('e->values[j].index >= groups[i]->anims[j]->count')
    i,=[k for k in range(len(candidate)) if candidate[k:k+len(expr)]==expr]
    candidate[i:i]=['(','unsigned',')']
    for path in ('../src/main/Object3d_Update.c','pc/object_tracks.h'):
        s=token.findall(Path(path).read_text())
        end=s.index('Anim')
        start=len(s[:end])-1-s[:end][::-1].index('{')
        assert s[start:start+5]==['{','unsigned','int','count',';']
    assert pc==candidate
    print(len(eur),'EUR update tokens checked including all five track families')
def draw():
    def body(path):
        text=Path(path).read_text().split('void Object3d_Draw(void)')[1]
        return [t for t in token.findall(text) if not t.startswith(('//','/*'))]
    words=body('../src/main/Object3d_Draw.c')
    def rewrite(old,new,n=1):
        a,b=token.findall(old),token.findall(new)
        at=[i for i in range(len(words)) if words[i:i+len(a)]==a]
        assert len(at)==n,(old,at)
        for i in reversed(at):
            words[i:i+len(a)]=b
    rewrite('int group,i;', 'unsigned group; int i;')
    rewrite('Obj *o;', 'Context *o;')
    rewrite('*(volatile int *)0x04000440=3; *(volatile int *)0x04000454=0; *(volatile int *)0x04000440=2;',
            'camera_identity(3); camera_select(2);')
    for old,new,n in [('enabled','fa8',1),('callback','fb0',2),('a','view',1),('b','normal',1)]:
        rewrite('cam->'+old,'cam->'+new,n)
    # Convert active before renaming the distinct hidden bit.
    for old,new in [('active','live'),('enabled','on'),('hidden','active'),('parent->hidden','parent->active'),
                    ('group','f7c.mode'),('special','f7c.b25'),('order','material.b12'),
                    ('model','f80'),('flag','simpleflags.on'),('callback','draw')]:
        rewrite('o->'+old,'o->'+new)
    for axis in 'xyz':
        rewrite('o->t'+axis,'o->'+axis,2)
    assert words==body('pc/object_draw.c')
    print('EUR draw traversal matched including both rotation orders')

def poses():
    # The animated routine reads tx through a second name in the EUR BSS.
    import re
    symbols=Path('../config/eur/arm9/symbols.txt').read_text()
    def address(name):
        addr,=re.findall('^'+name+r' kind:bss addr:(0x[0-9a-f]+)',symbols,re.M)
        return int(addr,16)
    assert address('gObject3dState')+0xd4==address('data_02186b60')+0x5c
    def visitor(suffix):
        name='func_0200'+suffix
        text=Path('../src/main',name+'.c').read_text()
        return text[text.index('void '+name+'('):]
    animated=visitor('cb50')
    assert animated.count('func_0200bd90(')==1
    animated=animated.replace('func_0200cb50','func_0200c874').replace(' Anim *an;','')
    animated=animated.replace(' an=&data_02186b60;','').replace(
        ' func_0200bd90(obj,idx,(obj->f84<<10)>>16,an);','')
    animated=animated.replace('gObject3dState.f','an->tx').replace('an->','n->')
    assert token.findall(animated)==token.findall(visitor('c874'))
    print('EUR animated and static traversals match after pose sampling')

if __name__=='__main__':
    check()
    draw()
    poses()
