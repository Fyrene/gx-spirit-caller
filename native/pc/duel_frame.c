#include "records.h"
#include <stdio.h>
#include <stdlib.h>
/* EUR 0229a98c. Keep this unit outside the live scene table until every
 * required provider links and the display owners agree on x64 layout. */
#include "game/scene2d.h"
#include "board_message.h"
#include "field_draw.h"
#include "life_hud.h"
#include <nnsys/g2d.h>

extern int data_ov002_022d1014[], data_ov002_022d1ae4[];
extern PcFieldSequence data_ov002_022d1400;
extern unsigned char data_ov002_022d11bc[], data_ov002_022d1410[];
extern unsigned char data_ov002_022d1a9c[], data_ov002_022d1a48[];
extern PcLifeHud data_ov002_022d1af8;
extern BoardMessage data_ov002_022d1b7c;
extern BoardEffect data_ov002_022d28fc[];
extern unsigned char data_ov002_022d0f7c[], data_ov002_022d0f98[];
#include "card_focus.h"
extern int gDepthBufferW, gManualSort;
extern void func_ov002_0229a49c(void);
#include "controls.h"
extern void duel_tick_timer(void);
extern void func_ov002_0229d154(int *);
extern void func_ov002_022a5984(PcFieldSequence *);
extern void func_ov002_022a215c(void *);
extern void func_ov002_022b0198(int *);
extern void func_ov002_022a86ec(void *);
extern void func_ov002_022aed20(void *);
extern void func_ov002_022b394c(PcLifeHud *);
extern void func_ov002_022b595c(BoardMessage *);
extern int ScriptPlayer_Update(void), ScriptPlayer_Draw(void);
extern void Object3d_Update(void), Object3d_Draw(void);
extern int func_ov002_021b0a30(void);
extern void func_ov002_022a85a4(char *);
extern void pc_draw_clock(void);
extern void func_ov002_022a2f58(void *);
extern void func_ov002_022af304(void *);
extern void func_ov002_022a8ca8(void *);
extern void func_ov002_022b02d4(int *);
extern void func_ov002_022ab3e4(void *);
extern void func_ov002_022b50a4(PcLifeHud *);
extern void func_ov002_022b540c(void *);
extern int Sound_GetCurrentMusic(void);
extern void G3_SwapBuffers(int sort, int depth);

/* 022a8c90 forwards the board pointer to the first routine only.
 * The second routine reads the save and the shared clock. */
static void draw_board_clock(void *board)
{
    func_ov002_022a85a4(board);
    pc_draw_clock();
}

int func_ov002_0229a98c(void)
{
    int result = 0;
    if (!duel_records_ready()) {
        fputs("Duel frame requires validated DR01 resources\n",stderr);
        abort();
    }
    func_ov002_0229a49c();
    for (int i=0; i<=gSharedState.extraFrames && i<=4; ++i) {
        if (i) {
            Keys_Update();
            Touch_Update();
            ++gSharedState.frame;
        }
        duel_tick_timer();
        func_ov002_0229d154(data_ov002_022d1014);
        func_ov002_022a5984(&data_ov002_022d1400);
        func_ov002_022a215c(data_ov002_022d11bc);
        func_ov002_022b0198(data_ov002_022d1ae4);
        func_ov002_022a86ec(data_ov002_022d1410);
        func_ov002_022aed20(data_ov002_022d1a9c);
        /* EUR 022ab3e0 is a verified BX LR, as are 022b8098 and
         * 022bdb84 after the two final HUD draws below. */
        func_ov002_022b394c(&data_ov002_022d1af8);
        func_ov002_022b53c4(&data_ov002_022d1b64);
        func_ov002_022b595c(&data_ov002_022d1b7c);
        pc_collect_effects(data_ov002_022d28fc);
        ScriptPlayer_Update();
        Object3d_Update();
        result = func_ov002_021b0a30();
        if (result) break;
    }
    draw_board_clock(data_ov002_022d1410);
    pc_draw_field(&data_ov002_022d1400);
    func_ov002_022a2f58(data_ov002_022d11bc);
    func_ov002_022af304(data_ov002_022d1a9c);
    func_ov002_022a8ca8(data_ov002_022d1410);
    func_ov002_022b02d4(data_ov002_022d1ae4);
    func_ov002_022ab3e4(data_ov002_022d1a48);
    func_ov002_022b50a4(&data_ov002_022d1af8);
    func_ov002_022b540c(&data_ov002_022d1b64);
    ScriptPlayer_Draw();
    Object3d_Draw();
    NNS_G2dApplyOamManagerToHW(data_ov002_022d0f7c);
    NNS_G2dApplyOamManagerToHW(data_ov002_022d0f98);
    NNS_G2dResetOamManagerBuffer(data_ov002_022d0f7c);
    NNS_G2dResetOamManagerBuffer(data_ov002_022d0f98);
    G3_SwapBuffers(gManualSort,gDepthBufferW);
    return result && Sound_GetCurrentMusic() < 42;
}
