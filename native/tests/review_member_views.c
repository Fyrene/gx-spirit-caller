#include "battle/ai.h"
#include "board_message.h"
#include "card_focus.h"
#include "card_list.h"
#include "field_menu.h"
#include "life_hud.h"
#include "menu/menu.h"
#include <stdio.h>
#include <string.h>

#define FIELD(T, member, offset, width) \
    _Static_assert(offsetof(T, member) == (offset) && sizeof(((T *)0)->member) == (width), #member)
FIELD(PcListState, index, 8, 4);
FIELD(PcAiCard, location, 2, 2);
FIELD(PcMenuButton, x, 12, 4);
FIELD(PcMenuButton, y, 16, 4);
FIELD(PcMenuPoint, x, 0, 4);
FIELD(PcMenuPoint, y, 4, 4);
FIELD(PcFieldMenu, phase, 0x620, 4);
FIELD(PcFieldMenu, unk630, 0x630, 4);
FIELD(PcFieldMenu, unk634, 0x634, 4);
FIELD(PcLifeHud, visible, 4, 4);
FIELD(PcLifeHud, first, 12, 4);
FIELD(PcCardFocus, script, 0, 8);
FIELD(PcCardFocus, texture, 8, 4);
FIELD(BoardMessage, scripts, 0, 16);
FIELD(BoardMessage, card_id, 0xc5c + 8, 4);

extern int data_ov002_022cdc88[];
int main(void) {
    for (unsigned i = 0; i <= 65535; i++) {
        PcAiCard card = {.location = i};
        if (card.side != (i & 1)) return 1;
    }
    for (int i = 0; i < 256; i++) {
        data_ov002_022cdc78 = (PcListState){3, 5, -1, 256};
        func_ov002_021afb64(i);
        PcListState expect = {3, 5, i, 256};
        if (memcmp(&expect, &data_ov002_022cdc78, sizeof expect) ||
            Ov002_GetChosenListCard() != &data_ov002_022cdc88[i]) return 2;
    }
    BoardMessage board;
    unsigned char want[sizeof board];
    memset(&board, 0x5a, sizeof board);
    memcpy(want, &board, sizeof want);
    for (int id = 4007; id <= 7046; id++) {
        memcpy(want + 0xc5c + 8, &id, 4);
        if (func_ov002_022b8424(&board, id) != 1 || memcmp(want, &board, sizeof board)) return 3;
    }
    puts("member views: 65536 location masks, 256 indices and 3040 message writes");
    return 0;
}
