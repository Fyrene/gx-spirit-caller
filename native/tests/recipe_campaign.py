"""Exercise the EUR recipe commands through the original deck editor."""
from pathlib import Path
import os
import struct
import sys

from deck_campaign import edit
from opening_campaign import play

SLOT = 0x10000
SIZE = 8 + 0x124


def buttons(case):
    # Enter via Continue, room, disk and deck editor. For the initial
    # recipe add the purchased card without changing the campaign deck.
    saving = case == 'save'
    keys = {t:k for t,k in edit().items() if t < (1320 if saving else 950)}
    base = 1380 if saving else 950
    keys.update({base:1024,base+30:1})
    column = {'save':0, 'load':1, 'cancel':3, 'delete':3}[case]
    for i in range(column):
        keys[base+130+i*20] = 16
    keys.update({base+230:1,base+360:1,base+480:2 if case=='cancel' else 1})
    return keys,base+720


def replay(rom, source, root, targets):
    root.mkdir()
    os.environ['GX_TEST_DECK'] = '1'
    original = source.read_bytes()
    for case in ('save','load','cancel','delete'):
        keys,n = buttons(case)
        out = root/case
        out.mkdir()
        (out/'input').write_text(''.join(f'{keys.get(t,0)}\n' for t in range(n)))
        for target in targets:
            other = 'win' if target == 'host' else 'host'
            if other not in targets:
                other = target
            src = source if case=='save' else root/'save'/(other+'.bin')
            before = src.read_bytes()
            play(rom,out,target,keys,n,src)
            after = (out/(target+'.bin')).read_bytes()
            if before != src.read_bytes() or before[:SLOT]!=after[:SLOT] or before[SLOT+SIZE:]!=after[SLOT+SIZE:]:
                raise ValueError((target,case,'unrelated save region'))
            lines = (out/(target+'.log')).read_text().splitlines()
            requests = [int(s.split()[10]) for s in lines if s.startswith('recipe ')]
            commands = [k for k in requests if k in (1,2,3)]
            if commands != {'save':[1], 'load':[2], 'cancel':[], 'delete':[3]}[case]:
                raise ValueError((case,'request',commands))
            if case == 'save':
                if struct.unpack_from('<I',after,SLOT)[0] != 0x59475243:
                    raise ValueError('recipe header')
                if struct.unpack_from('<3I',after,SLOT+36) != (41,0,0) or 4828 not in struct.unpack_from('<41H',after,SLOT+48):
                    raise ValueError('missing purchased card')
            if case == 'load':
                last = [s.split() for s in lines if s.startswith('deck ')][-1]
                if int(last[2]) != 4 or int(last[13]) >> 16 != 41:
                    raise ValueError('did not restore 41 cards to the editor')
            if case in ('cancel','load') and after != before:
                raise ValueError('unexpected recipe write')
            if case == 'delete' and after != before[:SLOT]+bytes(4)+before[SLOT+4:]:
                raise ValueError('wrong erase range')
            print(target,case,'checked',flush=True)
    if source.read_bytes()!=original:
        raise ValueError('source changed')


if __name__ == '__main__':
    rom, source, root = (Path(v).resolve() for v in sys.argv[1:4])
    replay(rom,source,root,('host','win'))
    for case in ('save','load','cancel','delete'):
        out = root/case
        expected = (out/'host.bin').read_bytes()
        if expected != (out/'win.bin').read_bytes():
            raise ValueError((case,'target difference'))
        if len(sys.argv) == 5:
            reference = Path(sys.argv[4])/case
            if (reference/'input').read_bytes() != (out/'input').read_bytes():
                raise ValueError((case,'different reference controls'))
            if expected != (reference/'eur/device.bin').read_bytes():
                raise ValueError((case,'EUR difference'))
            print(case,'EUR bytes exact')
