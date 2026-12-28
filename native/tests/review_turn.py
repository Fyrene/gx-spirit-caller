"""Private reference only. Keep the two unrolled EUR bodies separate from the port."""
from pathlib import Path
import tempfile,sys,os,shlex,subprocess,filecmp
draw=Path('../src/overlay002/Ov002_QueueDrawCards.c').read_text()
assert draw.count('    struct Flags flags, flags2;')==1
expected=draw.replace('    struct Flags flags, flags2;',"""    /* The EUR writers assign bits 0..10. Do not copy indeterminate
     * stack data into the remaining 21 bits of either queued word. */
    struct Flags flags={0}, flags2={0};""")
assert expected==Path('pc/Ov002_QueueDrawCards.c').read_text()
out=Path(tempfile.mkdtemp(dir='build',prefix='review-turn-')).resolve()
print(out,flush=True)
files=[]
for key,fall in [('02262994','case 3: {'),('02265d24','case 2:')]:
    s=Path('../src/overlay002/func_ov002_'+key+'.c').read_text()
    def edit(x,y,count=1):
        global s
        assert s.count(x)==count,x
        s=s.replace(x,y)
    edit('int func_ov002_'+key+'(void)', 'int eur_'+key+'(void)')
    edit('    '+fall,'    /* fall through */\n    '+fall)
    if key=='02262994':
        edit('Ov002_DiscardHandCard(void *,int,int)','Ov002_DiscardHandCard(int,int,int)')
        edit('        u32 packed;','')
        # The EUR pointer is never read after the last iteration.
        edit('card3--;','if (blocked) card3--;')
        edit('struct Event { char pad[0x488]; int flag; };','''#include "list_owner.h"
_Static_assert(offsetof(LegacyEvents,pending)==0x488,"EUR retry");''')
        edit('extern struct Event data_ov002_022ce288;','')
        edit('data_ov002_022ce288.flag','data_ov002_022ce288.pending',2)
    else:
        edit('(u32)(player << 31)','((u32)player << 31)')
    path=out/(key+'.c')
    path.write_text(s)
    files.append(str(path))

rom=Path(sys.argv[1]).resolve()
for target,compiler in [('host','cc'),('win64',os.environ['WINCC'])]:
    win=target=='win64'
    exe=out/('turn.exe' if win else 'turn')
    subprocess.run(shlex.split(compiler)+['-std=c11','-DGX_DIRECT','-O2','-Wall','-Wextra','-Werror',
        '-fno-strict-aliasing','-I.','-Ipc','-I../include','-I../libs/nitro/include',
        'tests/review_turn.c',*files,'build/direct/'+target+'/libgxpc.a','-lm','-o',exe],check=True)
    for variant in ('eur','pc'):
        def arg(path):
            return ('Z:' if win else '')+str(path)
        subprocess.run((['wine'] if win else [])+[exe,arg(rom),arg(out/(target+variant)),variant],
                       cwd='build/solo',check=True)
for trace in ['hostpc','win64eur','win64pc']:
    assert filecmp.cmp(out/'hosteur',out/trace,shallow=False),trace
print('all four traces identical', (out/'hosteur').stat().st_size)
