#include "nitro/os_format.h"
#define NITRO_OS_FORMAT_H_
/* Original offline scene. Network services remain unavailable. */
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
#define Memory_Free duel_free
extern void *duel_file_load(const char *,int,int);
extern void duel_free(void *);
extern void map_set_frame(void *,unsigned);
void G2d_RestartCellAnimation(CellAnimation *anim) {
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

extern void map_tick(void *,int),map_active(void *,int);
extern int map_playing(void *);
extern Sprite *host_draw_cell(int,CellBank *,int,int *,int,int,int,int,int,int);
static void submit_cell(int engine,CellBank *bank,int cell,int *pos,int affine,int twice,
        void *matrix,int order,int priority,int offset,int palette,int mode,int mosaic) {
    if (affine || twice || matrix || !bank) unsupported("affine cell input");
    host_draw_cell(engine,bank,cell,pos,offset,palette,order,priority,mode,mosaic);
}
#define CellAnimation_SetFrame map_set_frame
#define CellAnimation_SetActive map_active
#define CellAnimation_IsPlaying map_playing
#define NNS_G2dTickCellAnimation map_tick
#define Link_GetSignalStrength() (unsupported("Link_GetSignalStrength"),0)
#define MIi_CpuCopy16(src,dst,n) __builtin_memcpy(dst,src,n)
#include "../src/overlay003/gOv003_FloatOffsets.c"
#include "../src/overlay003/gOv003_BustupENclrFormat.c"
#include "../src/overlay003/Ov003_HasSpirit.c"
#include "../src/overlay003/Ov003_LoadFigurePart.c"
#include "../src/overlay003/Ov003_LoadFigure.c"
#include "build/janken-native/Ov003_AddFigurePart.c"
#include "../src/overlay003/Ov003_AddFigure.c"
#include "build/janken-native/Ov003_AddSprite.c"
#include "../src/overlay003/Ov003_AddCoins.c"
#include "../src/overlay003/Ov003_AddClock.c"
#include "../src/overlay003/Ov003_AddOrderText.c"
#undef ADD_CURSOR
#include "../src/overlay003/Ov003_AddOrderBars.c"
#include "../src/overlay003/Ov003_AddSprites.c"
#include "../src/overlay003/Ov003_UpdateJanken.c"
#include "../src/overlay003/Ov003_GetDeckName.c"
#include "../src/overlay003/Ov003_GetPlayerName.c"
#include "../src/overlay003/Ov003_GetPlayerTitle.c"
#include "../src/overlay003/Ov003_WriteMap.c"
#include "build/janken-abi/Ov003_LoadGraphics.c"
#include "../src/overlay003/Ov003_InitJanken.c"
#include "../src/overlay003/gOv003_JankenSteps.c"
#include "../src/overlay003/Ov003_RunJankenScene.c"

#include <string.h>
extern int (*next_scene)(void);
extern int scene_request_matches(int,int,int,unsigned);
extern int trigger_failed(void);
int janken_begin(void) {
    if (next_scene || gCardData || gSharedState.duelStep!=2 ||
        !scene_request_matches(3,1,3,0x021ca1fc)) return 0;
    memset(&gOv003_SceneState,0,sizeof gOv003_SceneState);
    memset(&gOv003_Janken,0,sizeof gOv003_Janken);
    return 1;
}
int janken_frame(void) {
    if (gSharedState.duelStep!=2 || trigger_failed()) return -1;
    if (next_scene) {
        if (next_scene!=Duel_RunScene || gOv003_SceneState.scene.step!=3) return -1;
        int (*resume)(void)=next_scene;
        next_scene=NULL;
        if (resume() || !scene_request_matches(2,-1,2,0x0229ad88)) return -1;
        return 2;
    }
    if (Ov003_RunJankenScene() || trigger_failed()) return -1;
    if (next_scene) {
        if (next_scene!=Duel_RunScene || gOv003_SceneState.scene.step!=3) return -1;
        gCardData=NULL;
    }
    return 3;
}
void trace_janken(int tick) {
    Janken *j=&gOv003_Janken;
    JankenData *d=&gOv003_SceneState;
    extern char gRandSeed[4];
    unsigned rng;
    memcpy(&rng,gRandSeed,4);
    unsigned words[]={gSharedState.frame,gSharedState.duelStep,gSharedState.firstPlayer,rng,gSave.looks,
        d->scene.step,j->state,j->step,j->phase,j->timer,j->hand,j->opponentHand,j->figureX,
        d->playerHand,d->opponentHand,d->order,d->result};
    fprintf(stderr,"janken %d",tick);
    for(unsigned k=0;k<sizeof words/sizeof *words;k++) fprintf(stderr," %u",words[k]);
    fputc('\n',stderr);
}
