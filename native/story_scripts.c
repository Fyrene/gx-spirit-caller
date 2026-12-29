/* The replay interpreter stores 32-bit file handles at the EUR offsets.
 * Do not clear sizeof(native Script) bytes over its adjacent storage. */
#include "game/ov000_story.h"
#include <nitro/mi.h>
extern unsigned char vm_ram[0x2100];
extern Save data_02104f4c;
extern int func_ov000_021b2220(void);
extern void func_ov000_021b3230(int);
extern int func_0202adf8(int *);
extern void func_0202c3c8(void);
typedef struct {
    int stack[STACK_SIZE];
    struct {
        unsigned char prefix[0x34];
        unsigned :18, fromFile:1, isDone:1, :12;
        unsigned tail[5];
    } state;
} VmScript;
_Static_assert(sizeof(VmScript)==0x1f8c &&
               __builtin_offsetof(VmScript,state)==0x1f40,"EUR VM work");
#define Script VmScript
#define gOv000_Script (*(VmScript *)(vm_ram+0x4c))
#define data_ov000_021c8c40 gOv000_Script
#define gOv000_PackNamesWork ((int *)(vm_ram+4))
#define gOv000_CardDataWork ((int *)(vm_ram+16))
#define gSave data_02104f4c
#define Ov000_LoadScriptTexts func_ov000_021b3230
#define Ov000_InitPortraits func_ov000_021b2220
#define CardData_SetWork func_0202adf8

/* Pack names are backed by the one native table used by the text expander.
 * Release its widened entries before clearing the three DS work words. */
void PackText_SetWork(void *work) {
    func_0202c3c8();
    Fill32(0,work,12);
}
#include "../src/overlay000/Ov000_InitScripts.c"

extern unsigned script_file(const char *,int,int);
extern int trigger_missing(const char *);
extern void func_ov000_021b12a4(unsigned);
static unsigned require_script(const char *path,int alignment,int flags) {
    unsigned handle=script_file(path,alignment,flags);
    if (!handle) trigger_missing(path);
    return handle;
}
#define File_Load require_script
#define Ov000_StartScript func_ov000_021b12a4
#include "../src/overlay000/Ov000_RunScriptFile.c"
#include "build/story_handle.inc"

// The same save field used by Story_PrepareScript, 32 words before
// gSave_SceneStack. The handlers stay private to these checked entry points.
extern unsigned char *native_save_base(void);
#define gSave_ScriptFlags ((int *)(native_save_base()+(0x02105884-0x02104f4c)))
#include "../src/overlay000/Ov000_CmdSetFlag.c"
#include "../src/overlay000/Ov000_CmdGetFlag.c"
int story_get_flag(int *args) {
    if ((unsigned)args[0]>=32) return trigger_missing("GetFlag index");
    return Ov000_CmdGetFlag(args);
}
int story_set_flag(int *args) {
    if ((unsigned)args[0]>=32) return trigger_missing("SetFlag index");
    return Ov000_CmdSetFlag(args);
}
