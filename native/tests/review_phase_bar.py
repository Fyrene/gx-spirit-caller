"""Private EUR phase draw, transfer and LP reference callers."""
from pathlib import Path
import tempfile,sys,os,shlex,subprocess as sp
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import overlay
rom=Path(sys.argv[1]).resolve()
from prepare import read_file,unpack
raw=rom.read_bytes()
base,image=overlay(raw,2)
for addr,expected in [(0x22cc7cc,'/Duel2D/Phase_player.LZ5bg'),(0x22cc7e8,'/Duel2D/Phase_enemy.LZ5bg')]:
    path=image[addr-base:addr-base+28].split(b'\0')[0].decode()
    assert path.lower().lstrip('/')==expected.lower().lstrip('/'),path
    asset=unpack(read_file(raw,path.lstrip('/'),ignore_case=True))
    start=asset.index(b'OBJD')
    assert int.from_bytes(asset[start+28:start+32],'little')==6*1024
    assert start+32+int.from_bytes(asset[start+12:start+16],'little')+6144==len(asset)
out=Path(tempfile.mkdtemp(dir='build',prefix='review-phase-bar.')).resolve()
print(out,flush=True)
files=[]
for k in ('022b02d4','022b005c','022b3784'):
    s=Path('../src/overlay002/func_ov002_'+k+'.c').read_text()
    def edit(x,y,count=1):
        global s
        assert s.count(x)==count,x
        s=s.replace(x,y)
    edit('void func_ov002_'+k,'void eur_'+k)
    if k=='022b02d4':
        edit('gSave[1] << 27','(unsigned)gSave[1] << 27')
        edit('Sprite s;', 'Sprite s={0};')
        edit('    int tile;', '')
    if k=='022b005c':
        edit('int File_Load','void *File_Load')
        edit('int GraphicsFile_GetSpriteTiles','unsigned char *GraphicsFile_GetSpriteTiles')
        edit('Task_Invoke(int task)','Task_Invoke(void *task)')
        edit('int result =','void *result =')
        edit('int base =','unsigned char *base =')
    if k=='022b3784':
        s='#include "game/scene2d.h"\n'+s[s.index('void eur_'):]
        s='extern char data_ov002_022ccb8c[],data_ov002_022ccba8[];\n'+s
        edit('s32 idx','int idx')
        edit('char local[0x28];','BackgroundLoad local;')
        edit('int task;', 'void *task;')
        edit('unsigned short v;','')
        edit('int *dataPtr;', 'char *dataPtr;')
        edit('= &data_ov002_', '= data_ov002_',2)
        edit('GraphicsLoad_Init(local);','GraphicsLoad_Init(&local);')
        edit('v = *(unsigned short *)(local + 0x14);','')
        edit('v = (v & ~0xf) | 4;', 'local.layer = 4;')
        edit('*(int *)(local + 0) = task;', 'local.file = task;')
        edit('*(unsigned short *)(local + 0x14) = v;','')
        edit('*(int *)(local + 0xc)','local.tileOffset')
        edit('*(unsigned short *)(local + 0x10)','local.paletteOffset')
        edit('GraphicsLoad_Run(local);','GraphicsLoad_Run(&local);')
    path=out/(k+'.c')
    path.write_text(s)
    files.append(path)
for t,cc in [('host','cc'),('win64',os.environ['WINCC'])]:
    win=t=='win64'
    exe=out/(t+'.exe')
    sp.run(shlex.split(cc)+['-DGX_DIRECT','-std=c11','-O2','-Wall','-Wextra','-Werror',
        '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include',
        'tests/review_phase_bar.c',*files,'build/direct/'+t+'/libgxpc.a','-lm','-o',exe],check=True)
    sp.run((['wine'] if win else [])+[exe,('Z:' if win else '')+str(rom)],cwd='build/solo',check=True)
