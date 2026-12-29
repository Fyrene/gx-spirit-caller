#include "board_pool.h"
#include "field_draw.h"
#include "life_hud.h"

PcFieldSequence gOv002_DuelBanner;
PcLifeHud gOv002_DuelStatus;
_Alignas(16) BoardMessage gOv002_DuelEffects;
_Alignas(16) PcBoardEffects gOv002_SpriteEffects;

_Static_assert(sizeof(PcFieldSequence)==16,"sequence storage");
_Static_assert(sizeof(PcLifeHud)==108,"life HUD storage");
_Static_assert(sizeof(BoardMessage)==3480,"message initialization span");
_Static_assert(sizeof(PcBoardEffects)==264,"native effect slots and cursor");

#include <string.h>
/* EUR field work is still shared with unmodified modules. Use one base
 * symbol for both accesses, since C assumes distinct globals do not alias. */
extern unsigned char gOv002_DuelScene[];
int pc_board_music(void) {
    int id;
    memcpy(&id, gOv002_DuelScene + 0xd8, sizeof id);
    return id;
}
void pc_set_board_music(int id) {
    memcpy(gOv002_DuelScene + 0xd8, &id, sizeof id);
}

void pc_reset_board_effects(void) {
    Ov002_InitSpriteEffects(&gOv002_SpriteEffects);
}
