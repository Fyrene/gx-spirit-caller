#include "field_status.h"
#include "menu/menu.h"
#include "records.h"
#include <stdio.h>
#include <stdlib.h>
/* EUR 0229a98c. Keep this unit outside the live scene table until every
 * required provider links and the display owners agree on x64 layout. */
#include "game/scene2d.h"
#include "board_pool.h"
#include "field_draw.h"
#include "life_hud.h"
#include <nnsys/g2d.h>

extern int gOv002_SmallCardCache[], gOv002_PhaseBar[];
extern PcFieldSequence gOv002_DuelBanner;
extern unsigned char gOv002_BoardView[];
extern unsigned char gOv002_ActionMenu[];
extern BoardMessage gOv002_DuelEffects;
extern unsigned char gOv002_DuelSpriteOamManager[], gOv002_BoardOamManager[];
#include "card_focus.h"
extern int gDepthBufferW, gManualSort;
extern void Ov002_UpdateDuelTimers(void);
#include "controls.h"
#include "video_clock.h"
extern void duel_tick_timer(void);
extern void Ov002_AgeSmallCardPictures(int *);
extern void Ov002_UpdateDialog(void *);
extern void Ov002_UpdatePhaseBar(int *);
extern void Ov002_UpdateBoard(void *);
extern void Ov002_UpdateActionMenu(void *);
extern void Ov002_UpdateDuelEffects(BoardMessage *);
extern int ScriptPlayer_Update(void), ScriptPlayer_Draw(void);
extern void Object3d_Update(void), Object3d_Draw(void);
extern int Ov002_RunDuelStep(void);
extern void Ov002_DrawOpponentWaitIcon(char *);
extern void pc_draw_clock(void);
extern void Ov002_DrawActionMenu(void *);
extern void Ov002_DrawBoard(void *);
extern void Ov002_DrawPhaseBar(int *);
extern void Ov002_DrawDuelStatus(PcLifeHud *);
extern void Ov002_DrawCardText(void *);
extern int Sound_GetCurrentMusic(void);
#include "geometry_buffer.h"

/* 022a8c90 forwards the board pointer to the first routine only.
 * The second routine reads the save and the shared clock. */
static void draw_board_clock(void *board)
{
    Ov002_DrawOpponentWaitIcon(board);
    pc_draw_clock();
}

int Ov002_RunDuelFrame(void)
{
    int result = 0;
    if (!duel_records_ready()) {
        fputs("Duel frame requires validated DR01 resources\n",stderr);
        abort();
    }
    Ov002_UpdateDuelTimers();
    for (int i=0; i<=gSharedState.extraFrames && i<=4; ++i) {
        if (i) {
            Keys_Update();
            Touch_Update();
            pc_advance_logical_frame();
        }
        duel_tick_timer();
        Ov002_AgeSmallCardPictures(gOv002_SmallCardCache);
        pc_update_field(&gOv002_DuelBanner,Sound_PlayEffect);
        Ov002_UpdateDialog(pc_menu_state());
        Ov002_UpdatePhaseBar(gOv002_PhaseBar);
        Ov002_UpdateBoard(gOv002_BoardView);
        Ov002_UpdateActionMenu(gOv002_ActionMenu);
        /* EUR 022ab3e0 is a verified BX LR, as are 022b8098 and
         * 022bdb84 after the two final HUD draws below. */
        Ov002_UpdateDuelStatus(&gOv002_DuelStatus);
        Ov002_UpdateCardText(&gOv002_CardTextView);
        Ov002_UpdateDuelEffects(&gOv002_DuelEffects);
        pc_collect_effects(gOv002_SpriteEffects.slots);
        ScriptPlayer_Update();
        Object3d_Update();
        result = Ov002_RunDuelStep();
        if (result) break;
    }
    draw_board_clock(gOv002_BoardView);
    pc_draw_field(&gOv002_DuelBanner);
    Ov002_DrawDialog(pc_menu_state());
    Ov002_DrawActionMenu(gOv002_ActionMenu);
    Ov002_DrawBoard(gOv002_BoardView);
    Ov002_DrawPhaseBar(gOv002_PhaseBar);
    Ov002_DrawCardInfo(&gOv002_CardInfo);
    Ov002_DrawDuelStatus(&gOv002_DuelStatus);
    Ov002_DrawCardText(&gOv002_CardTextView);
    ScriptPlayer_Draw();
    Object3d_Draw();
    NNS_G2dApplyOamManagerToHW(gOv002_DuelSpriteOamManager);
    NNS_G2dApplyOamManagerToHW(gOv002_BoardOamManager);
    NNS_G2dResetOamManagerBuffer(gOv002_DuelSpriteOamManager);
    NNS_G2dResetOamManagerBuffer(gOv002_BoardOamManager);
    G3_SwapBuffers(gManualSort,gDepthBufferW);
    return result && Sound_GetCurrentMusic() < 42;
}
