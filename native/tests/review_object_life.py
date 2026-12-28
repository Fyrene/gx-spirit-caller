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
if __name__=='__main__':
    check()
