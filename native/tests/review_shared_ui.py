"""Prove the two EUR UI implementations are duplicates before reusing a provider."""
from pathlib import Path
import re
from review_inventory import token, exports

def normalized(text):
    return [t.replace('Ov010_','Ov015_') if t.startswith('Ov010_') else t
            for t in token.findall(text) if not t.startswith(('//','/*'))]

def to_cursor(text):
    return normalized(text[text.index('typedef ScrollBarArea'):text.index('} Cursor;')+9])

def pairs():
    left,right=[Path('../include/game/ov0'+i+'_core.h').read_text() for i in ('10','15')]
    assert to_cursor(left.replace('extern RangeScrollBar gOv010_ScrollBar;', 'extern RangeScrollBar gOv015_ScrollBar;'))==to_cursor(right)
    assert '#include "game/ov015_core.h"' in Path('pc/academy/lessons/game/ov010_core.h').read_text()
    deps={}
    for file in sorted(Path('../src/overlay010').glob('Ov010_*.c')):
        key=file.stem.replace('Ov010_','Ov015_')
        other=Path('../src/overlay015',key+'.c')
        if not other.is_file():
            continue
        a,b=[f.read_text() for f in (file,other)]
        if (not a.startswith('#include "game/ov010_core.h"') or
            normalized(a.replace('"game/ov010_core.h"','"game/ov015_core.h"'))!=normalized(b)):
            continue
        # Identical typed EUR bodies and call graphs. Reject any global
        # with overlay-specific storage or an unresolved descendant.
        names=set(normalized(b))
        if any(s.startswith('gOv015_') for s in names):
            continue
        deps[key]={s for s in names if s.startswith('Ov015_') and s!=key}
    return deps

def approved(flags,targets):
    deps=pairs()
    libs=[exports(Path('build/direct',target,'libgxpc.a')) for target in targets]
    for key in list(deps):
        path='../src/overlay015/'+key+'.c'
        if key in ('Ov015_AddButtonSprite','Ov015_AddScrollBarSprite'):
            path='pc/list/'+key+'.c'
        if not all(lib[key]==1 for lib in libs) or not all((t,path) in flags for t in targets):
            del deps[key]
    ready=set()
    while True:
        new={key for key,children in deps.items() if children<=ready}
        if new==ready:
            return ready
        ready=new

def rewrite(body,approved):
    seq=list(token.finditer(body))
    edits=[]
    for i,m in enumerate(seq):
        if not m[0].startswith('Ov010_'):
            continue
        new=m[0].replace('Ov010_','Ov015_',1)
        if new not in approved:
            continue
        if seq[i+1][0]!='(' or seq[i-1][0] in ('->','.'):
            return body,'original'
        edits.append((m.start(),m.end(),new))
    for lo,hi,value in reversed(edits):
        body=body[:lo]+value+body[hi:]
    return body,'shared-ui' if edits else 'original'

def sprite(body):
    for owner in ('button','bar'):
        cell=owner+'->cells[cell]'
        old='NNS_G2dMakeCellToOams(*out, (u16)*room, '+cell+', 0, position, 0, 0)'
        if body.count(old)==1 and body.count('NNS_G2dMakeCellToOams')==1:
            return body.replace(old,'pc_cell_oams(*out, *room, '+cell+
                                ', position[0], position[1])'),'nonaffine-cell'
    return body,'original'
