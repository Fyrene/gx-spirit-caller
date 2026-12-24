"""Bind original main units to typed views of shared EUR storage."""
from pathlib import Path
import re

symbols=Path('../config/eur/arm9/symbols.txt').read_text()
def address(name):
    found=re.findall(r'^'+name+r' kind:[^ ]+ addr:0x([0-9a-f]+)',symbols,re.M)
    if len(found)!=1: raise ValueError(name)
    return int(found[0],16)
def save_offset(label):
    return address(label)-address('gSave')
def adapt(name,edits):
    text=Path('../src/main/'+name+'.c').read_text()
    for declaration,view in edits.items():
        if text.count(declaration)!=1: raise ValueError((name,declaration))
        text=text.replace(declaration,view)
    dest=Path('build')/(name+'.c')
    result='''extern void *native_random_state(void);
extern unsigned char *native_save_base(void);
extern unsigned char native_schedule[],native_spirit[],native_spot[];
'''+text
    if not dest.exists() or dest.read_text()!=result: dest.write_text(result)
adapt('Area_PickDuelists',{
 'extern Random data_02102c64;':'''_Static_assert(sizeof(Random)==24,"RNG");
#define data_02102c64 (*(Random *)native_random_state())''',
 'extern const Schedule data_020b6ec4[][96][2];':'''_Static_assert(sizeof(Schedule)==20,"schedule");
#define data_020b6ec4 ((const Schedule (*)[96][2])native_schedule)'''})
adapt('func_0201a044',{'extern struct Settings data_0210594c;':
    f'#define data_0210594c (*(struct Settings *)(native_save_base()+{save_offset("data_0210594c")}))'})
adapt('Spirit_IsObtained',{'extern char gSave[];':'#define gSave ((char *)native_save_base())'})
effects={'extern State gSave;':'#define gSave (*(State *)native_save_base())',
         'extern Entry data_021059cc[];':f'#define data_021059cc ((Entry *)(native_save_base()+{save_offset("data_021059cc")}))'}
for i in range(6):
    label='data_%08x'%(0x020b59ec+12*i)
    delta=address(label)-address('data_020b59ec')
    effects['extern const Table '+label+';']=f'#define {label} (*(const Table *)(native_spirit+{delta}))'
adapt('Spirit_GetEffect',effects)
adapt('DuelistSpot_Find',{'extern Entry data_020c59ec[1];':'#define data_020c59ec ((Entry *)native_spot)'})

# The story and the area code refer to the same generator. Keep the
# anonymous type in the original unit, resolving its label after declaration.
ambience=Path('../src/overlay000/Ov000_UpdateAmbience.c').read_text()
key='} data_02102c64;'
if ambience.count(key)!=1: raise ValueError('ambience RNG')
body=ambience.replace(key,key+'''
typedef __typeof__(data_02102c64) AmbienceRandom;
#define data_02102c64 (*(AmbienceRandom *)native_random_state())''')
dest=Path('build/ambience.inc')
if not dest.exists() or dest.read_text()!=body: dest.write_text(body)
