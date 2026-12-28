"""Generate private binary expectations directly from EUR data, never game code."""
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from prepare import read_file
from overlay_data import backwards

rom=Path(sys.argv[1]).read_bytes()
off,_,base,n=struct.unpack_from('<4I',rom,32)
arm=rom[off:off+n]
arm=backwards(arm,n+int.from_bytes(arm[-4:],'little'))
def get(name):
    return read_file(rom,'bin/CARD_'+name+'.bin')
def index(lang):
    tab=list(struct.iter_unpack('<II',get('Indx_'+lang)))
    assert len(tab)==1461
    return tab

with Path(sys.argv[2]).open('wb') as out:
    table=0x020be820-base
    out.write(arm[table:table+98*4])
    ids=get('IntID')
    assert set(struct.unpack('<3040H',ids))==set(range(1460))
    out.write(ids)
    for name in ('Prop','Genre'):
        data=get(name)
        assert len(data)==1460*8
        out.write(data)
    for lang in 'JEGFIS':
        letters='R' if lang=='J' else lang
        names=get('Name_'+letters)
        desc=get('Desc_'+lang)
        a,b=index(letters),index(lang)
        for i in range(1460):
            for raw,start,end,limit in ((names,a[i][0],a[i+1][0],512),(desc,b[i][1],b[i+1][1],1024)):
                assert 0<=start<end<=len(raw) and end-start<=limit
                assert 0 in raw[start:end]
                out.write(struct.pack('<I',end-start))
                out.write(raw[start:end])
                if lang=='J' and raw is names:
                    out.write(struct.pack('<III',a[i][0],a[i][1],a[i+1][0]))
    for lang in 'JEGFIS':
        offsets=read_file(rom,'bin/GAME_Indx_'+lang+'.bin')
        strings=read_file(rom,'bin/GAME_Text_'+lang+'.bin')
        values=struct.unpack('<2410I',offsets)
        assert values[-1]+4==len(strings)
        for start,end in zip(values,values[1:]):
            assert start<end<=len(strings) and end-start<=1024 and 0 in strings[start:end]
        out.write(offsets)
        out.write(strings)
