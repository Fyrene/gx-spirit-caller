"""Adapt native Point results for both callers of the pile coordinate service."""
from pathlib import Path
root=Path("../src/overlay002")
def once(s,a,b):
    if s.count(a)!=1:raise ValueError(a)
    return s.replace(a,b)
s=(root/'func_ov002_0229ec04.c').read_text()
s=once(s,'extern Vec func_ov002_0229ea40(int side, int kind);','extern void func_ov002_0229ea40(Vec *,int,int);')
s=once(s,'Vec func_ov002_0229ec04(Obj *obj, int unused1) {','void func_ov002_0229ec04(Vec *out, void *raw) {\n    Obj *obj=raw;')
s=once(s,'Vec pos = func_ov002_0229ea40(obj->side, obj->kind);','Vec pos; func_ov002_0229ea40(&pos,obj->side,obj->kind);')
s=once(s,'return pos;', '*out=pos;')
out=Path('build/pile-abi')
out.mkdir(exist_ok=True)
(out/'func_ov002_0229ec04.c').write_text(s)
s=once((root/'func_ov002_021ae89c.c').read_text(),'extern int func_ov002_0229ade0(int command, ...);','extern int func_ov002_0229ade0(int,int,int,int);')
Path('build/first-shuffle.c').write_text(s)
