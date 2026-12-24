"""Keep the full original command body. The caller ABI is four 32-bit scalars."""
from pathlib import Path
import re
src=Path('../src/overlay002')
name='func_ov002_0229ade0'
if not re.search(r'extern int\s+'+name+r'\(int cmd, int a, int b, int c\);',(src/'ov002_core.h').read_text()):
    raise ValueError('review command ABI')
body=(src/(name+'.c')).read_text()
entry='int '+name+'(int command, Args args) {'
if body.count(entry)!=1: raise ValueError('review dispatcher')
body=body.replace(entry,'int '+name+'''(int command, int x0, int x1, int x2) {
 _Static_assert(sizeof(Args)==12 && sizeof(int)==4,"command words");
 Args args={{x0,x1,x2}};''')
out=Path('build/screen-abi')
out.mkdir(exist_ok=True)
(out/(name+'.c')).write_text(body)
# Only the isolated test requires constant propagation across TUs.
Path('build/screen-inline.c').write_text(body.replace('int '+name+'(', '__attribute__((always_inline)) int '+name+'('))
busy=(src/'Ov002_IsScreenCommandBusy.c').read_text()
Path('build/busy-inline.c').write_text(busy.replace('int Ov002_IsScreenCommandBusy(', '__attribute__((always_inline)) int Ov002_IsScreenCommandBusy('))
