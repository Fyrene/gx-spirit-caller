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
            sp.run(cc+[test,'pc/queue_copy.c','pc/duel_trigger.c','-lm','-o',exe],check=True)
            sp.run((['wine'] if target=='win64' else [])+[exe],check=True)

import hashlib
units=['links/promote','queue_copy','duel_trigger']
base='../src/overlay002/'
assert hashlib.sha256(Path('../src/main/func_02094688.s').read_bytes()).hexdigest()=='ea9ba5aeffcfb04eacb422ebf7dc999b9b8ff44f756da4c3ea4b078c857af85b'
name='func_ov002_021e72a8'
ref=body(base+name+'.c',name).replace(name,'eur').replace('(int)&','&')
ref=ref.replace('data_ov002_022ce588','secondary').replace('func_ov002_0229cd70','forward')
for loc,field in [('480','secondary_count'),('490','primary_count'),('598','chain_active'),('59c','chain_step')]:
    ref=ref.replace('f_'+loc,field)
pc=body('pc/links/promote.c',name)
pc+='\n'+pc.replace(name,'checked_promotion').replace('abort();','return -1;')
pc=body(base+'func_ov002_021b4b64.c','func_ov002_021b4b64')+pc
dup=body(base+'Ov002_AllowsDuplicateTrigger.c','Ov002_AllowsDuplicateTrigger')
raw=Path(base+'func_ov002_021e2e80.c').read_text()
# Only the local post-lookup branch. The caller has already checked id.
local=raw[raw.index('    if (mode != 0)'):].replace('data_ov002_022ce588','secondary')
local=local.replace('data_ov002_022ce288.count2','CE288->primary_count').replace('data_ov002_022ce288.count','CE288->secondary_count')
local=local.replace('scan->indexbits << 17','(u32)scan->indexbits << 17').replace('indexbits','copy_bits')
local=local.replace('entry->flags','entry->mode').replace('func_ov002_0229cd5c(entry, 24)','memset(entry,0,24)')
local='static void local_insert(int mode,u32 packed,u32 index,u32 value){ int n,i; PcTrigger *entry,*scan; u32 id=(u16)packed; u16 side,flag14,flags,slot,kind;\n'+local
src=Path(__file__).with_suffix('.inc').read_text()
pair(src.replace('/* SOURCE */',dup+local+ref+pc),[])
