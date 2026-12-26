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
_Static_assert(sizeof(BoardMessage)==3464,"message initialization span");
_Static_assert(sizeof(PcBoardEffects)==264,"native effect slots and cursor");
