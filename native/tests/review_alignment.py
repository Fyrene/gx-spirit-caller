"""Check explicit alignment of fixed large arrays in assembly-owned BSS."""
from pathlib import Path
import math
import re
import subprocess as sp
from review_objects import EXCLUDED

def verify(root):
    symbols = {}
    for family in ('duel','board','scene'):
        obj = root/(family+'_storage.o')
        header = sp.check_output(['objdump','-h',obj],text=True)
        match = re.search(r'^\s*\d+ \.bss .*?2\*\*(\d+)',header,re.M)
        if not match:
            raise ValueError(obj)
        alignment = 1 << int(match[1])
        table = sp.check_output(['nm','-g',obj],text=True)
        for offset, name in re.findall(r'^([0-9a-f]+) B (\w+)$',table,re.M):
            if name in symbols:
                raise ValueError(name)
            symbols[name] = math.gcd(int(offset,16),alignment)
    checked = set()
    for path in Path('pc').rglob('*'):
        if path.suffix not in ('.h','.c') or path.name in EXCLUDED:
            continue
        for line in path.read_text().splitlines():
            if 'extern ' not in line:
                continue
            for name in re.findall(r'\b(\w+)\s*\[\s*[1-9]\d*\s*\]',line):
                if symbols.get(name,16)>=16:
                    continue
                if name in ('data_ov002_022cdc74','data_ov002_022cdc76') and name+'[2]' in line and 'u8 ' in line:
                    continue
                if '_Alignas('+str(symbols[name])+')' not in line:
                    raise ValueError((path,name,symbols[name]))
                checked.add(name)
    if not {'data_ov002_022cdc88','data_ov002_022ce088','data_ov002_022ce93c',
            'gOv002_SavedBattleSlots','data_ov002_022d0fe4'} <= checked:
        raise ValueError(checked)
    print(root, len(symbols), 'BSS symbols,',len(checked),'fixed interior arrays')

for target in ('host','win64'):
    verify(Path('build/direct',target))
