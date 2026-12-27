"""Match the guarded switch domain against independent EUR pointer rows."""
import re
import sys
import struct
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay

base,data=overlay(Path(sys.argv[1]).read_bytes(),2)
rows=[struct.unpack_from('<II',data,0x022cad34-base+i*8) for i in range(391)]
assert all(a[0]<b[0] for a,b in zip(rows,rows[1:]))
for address in (0x02249090,0x0224a3d0,0x0224b49c,0x0224c69c,0x0224e8fc):
    unit=f'func_ov002_{address:08x}.c'
    original=Path('../src/overlay002',unit).read_text()
    native=Path('pc/lists',unit).read_text()
    cases={int(x,0) for x in re.findall(r'case (0x[0-9a-f]+):',original)}
    keys={k for k,p in rows if p==address}
    assert keys and keys==cases,(unit,keys,cases)
    guard='    default: abort(); /* outside the EUR dispatch domain */'
    assert native.count(guard)==1
    clean=native.replace(guard,'').replace('#include <stdlib.h>','').replace('    (void)unused2;','')
    assert [s for s in clean.splitlines() if s.strip()]==[s for s in original.splitlines() if s.strip()]
    print(unit,len(keys),'keys')
assert rows[-1]==(65535,0x02253390)
