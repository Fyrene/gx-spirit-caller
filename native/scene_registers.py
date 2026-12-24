"""Map documented register lvalues inside the supported host IO range."""
from pathlib import Path
import re
root=Path('../include/game')
registers={}
for header in ('scene2d','ov000_core','ov013_core'):
    for name,body in re.findall(r'^#define (REG_\w+) (.*0x0400[0-9a-fA-F]{4}.*)$',(root/(header+'.h')).read_text(),re.M):
        def location(match):
            off=int(match[0],16)-0x4000000
            if off<0 or off+4>0x2000: raise ValueError(name)
            return f'(host_io+{off})'
        line=re.sub(r'0x0400[0-9a-fA-F]{4}',location,body)
        if registers.setdefault(name,line)!=line: raise ValueError(name)
with open('build/scene_regs.h','w') as f:
    print('extern unsigned char host_io[0x2000];',file=f)
    for key,value in registers.items():
        print(f'#undef {key}\n#define {key} {value}',file=f)
