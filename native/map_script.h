// Map and VM each own a 32-byte ScriptWork. The chapter selector copies
// the former into the latter and fills in the next action in place.
extern char *func_02018b94(void),*func_0201c6a0(void);
extern void func_0201c198(int),func_0201967c(int);
extern void func_ov000_021b12a4(int),func_ov000_021b13f4(int);
extern void func_ov000_021ace84(unsigned);
extern unsigned func_ov000_021ace6c(void),func_ov000_021ad484(void);
extern void func_ov000_021adc30(unsigned),func_ov000_021aed18(unsigned);
extern int copy_story_record(void *) __asm__("StoryEvent_PreviewScript");
#define StoryEvent_PreviewScript copy_story_record
#define Story_PrepareScript func_0201c6a0
#define StoryEvent_SetTrigger func_0201c198
#define SysWork_SetDuelist func_0201967c
#define Ov000_StartScript func_ov000_021b12a4
#define Ov000_PauseScript func_ov000_021b13f4
#define Ov000_GetWindowStyle func_ov000_021ace6c
#define Ov000_IsWindowOpen func_ov000_021ad484
extern void func_ov000_021acef8(int);
#define Ov000_LoadWindowFrame func_ov000_021acef8
#define Ov000_HideTimeBar func_ov000_021ace84
#define Ov000_SetNameColour func_ov000_021adc30
#define Ov000_ShowFinger func_ov000_021aed18
#undef SCRIPT_WORK
#define SCRIPT_WORK() ((EurStory *)func_02018b94())
#define gOv011_Script (*(EurStory *)((char *)map_view()+0x1dc))
#undef Ov011_IsScriptOver
#define gOv011_PathNoPerson "BSC/SYSMSG_STR_NO_PERSON.bysc"
#include "../src/overlay011/ov011_fields.c"
#include "build/map_script.inc"
_Static_assert(sizeof(EurStory)==32 && offsetof(EurStory,flags)==16,"script ABI");
void native_map_script(void) {
    transfer(0);
    Ov011_UpdateScript();
    transfer(1);
}
