"""Keep complete EUR formatters and their callers. Widen tagged text arguments."""
from pathlib import Path
import re

root=Path('../src/overlay002')
out=Path('build/text-abi')
out.mkdir(parents=True,exist_ok=True)
names='cd88 cdb8 cde8 ce5c cf10 cfa0'.split()
for suffix in names:
    p=root/f'func_ov002_0229{suffix}.c'
    s=p.read_text().replace('#include <runtime/string.h>','#include <string.h>')
    s=re.sub(r'extern .*?func_(?:0202b7cc|ov002_0229\w+)\([^;]+;','',s)
    s=s.replace('unsigned int arg1','const char *arg1').replace('int x = arg1','const char *x = arg1')
    s=s.replace('char *dst, int arg1','char *dst, const char *arg1')
    s=s.replace('(unsigned int)(fmt + 2)','fmt + 2').replace('dst, (unsigned int)str','dst, str')
    s=re.sub(r'(?:\(unsigned int\))?(arg1|fmt|str) & 0xfffe0000',r'(uintptr_t)\1 \& ~(uintptr_t)0x1ffff',s,flags=re.I).replace('\\&','&')
    s=re.sub(r'func_0202b7cc\((?:\(int\))?(arg1|fmt|str)\)',r'func_0202b7cc((int)(uintptr_t)\1)',s)
    (out/p.name).write_text('#include "duel_text.h"\n'+s)
# Preserve the indexed lookup from the original card context, including its
# separate DLG index and base. Only the on-disk offset table uses 32-bit words.
s=Path('../src/main/func_0202b7cc.c').read_text()
s=s[s.index('char *func_0202b7cc(int idx) {'):]
s=s.replace('card_inner2_t *p = data_0219a93c.p0;', '''struct GameText *p = data_0219a93c;
    if (!p->table_10 || (unsigned)idx>=p->dialog_count) abort();''')
Path('build/dialog_lookup.c').write_text('#include "card_context.h"\n#include <stdlib.h>\n'+s)

for p in sorted(root.glob('*.c')):
    if 'func_0202b100(' not in p.read_text(): continue
    abi=Path('build/duel-abi')/p.name
    src=(abi if abi.is_file() else p).read_text()
    src=re.sub(r'extern int func_0202b100\([^;]+;','',src)
    src=re.sub(r'extern (?:int|void) func_ov002_0229(?:ce5c|cdb8|cd88|cf10|cfa0)\([^;]+;','',src)
    src=src.replace('int result = func_0202b100','const char *result = func_0202b100')
    if p.stem.endswith('022432b4'): src=src.replace('int val;','const char *val;')
    if p.stem.endswith('0221bfb0'):
        src=src.replace('int i,idx;','int i,idx; const char *card_name;').replace('idx=func_0202b100','card_name=func_0202b100').replace('self->side,(const char *)idx','self->side,card_name')
    src=re.sub(r'(func_ov002_0229(?:ce5c|cdb8)\([^,]+,\s*)\((?:int|unsigned int|u32)\)',r'\1',src)
    src=src.replace('022536e8(void *,int,int)','022536e8(int,int,int)')
    src=src.replace('02005188 *a0, int a1, int a2','02005188 *a0, const char *a1, void *a2').replace('(int)(base + 64)','base + 64')
    if p.stem.endswith('0221bfb0'):
        src=src.replace('int func_ov002_021b9b64','void *func_ov002_021b9b64')
        src=src.replace('021d7c1c(int a, int b,void *c)','021d7c1c(int, void *, int)')
        src=src.replace('idx=func_ov002_021b9b64','card=func_ov002_021b9b64').replace('021d7c1c(self->side,idx,0)','021d7c1c(self->side,card,0)')
    src=re.sub(r'extern (?:int|void) func_ov002_021ae(?:400|484|4a0)\([^;]+;', '',src)
    src=re.sub(r'(func_ov002_021ae(?:400|484|4a0)\([^;]*?)\(int\)',r'\1(intptr_t)',src)
    src=src.replace('021ae400(self->bit0, buf)','021ae400(self->bit0, (intptr_t)buf)').replace('(const char *)id, (const char *)func_0202b100','(const char *)(uintptr_t)id, func_0202b100')
    if p.stem.endswith('021ae4bc'):
        src=src.replace('0x31, 1, (int)buf','0x31, 1, (intptr_t)buf')
    (out/p.name).write_text('#define GX_TEXT_CALLER\n#include "duel_text.h"\n'+src)

# A card key passes through r0 unchanged before the first call.
p=root/'func_ov002_021b9b64.c'
s=p.read_text().replace('int func_ov002_021b947c(void)','unsigned func_ov002_021b947c(unsigned)')
s=s.replace('func_ov002_021b947c()','func_ov002_021b947c(unused0)')
s=s.replace('int func_ov002_021b9b64','void *func_ov002_021b9b64').replace('int func_ov002_021c93f0','void *func_ov002_021c93f0')
(out/p.name).write_text(s)
p=root/'func_ov002_021d7c1c.c'
s=p.read_text().replace('void *a, void *b, void *c','int a, void *b, int c')
(out/p.name).write_text(s)
