#include "board_message.h"
#include "field_draw.h"
#include "life_hud.h"

PcFieldSequence data_ov002_022d1400;
PcLifeHud data_ov002_022d1af8;
_Alignas(16) BoardMessage data_ov002_022d1b7c;
typedef struct { BoardEffect slots[16]; int last; } PcBoardEffects;
_Alignas(16) PcBoardEffects data_ov002_022d28fc;

_Static_assert(sizeof(PcFieldSequence)==16,"sequence storage");
_Static_assert(sizeof(PcLifeHud)==108,"life HUD storage");
_Static_assert(sizeof(BoardMessage)==3480,"message initialization span");
_Static_assert(sizeof(PcBoardEffects)==264,"native effect slots and cursor");

#include <string.h>
/* EUR field work is still shared with unmodified modules. Use one base
 * symbol for both accesses, since C assumes distinct globals do not alias. */
extern unsigned char data_ov002_022d0f2c[];
int pc_board_music(void) {
    int id;
    memcpy(&id, data_ov002_022d0f2c + 0xd8, sizeof id);
    return id;
}
void pc_set_board_music(int id) {
    memcpy(data_ov002_022d0f2c + 0xd8, &id, sizeof id);
}

extern void func_ov002_022bdb18(PcBoardEffects *owner);
void pc_reset_board_effects(void) {
    func_ov002_022bdb18(&data_ov002_022d28fc);
}
