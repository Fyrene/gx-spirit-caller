"""Run from native with WINCC."""
from pathlib import Path
import os, shlex, subprocess as sp, tempfile

def body(path, name):
    s=Path(path).read_text()
    i=s.index('int '+name+'(')
    return s[i:s.index('\n}',i)+2]+'\n'

def pair(source, flags):
    with tempfile.TemporaryDirectory() as tmp:
        test=Path(tmp)/'pair.c'
        test.write_text(source)
        for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
            cc=shlex.split(compiler)+flags+'-DGX_DIRECT -std=c11 -O2 -Wall -Wextra -Werror -fno-strict-aliasing -I. -Ipc -I../include -I../libs/nitro/include'.split()
            for unit in units: sp.run(cc+["-c","pc/"+unit+".c","-o",Path(tmp)/"unit.o"],check=True)
            exe=Path(tmp)/(target+'.exe')
            sp.run(cc+[test,f'build/direct/{target}/libgxpc.a','-lm','-o',exe],check=True)
            win=target=='win64'
            sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+rom],cwd='build/solo',check=True)

import sys
rom=str(Path(sys.argv[1]).resolve())
units=['deck/Ov006_MoveSelectedCard']
name='Ov006_MoveSelectedCard'
ref=body('../src/overlay006/'+name+'.c',name).replace(name,'eur_move').replace('int limit;', 'int limit=-1;')
sys.path.insert(0,str(Path.cwd()))
from overlay_data import overlay
import struct
base,data=overlay(Path(rom).read_bytes(),6)
# GetShownAmount selects the shown or copy base, adds index*4 and reads byte 2.
assert struct.unpack_from('<36I',data,0x21b6dac-base)==(
    0xe3510004,0x908ff101,0xea00001d,0xea000003,0xea000005,0xea00000a,
    0xea00000e,0xea000013,0xe2800f66,0xe2800b26,0xea000015,0xe3530000,
    0x12800f56,0x12800b2d,0x02800fd6,0x02800a0b,0xea00000f,0xe3530000,
    0x12800fd6,0x02800f56,0xe2800b2e,0xea00000a,0xe3530000,0x12800f56,
    0x12800903,0x02800fd6,0x02800b2f,0xea000004,0xe3530000,0x12800f56,
    0x12800b31,0x02800058,0x02800b31,0xe0800102,0xe5d00002,0xe12fff1e)
pc=Path('pc/deck/'+name+'.c').read_text().replace(name,'pc_move')
inp=Path('../src/overlay006/Ov006_UpdateListInput.c').read_text()
start=inp.index('} else if (touched.kind == TOUCH_COPY)')
drag=inp[inp.index('page->dragFrom',start):inp.index(';',inp.index('page->dragFrom',start))+1]
start=inp.index('} else if (dropped.kind == TOUCH_LIST)')
drop=inp[inp.index('page->request.kind',start):inp.index('}',start+1)].strip()
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* EUR */',ref).replace('/* MOVES */',pc).replace('/* DRAG */',drag).replace('/* DROP */',drop),['-Ipc/deck'])
