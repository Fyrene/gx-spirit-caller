"""Cross-check post-duel traces directly against private EUR NitroFS data."""
from pathlib import Path
import struct
import sys

sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay
from prepare import read_file


def expected(rom):
    files=set(read_file(rom,'BSC',listing=True))
    _,data=overlay(rom,0)
    for i in range(94):
        row=struct.unpack_from('<16H',data,0xb35c+i*32)
        for mode in ('WIN','LOSE','DRAW'):
            yield '-'
            for chapter in row:
                if not chapter:
                    break
                path=f'U{i+1:02d}_S{chapter:04d}_{mode}.bysc'
                yield path if path in files else '-'
    for person in (1,47):
        for met in (0,1):
            suffix='2' if person==47 and not met else ''
            for _ in range(8):
                yield f'U{person:02d}_S0000_PLZCARD{suffix}.bysc'
    for chapter in ('CH01_3_0','SYSMSG_ACDM_NO_EVENT'):
        yield 'SYSMSG_GOHOME.bysc'
        yield chapter+'.bysc'


def check(rom,path):
    lines=iter(path.read_text().splitlines())
    loaded=missing=0
    for name in expected(rom):
        actual=next(lines)
        if name=='-':
            reference='-'
            missing+=1
        else:
            body=read_file(rom,'BSC/'+name)
            value=2166136261
            for b in body:
                value=((value^b)*16777619)&0xffffffff
            reference=f'{name} {len(body)} {value:08x}'
            loaded+=1
        if actual!=reference:
            raise ValueError((path,reference,actual))
    if next(lines,None) is not None or (loaded,missing)!=(456,408):
        raise ValueError((path,loaded,missing))
    print(path,loaded,'EUR payload fingerprints and',missing,'empty results')


rom=Path(sys.argv[1]).read_bytes()
for trace in sys.argv[2:]:
    check(rom,Path(trace))
