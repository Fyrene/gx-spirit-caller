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
def adapt(name,edits,suffix=""):
    text=Path('../src/main/'+name+'.c').read_text()
    for declaration,view in edits.items():
        if text.count(declaration)!=1: raise ValueError((name,declaration))
        text=text.replace(declaration,view)
    dest=Path('build')/(name+'.c')
    result='''extern void *native_random_state(void);
extern unsigned char *native_save_base(void);
extern unsigned char native_schedule[],native_spirit[],native_spot[];
'''+text+suffix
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

# One 80-entry save ring. The labels for its gate and the array overlap.
mail=save_offset('data_02106810')
gate=save_offset('data_0210693c')
if mail+80*6!=gate+0xb4 or gate+0xb4!=0x1aa4:
    raise ValueError('mail ring EUR')
for name,entry in [('Mail_TakeNew','Entry_0200a3b8'),('Mail_HasUnread','Entry_0200a40c'),('Mail_Get','Entry_0200a2f4')]:
    edits={f'extern {entry} data_02106810[];':
           f'_Static_assert(sizeof({entry})==6,"mail stride");\n#define data_02106810 (({entry} *)(native_save_base()+{mail}))'}
    if name=='Mail_Get':
        edits['extern char gSave[];']='#define gSave ((char *)native_save_base())'
        edits['extern Gate_0200a2f4 data_0210693c;']=f'#define data_0210693c (*(Gate_0200a2f4 *)(native_save_base()+{gate}))'
    adapt(name,edits,"\nvoid *native_mail_get(int i) { return Mail_Get(i); }\n" if name=="Mail_Get" else "")
adapt('Mail_ClearDayMarks',{'extern unsigned short data_02106810;':
      f'#define data_02106810 (*(unsigned short *)(native_save_base()+{mail}))'})

# These arguments are duelist IDs on both sides of the call. None is
# dereferenced. Changing only the caller leaves a pointer ABI in the callee.
adapt('func_0201b82c',{
    'extern struct Rng data_02102c64;':'''_Static_assert(sizeof(struct Rng)==24,"story RNG");
#define data_02102c64 (*(struct Rng *)native_random_state())''',
    'func_02019820(void *arg0)':'func_02019820(int arg0)',
    'func_020198ec(void *arg0)':'func_020198ec(int arg0)'})
adapt('func_020198ec',{'Duelist_GetDuelCount(void *o)':'Duelist_GetDuelCount(int o)',
    'func_020198ec(void *arg0)':'func_020198ec(int arg0)'})
adapt('func_02019820',{'Duelist_GetDuelCount(void *)':'Duelist_GetDuelCount(int)',
    'func_020197ac(void *)':'func_020197ac(int)',
    'func_02019820(void *arg0)':'func_02019820(int arg0)'})
adapt('Duelist_GetDuelCount',{'Duelist_GetPerson(void *)':'Duelist_GetPerson(int)',
    'Duelist_GetDuelCount(void *o)':'Duelist_GetDuelCount(int o)'})
adapt('Save_GetSchoolLevel',{'extern char data_0210594c[];':
    f'#define data_0210594c ((char *)native_save_base()+{save_offset("data_0210594c")})'})
