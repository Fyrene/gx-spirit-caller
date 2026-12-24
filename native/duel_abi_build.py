"""Adapt complete translation units in build/, keeping the raw audit separate."""
import re
from pathlib import Path
root=Path("../src/overlay002")
out=Path("build/duel-abi")
out.mkdir(exist_ok=True,parents=True)

def replace(src,a,b):
    assert src.count(a)==1,a
    return src.replace(a,b)

# In the EUR build these lists pass a card address through r1.
for suffix in ("021ba1a0","021ba1e8"):
    p=root/f"func_ov002_{suffix}.c"
    src=replace(p.read_text(),"int *slot, int arg1","Ov002CardWord *slot, const Ov002CardWord *arg1")
    src=replace(src,"int arg0, int arg1","int arg0, const Ov002CardWord *arg1")
    src=replace(src,"((int *)(data_ov002_022cf16c","((Ov002CardWord *)(data_ov002_022cf16c")
    src=replace(src,"extern char data_ov002_022cf16c[];",'#include "game/ov002_duel.h"')
    src=replace(src,"(data_ov002_022cf16c +","((char *)&data_ov002_022cf16c +")
    (out/p.name).write_text(src)

# DS callers pass three words in registers. Win64 passes the 12-byte Args by
# reference. Give both sides one signature, preserving the text payload of 49.
name="func_ov002_0229ade0"
decl=r"extern\s+(?:void|int)\s+"+name+r"\s*\([^;]*?\);"
signature="int "+name+"(int command, int word0, intptr_t word1, int word2)"
written=set()
for p in [root/"ov002_core.h",*sorted(root.glob("*.c"))]:
    src=p.read_text()
    # In 021ce59c two declarators share one statement. Preserve the second.
    src=src.replace('int d), func_ov002_0229c7f8(int arg);','int d); extern int func_ov002_0229c7f8(int arg);')
    if p.stem.endswith('0227352c'):
        # EUR 0227361c loads r3 from +d60. The strh at 02273624 and
        # the loads into r1/r2 leave it intact until the bl at 02273634.
        src=replace(src,'data_ov002_022d016c.a,data_ov002_022d016c.b);',
                    'data_ov002_022d016c.a,data_ov002_022d016c.b,data_ov002_022d016c.result);')
        src=src.replace("leaves the dispatcher's fourth argument unspecified","forwards the selection result in r3")
    if name not in src: continue
    if p.stem==name:
        src=replace(src,"int "+name+"(int command, Args args) {",
                    signature+" {\n Args args={{word0,(int)word1,word2}};")
        src=replace(src,"0229f9a4(struct TextState *,int,int,int)","0229f9a4(struct TextState *,int,intptr_t,int)")
        src=replace(src,"022d11bc,a,b,c);","022d11bc,a,word1,c);")
        src=replace(src,"case 49: { int a=(int)args.values[0],b=(int)args.values[1],c=",
                    "case 49: { int a=(int)args.values[0],c=")
    else:
        src=re.sub(decl,"",src)
        if p.suffix==".c" and not re.search(name+r"\s*\(",re.sub(r"/\*.*?\*/|//[^\n]*","",src,flags=re.S)): continue
        src=src.replace("0x31, 0, (int)bufB","0x31, 0, (intptr_t)bufB").replace("0x31, 1, (int)buf","0x31, 1, (intptr_t)buf")
        if p.stem in ("func_ov002_021ae400","func_ov002_021ae484","func_ov002_021ae4a0"):
            src=replace(src,p.stem+("(int a, int b" if p.stem.endswith("400") else "(int x"),
                        p.stem+("(int a, intptr_t b" if p.stem.endswith("400") else "(intptr_t x"))
    src=re.sub(r"extern void func_ov002_021ae400\(int(?: a)?,\s*int(?: b)?\);",
               "extern void func_ov002_021ae400(int, intptr_t);",src)
    src=re.sub(r"extern int func_ov002_021ae484\(int(?: x)?\);",
               "extern int func_ov002_021ae484(intptr_t);",src)
    src=re.sub(r"(func_ov002_021ae400\([^;]*?,\s*)\(int\)(?=message|buf|text)",r"\1(intptr_t)",src)
    if p.stem=="func_ov002_021d01e0":
        src=replace(src,"021ba1e8(int arg0,int arg1)","021ba1e8(int,const Ov002CardWord *)")
        src=replace(src,"021ba1e8(player,(int)&slot)","021ba1e8(player,(const Ov002CardWord *)&slot)")
    if p.stem=="func_ov002_021d0e18":
        src=replace(src,"021ba1a0(int arg0, int arg1)","021ba1a0(int, const void *)")
        src=replace(src,"021ba11c(int arg0, int arg1)","021ba11c(int, const int *)")
        src=src.replace("(flag, (int)&local)","(flag, &local)")
    written.add(p.name)
    (out/p.name).write_text("#include <stdint.h>\n"+signature+";\n"+src)
assert len(written)==132


# The statistic key goes to 021b0b0c/021b0b54 as an index, never an address.
# All seven callers ignore the result, and the setter has a void return type.
# The two AI wrappers pass scalar player IDs through to 0228387c/02297158.
for p in sorted(root.glob('*.c')):
    path=out/p.name
    src=(path if p.name in written else p).read_text()
    if not re.search('func_ov002_(021b0bdc|02285dd0|02297c80)\\(',src): continue
    for suffix,sig in [('021b0bdc','void func_ov002_021b0bdc(int,int);'),
                       ('02285dd0','int func_ov002_02285dd0(int,int);'),
                       ('02297c80','int func_ov002_02297c80(int,int);')]:
        fn='func_ov002_'+suffix
        src=re.sub('extern int '+fn+r'\([^;]+;','extern '+sig,src)
        src=src.replace(fn+'((void *)',fn+'(')
    if p.stem.endswith('021b0bdc'):
        src=src.replace('void *self','int self').replace('int func_ov002_021b0b54','void func_ov002_021b0b54')
        src=src.replace('int func_ov002_021b0bdc','void func_ov002_021b0bdc').replace('return n;', 'return;')
        src=src.replace('return func_ov002_021b0b54','func_ov002_021b0b54')
    if p.stem.endswith('02285dd0'):
        src=src.replace('void *self, void *arg1','int self, int arg1')
        src=src.replace('int func_ov002_0228387c(int self, int arg1)','void func_ov002_0228387c(int self)')
        src=src.replace('0228387c(self, arg1)','0228387c(self)')
    if p.stem.endswith('02297c80'):
        src=src.replace('void *thing','int thing')
    src=src.replace("021e276c(void *,int,int,int)","021e276c(int,int,int,int)")
    path.write_text(src)
