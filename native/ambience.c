#include "game/ov000_story.h"
extern unsigned char vm_ram[];
extern void *native_random_state(void);
extern int func_02037208(int,int,int,int);
static Script state_view;
#define gOv000_Script state_view
#define data_ov000_021c8c40 state_view
#define Sound_PlayEffect func_02037208
#include "build/ambience.inc"

/* Only the scalar timer travels back to the legacy VM. Its code and text
 * fields are handles, not native ScriptState pointers. */
void func_ov000_021b1930(void) {
    unsigned flags;
    __builtin_memcpy(&flags,vm_ram+0x1fc0,4);
    state_view.state.ambienceTime=flags&1023;
    state_view.state.ambience=(flags>>10)&255;
    Ov000_UpdateAmbience();
    flags=(flags&~1023u)|state_view.state.ambienceTime;
    __builtin_memcpy(vm_ram+0x1fc0,&flags,4);
}

/* Both VM users access the same packed byte. Leave menuBack and the two
 * unused bits intact when the location changes. ScriptWork.stack starts
 * at 0x4c, followed by the DS ScriptState.place word at 0x1f84. */
#define data_ov000_021c8c8c state_view
#define Ov000_SetPlace set_view_place
#include "../src/overlay000/Ov000_SetPlace.c"
#undef Ov000_SetPlace
void Ov000_SetPlace(u32 value) {
    set_view_place(value);
    vm_ram[0x1fd0]=(vm_ram[0x1fd0]&0xf0)|state_view.state.place;
}

/* Overlay 0 owns the two VM commands. The stored script place is the
 * same low nibble written by Ov000_SetPlace. No x64 script pointer is
 * read from the adjacent command flags. */
extern int func_020139b4(void),func_ov000_021af47c(void);
extern unsigned func_0201b7e0(void *);
extern char *func_02018b94(void);
extern void func_ov000_021af4d8(int,int,int);
extern int func_ov011_021cacec(int);
extern int trigger_missing(const char *);
#define SysWork_GetPartOfDay func_020139b4
#define StoryEvent_GetTrigger func_0201b7e0
#define SysWork_GetStoryEvent func_02018b94
#define Ov000_ChangeBackground func_ov000_021af4d8
#define Ov011_ShowPicture func_ov011_021cacec
#define Ov000_SetAcademyBackground(a,b,c) trigger_missing("academy background fade (bank 13)")
#define Ov000_IsBackgroundChanging func_ov000_021af47c
#include "../src/overlay000/Ov000_CmdSetBg.c"
#include "../src/overlay000/Ov000_CmdWaitBg.c"
int func_ov000_021b2624(int *args) {
    state_view.state.place=vm_ram[0x1fd0]&15;
    return Ov000_CmdSetBg(args);
}
int wait_story_bg(int *args) {
    (void)args;
    return Ov000_CmdWaitBg();
}

#include "../src/overlay000/Ov000_CmdGotoNextDay.c"
#include "../src/overlay000/Ov000_CmdSetFold.c"
#include "../src/overlay000/Ov000_CmdSetBgRoomBtm.c"
int next_day_script(int *args) {
    (void)args;
    return Ov000_CmdGotoNextDay();
}
int room_bottom_script(int *args) {
    (void)args;
    return Ov000_CmdSetBgRoomBtm();
}
