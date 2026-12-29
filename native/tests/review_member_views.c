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

#include "battle/move.h"
#include "attack/stats.h"
FIELD(Ov002Player, slots, 0x30, 12 * 20);
FIELD(Ov002Slot, chain, 10, 2);
FIELD(Ov002Duel, nodes, 0x14e4, 256 * 8);
_Alignas(8) char reference_nodes[256 * 8];
/* Independent EUR byte walk, including the low nibble at +2. */
static int eur_count(int node, int id, int kind) {
    int count = 0;
    while (node) {
        u16 row[4];
        memcpy(row, reference_nodes + node * 8, 8);
        int k = row[1] & 15;
        if (k < 6 && row[0] == id && k == kind) count++;
        node = row[3];
    }
    return count;
}
extern int Ov002_CountEffectNodesByKind(int, int, int);
extern int Ov002_CountSlotEffectsByKind(int, int, int, int);
extern int Ov002_CountSlotEffectsByValue(int, int, int, int);

static int nodes(void) {
    for (int i = 1; i < 256; ++i) {
        u16 parts[4] = {4007 + i % 7, 0xfff0 | (i & 15), 200 + i % 5, (i + 1) & 255};
        memcpy(reference_nodes + i * 8, parts, 8);
    }
    unsigned char *base = (void *)&gOv002_Duel;
    memcpy(base + 0x14e4, reference_nodes, sizeof reference_nodes);
    for (int i = 0; i < 256; ++i)
        for (int id = 4006; id <= 4014; id++)
            for (int k = -1; k <= 16; k++)
                if (eur_count(i,id,k) != Ov002_CountEffectNodesByKind(i,id,k)) return 4;
    for (int i = 0; i < 24; ++i) {
        u16 index = i == 23 ? 255 : 1 + i * 10;
        memcpy(base + 0x3a + i / 12 * 0x868 + i % 12 * 20, &index, 2);
    }
    for (int p = 0; p < 4; ++p) for (int s = 0; s < 12; ++s) {
        int i = (p & 1) * 12 + s;
        int n = i == 23 ? 255 : 1 + i * 10;
        for (int id = 4006; id <= 4014; ++id) {
            for (int k = -1; k <= 16; ++k)
                if (Ov002_CountSlotEffectsByKind(p,s,id,k) != eur_count(n,id,k)) return 5;
            for (int v = 199; v <= 205; ++v) {
                int count = 0;
                for (int j = n; j < 256; ++j)
                    count += (j & 15) < 6 && 4007 + j % 7 == id && 200 + j % 5 == v;
                if (Ov002_CountSlotEffectsByValue(p,s,id,v) != count) return 6;
            }
        }
    }
    return 0;
}

#include "review_requests.inc"

extern int gOv002_CardListCards[];
int main(void) {
    for (unsigned i = 0; i <= 65535; i++) {
        PcAiCard card = {.location = i};
        if (card.side != (i & 1)) return 1;
        if (card.slot != ((i >> 1) & 31) || card.flag14 != ((i >> 14) & 1)) return 7;
        u16 parts[3] = {0x13af, i, ~i};
        Card021c1e44 prefix;
        memcpy(&prefix, parts, sizeof prefix);
        if (prefix.f0 != parts[0] || prefix.flag0 != card.side || prefix.field != card.slot ||
            prefix.flag14 != card.flag14 || prefix.flag4 != ((~i >> 4) & 1)) return 8;
        u32 bits = (i & 8191) | (((i >> 13) & 1) << 13) | (((i >> 3) & 255) << 22);
        Ov002CardWord word;
        memcpy(&word, &bits, sizeof word);
        if (word.id != (i & 8191) || word.index != ((i >> 3) & 255) ||
            word.player != ((i >> 13) & 1)) return 9;
    }
    for (int i = 0; i < 256; i++) {
        gOv002_CardList = (PcListState){3, 5, -1, 256};
        Ov002_SetChosenListIndex(i);
        PcListState expect = {3, 5, i, 256};
        if (memcmp(&expect, &gOv002_CardList, sizeof expect) ||
            Ov002_GetChosenListCard() != &gOv002_CardListCards[i]) return 2;
    }
    BoardMessage board;
    unsigned char want[sizeof board];
    memset(&board, 0x5a, sizeof board);
    memcpy(want, &board, sizeof want);
    for (int id = 4007; id <= 7046; id++) {
        memcpy(want + 0xc5c + 8, &id, 4);
        if (Ov002_SetDuelEffectCard(&board, id) != 1 || memcmp(want, &board, sizeof board)) return 3;
    }
    int result = nodes();
    if (!result) result = requests();
    if (result) return result;
    puts("256 chain heads, 24 slots on two sides, 65536 packed views");
    puts("member views: 65536 location masks, 256 indices and 3040 message writes");
    return 0;
}
