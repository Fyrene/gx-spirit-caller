"""Private oracle for two valid OAM engines and real overlapping reservations."""
from pathlib import Path
import tempfile,sys,struct,os,shlex,subprocess
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from overlay_data import backwards
raw=Path(sys.argv[1]).read_bytes()
pos,_,base,n=struct.unpack_from('<4I',raw,32)
arm=raw[pos:pos+n]
image=backwards(arm,n+int.from_bytes(arm[-4:],'little'))
def word(a):
    return struct.unpack_from('<I',image,a-base)[0]
for sub,ins,shift,call in [(0x207f1ac,0xe0432007,0x207f1b8,0x207f1d8),
                            (0x207f25c,0xe04c2001,0x207f264,0x207f268),
                            (0x207f30c,0xe04c200e,0x207f318,0x207f338),
                            (0x207f3d8,0xe04c2005,0x207f3e0,0x207f3e4)]:
    assert word(sub)==ins and word(shift)==0xe1a02082
    assert word(call)==0xeb000000|((0x209448c-call-8)//4)
def literal(site,reg):
    ins=word(site)
    assert ins>>12==0xe59f0+reg
    return word(site+8+(ins&4095))
# The SDK has three banks. Only engines 0 and 1 drive native OBJ memory.
for bank in range(3):
    start=0x021a08f4+bank*0x540
    for part,size,offset in [(0,0xe3a02b01,256),(1,0xe3a02c01,0),(2,0xe3a02040,1280)]:
        site=0x207f428+part*48+bank*16
        if not part:
            assert word(site+4)==0xe3a000c0
        else:
            assert literal(site,0)==65535
        assert literal(site+(4 if part else 0),1)==start+offset
        assert word(site+8)==size
        assert word(site+12)==0xeb000000|((0x209448c-site-20)//4)
out=Path(tempfile.mkdtemp(dir='build',prefix='review-reserve-')).resolve()
print(out,flush=True)
files=[]
for i,key in enumerate(('func_0207f138','NNS_G2dGetNewOamManagerInstance')):
    s=Path('../src/main/'+key+'.legacy_sp3.c').read_text()
    assert s.count('(int)table + from * 2')==1
    s=s.replace('MIi_CpuClear16(int, int, int)','MIi_CpuClear16(int, void *, unsigned)')
    s=s.replace('(int)table + from * 2','table + from').replace('int '+key+'(', 'int eur'+str(i)+'(')
    if i==0:
        s+='''
Bank data_021a08f4[3];
u16 data_021a08f0;
void reset_reference(void) {
    for(int i=0;i<3;i++){
        MIi_CpuClear16(0xffff,data_021a08f4[i].slots,256);
        MIi_CpuClear16(0xffff,data_021a08f4[i].extra,64);
    }
}
'''
    path=out/(key+'.c')
    path.write_text(s)
    files.append(str(path))
results=[]
for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
    win=target=='win64'
    exe=out/('reserve.exe' if win else 'reserve')
    subprocess.run(shlex.split(compiler)+['-std=c11','-DGX_DIRECT','-O2','-Wall','-Wextra','-Werror',
        '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include',
        'tests/review_reservations.c',*files,'build/direct/'+target+'/libgxpc.a','-lm','-o',exe],check=True)
    results.append(subprocess.run((['wine'] if win else [])+[exe]).returncode)
assert results==[0,0],results
