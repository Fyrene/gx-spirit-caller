"""Materialize only named strings and relocated table entries in the private build."""
from pathlib import Path
import hashlib,json,re,sys
from overlay_paths import OverlayPaths
from prepare import read_file

rom=Path(sys.argv[1]).read_bytes()
if hashlib.sha1(rom).hexdigest()!=Path('../gx-spirit-caller_eur.sha1').read_text().split()[0]:
    raise ValueError('unexpected EUR image')
bank=OverlayPaths(rom,3)
sprites=('CoinObj','CoinCursor','CoinKati','SenkouBar','SenkouBarCursor','TimeObj')
def require_file(path):
    path=path.lstrip('/')
    folder,name=path.rsplit('/',1)
    matches=[x for x in read_file(rom,folder,True,ignore_case=True) if x.lower()==name.lower()]
    if len(matches)!=1: raise ValueError(path)
    start,end=read_file(rom,folder+'/'+matches[0],location=True,ignore_case=True)
    if not 0<start<end<=len(rom): raise ValueError(path)
    return path

rows=['#include "game/ov003_core.h"']
paths={}
for name,addr in bank.names.items():
    if not name.startswith('gOv003_Path') and not name.endswith('Format'):continue
    literal=bank.literal(addr)
    value=json.loads(literal)
    if len(value)>=48 or addr not in bank.refs.values(): raise ValueError(name)
    if name.endswith('Format'):
        if not re.fullmatch(r'(?:%s|/[A-Za-z0-9_/]+%0[23]d(?:_[je])?)\.LZ[A-Za-z]+',value):raise ValueError(value)
    elif name.removeprefix('gOv003_Path') not in sprites: require_file(value)
    paths[name]=value
    if name!='gOv003_BustupENclrFormat':
        rows.append('char '+name+'[]='+literal+';')
if len(paths)!=47:raise ValueError(len(paths))
names=[]
for i,addr in enumerate(bank.pointers('gOv003_StrengthTexts',6)):
    off=addr-bank.base
    text=bank.data[off:off+11]
    if addr not in bank.names.values() or len(text)!=11 or text[-1] or 0 in text[:-1]:
        raise ValueError(addr)
    name='stars'+str(i)
    names.append(name)
    rows.append('static char '+name+'[]={' + ','.join('(char)'+str(b) for b in text)+'};')
rows.append('const StrengthTexts gOv003_StrengthTexts={{'+','.join(names)+'}};')
expected=[]
for item in sprites:
    for kind in ('Ncer','Nanr','Ncgr','Nclr'):
        path=paths['gOv003_'+kind+'Format']%paths['gOv003_Path'+item]
        require_file(path)
        expected.append(path)
Path('build/janken-files.txt').write_text('\n'.join(expected)+'\n')
Path('build/janken-paths.c').write_text('\n'.join(rows)+'\n')
