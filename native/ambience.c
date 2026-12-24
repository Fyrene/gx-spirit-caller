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
