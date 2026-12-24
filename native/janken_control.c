#include "nitro/os_format.h"
#define NITRO_OS_FORMAT_H_
/* Offline control routines. These are linked into the integration probe
 * while the visual loader and network services remain unavailable. */
#include "game/ov003_core.h"
#include "build/scene_regs.h"
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
_Static_assert(offsetof(JankenData,gameText)==8 && offsetof(JankenData,playerHand)==8+sizeof(DuelCardTables),"typed text owner");
_Static_assert(offsetof(CellAnimation,cell)==64 && sizeof(CellAnimation)==112,"cell view");
JankenData gOv003_SceneState;
#include "../src/overlay003/gOv003_Janken.c"
#include "../src/overlay003/gOv003_Buttons.c"
#include "build/janken-paths.c"
static _Noreturn void unsupported(const char *service) {
    fprintf(stderr,"Unbound Janken service %s\n",service);
    abort();
}
#define Link_Send(...) unsupported("Link_Send")
#define Link_Receive(...) (unsupported("Link_Receive"),0)
#define Link_IsConnected() (unsupported("Link_IsConnected"),0)
#define Link_IsHost() (unsupported("Link_IsHost"),0)
#define File_Load duel_file_load
#define Task_Invoke duel_free
extern void *duel_file_load(const char *,int,int);
extern void duel_free(void *);
extern void map_set_frame(void *,unsigned);
void func_0207fce8(CellAnimation *anim) {
    if (!anim || anim->control.backwards || anim->control.speed<0) unsupported("animation restart");
    anim->control.active=1;
    map_set_frame(anim,0);
}
#include "../src/overlay003/Ov003_IsTouchInRect.c"
#include "../src/overlay003/Ov003_IsReleaseInRect.c"
#include "../src/overlay003/Ov003_ChooseHand.c"
#include "../src/overlay003/Ov003_SendOrder.c"
#include "../src/overlay003/Ov003_ChooseOrder.c"
#include "../src/overlay003/Ov003_ReceiveMessage.c"
#include "../src/overlay003/Ov003_PlayJanken.c"
#include "../src/overlay003/Ov003_WipeIn.c"
#include "../src/overlay003/Ov003_WipeOut.c"
#include "../src/overlay003/Ov003_RunJanken.c"
extern int func_02005c60(int);
void SpriteList_Free(int engine) {
    if (!func_02005c60(engine)) unsupported("sprite list release");
}
extern void duel_release_group(unsigned);
void Memory_FreeGroups(void) {
    for (int i=0;i<3;i++) duel_release_group(i);
}
#include "../src/overlay003/Ov003_WriteSpritePaths.c"
#include "../src/overlay003/Ov003_FreeSprites.c"
#include "../src/overlay003/Ov003_FinishJanken.c"
