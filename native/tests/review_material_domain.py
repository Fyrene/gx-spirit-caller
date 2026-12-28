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
            sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+address],cwd='build/solo',check=True)

import struct,sys,collections
sys.path.insert(0,str(Path.cwd()))
from prepare import read_file,unpack,word
address=str(Path(sys.argv[1]).resolve())
rom=Path(sys.argv[1]).read_bytes()
counts=collections.Counter()
from overlay_data import backwards
import re
s,_,base,n=struct.unpack_from('<4I',rom,32)
arm=backwards(rom[s:s+n],n+word(rom,s+n-4))
def name(p):
    ptr=word(arm,p-base)
    if not ptr:return ''
    assert base<=ptr<base+len(arm)
    return arm[ptr-base:ptr-base+48].split(b'\0')[0].decode('ascii')
tables=[(0x020ce1c0,10),(0x020dcfc0,174),(0x020df2a4,115)]
tables+=[(int(a,16),int(n)) for a,n in re.findall(r'\{(0x\w+), (\d+), MODEL',Path('pc/script_data.c').read_text())]
records=[[name(p+44*i+j*4) for j in range(7)] for p,l in tables for i in range(l)]
missing=[];absent_names=[]
paths=sorted(set(r[0].lstrip('/') for r in records))
for path in paths:
    try: archive=unpack(read_file(rom,path))
    except ValueError:missing.append(path);counts["missing"]+=1;continue
    at=16
    sections={}
    for _ in range(3):
        tag,size=struct.unpack_from('<4sI',archive,at)
        sections[tag]=archive[at+8:at+size]
        at+=size
    fat=sections[b'BTAF']
    fnt=sections[b"BTNF"]; pos=8; names=[]
    for i in range(word(fat,0)):
        size=fnt[pos];names.append(fnt[pos+1:pos+1+size].decode());pos+=1+size
    for r in records:
        if r[0][1:]==path:
            for i,key in enumerate(r[1:]):
                if key and key not in names:absent_names.append((path,i,key))
    absent=set();active=set()
    for i in range(word(fat,0)):
        lo,hi=struct.unpack_from('<II',fat,4+i*8)
        m=sections[b'GMIF'][lo:hi]
        if m.startswith(b'YIMA') and m[6:8]==b'\x68\x9f':
            counts['colors']+=1
            n,offset=struct.unpack_from('<II',m,24)
            for k in range(n):
                if word(m,offset+24*k):active.add(k)
        if not m.startswith(b'YIMD'):continue
        counts['models']+=1
        n,offset=struct.unpack_from('<II',m,32)
        assert offset+88*n<=len(m)
        for j in range(n):
            pal,tex=struct.unpack_from('bb',m,offset+88*j+71)
            counts[(tex<0,pal<0)]+=1
            if tex<0:absent.add(j)
    if absent and active:counts['combined']+=1
    if absent&active:counts['overlap']+=1
assert len(records)==1035 and len(paths)==1029 and counts['models']==1026
assert missing==['effect/card0%d.narc.LZ'%i for i in range(3)]
assert sorted(absent_names)==[('effect/e0009_back.narc.LZ',1,'e0009_back_mdlanm.bin'),
                               ('effect/e0009_back.narc.LZ',2,'e0009_back_matanm.bin')]
assert counts[True,True]==125 and not counts[True,False] and not counts['combined']
assert counts[False,True]==1 and counts[False,False]==1760 and counts['colors']==32
import json,runpy
units=['model_archive','card_model','model_material']
rows=',\n'.join('{'+','.join(map(json.dumps,r))+'}' for r in records)
pair(Path(__file__).with_suffix('.inc').read_text().replace('/* RECORDS */',rows),[])
# Keep the original synthetic counterexamples and compare a second grid
# with the ROM invariant. Seed 2 and seed 0 cover both possible shifts.
case=runpy.run_path(str(Path(__file__).with_name('review_material_tracks.py')))
grid=case['src'].replace('pm[i].palette=x>>15&1;', 'pm[i].palette=absent?-1:(int)(x>>15&1);')
grid=grid.replace('e.textureMode=p.textureMode=(n>>10)&1;', 'e.textureMode=p.textureMode=!absent && ((n>>10)&1);')
grid=grid.replace('assert(diff && equal);','assert(!diff && equal==131072);')
code=case['paths']+case['instrument'](case['eur'])+case['instrument'](case['pc'])
case['pair'](grid.replace('/* SOURCES */',code),[])
