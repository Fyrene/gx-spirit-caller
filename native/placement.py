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

# gSaveState is 16 bytes *before* the save. Its first four words belong
# to the cartridge, while the larger shop projections refer into gSave.
# Rebase their padding instead of constructing a pointer before the object.
def save_view(label,kind):
    return {f'extern {kind} {label};':
        f'#define {label} (*({kind} *)(native_save_base()+{save_offset(label)}))'}
def shop(kind,field):
    padding=field+save_offset('gSaveState')
    if padding<0:raise ValueError('not a save field')
    return {f'char pad[{field:#x}];':f'char pad[{padding:#x}];',
            f'extern {kind} gSaveState;':f'#define gSaveState (*({kind} *)native_save_base())'}
byte_save={'extern unsigned char gSave[];':'#define gSave native_save_base()'}
seed={'void *seed;':'int seed;', 'func_020a9950(void *p)':'func_020a9950(int p)'}
adapt('func_020a9950',{'func_020a9950(void *p)':'func_020a9950(int p)',
                       '*(void **)data_02102aa0':'*(int *)data_02102aa0'})
adapt('SysWork_StartNewDay',{**byte_save,'extern unsigned char data_0210674c[];':
      f'#define data_0210674c (native_save_base()+{save_offset("data_0210674c")})'})
adapt('Pack_UpdateState',save_view('gSave','struct Save'))
adapt('PackShop_PlanDelivery',{**seed,**save_view('gSave','Table_02009dec')})
adapt('PackShop_TakeDelivery',{**byte_save,**shop('Mode_02009e9c',0xa74),
                              **save_view('data_0210593c','Level_02009e9c')})
adapt('PackShop_GetPacksOnSale',{**shop('Work_020097f0',0x938),
                               **save_view('data_0210593c','State_020097f0')})
adapt('PackShop_SellSome',byte_save)
adapt('Pack_DrawRarities',{**seed,**shop('Mode',0xa74),**save_view('data_0210593c','Level'),
    'extern Entry data_021064b8[];':
    f'#define data_021064b8 ((Entry *)(native_save_base()+{save_offset("data_021064b8")}))'})
adapt('Sleep_SetDisabled',{'void *p':'int p','*(void **)gSaveState':'*(int *)gSaveState'})
adapt('Sleep_IsDisabled',{'extern void *gSaveState;':'extern int gSaveState;',
                          'void *Sleep_IsDisabled':'int Sleep_IsDisabled'})

# Script files are one-based indices, kept separate from host pointers
# even within the copy made by StoryEvent_Prepare.
adapt('func_0201bfb4',{
    'void *result;':'unsigned result;',
    'extern RandomState data_02102c64;':'''_Static_assert(sizeof(RandomState)==24 && sizeof(Object)==28,"EUR meeting");
#define data_02102c64 (*(RandomState *)native_random_state())''',
    'extern char gSave[];':'#define gSave ((char *)native_save_base())',
    'extern void *Story_LoadDuelistScript':'extern unsigned Story_LoadDuelistScript',
    'extern void Duelist_GiveCard(Object *obj, int kind);':'extern int trigger_missing(const char *);',
    'Duelist_GiveCard((Object *)(s + 0x810), id);':'trigger_missing("Duelist_GiveCard"); return;',
})
adapt('Story_LoadDuelistScript',{
    'void *Ov000_LoadScript':'unsigned load_story_handle',
    'return Ov000_LoadScript(':'return load_story_handle(',
    'void *Story_LoadDuelistScript':'unsigned Story_LoadDuelistScript',
})
source=Path('../src/overlay000/Ov000_LoadScript.c').read_text()
if source.count('void *Ov000_LoadScript(')!=1: raise ValueError('loader')
Path('build/story_handle.inc').write_text(source.replace('void *Ov000_LoadScript(', 'unsigned load_story_handle('))
