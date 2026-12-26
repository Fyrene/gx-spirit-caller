#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
/* func_ov002_02275c28: let the player pick two or three cards, one at a time, and then apply the effect
 * to all of them at once. The answer to each request is kept in the selection's list. */
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

#include "battle/move.h"
extern u32 Ov002_MoveSlotsByEffect(Card021c1e44 *, u32, int, int);
extern int data_ov002_022cd744[];

extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02275ab4(int player, int arg1, int arg2);

int func_ov002_02275c28(void) {
    switch (data_ov002_022cd300.phase) {
    case 0:
        data_ov002_022cd300.count = 0;
        func_ov002_021ae400(data_ov002_022cd300.player, 0x3a);
        /* fall through */
    case 2:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            Ov002_AiPickTarget(data_ov002_022cd300.player, data_ov002_022cd300.card,
                               func_ov002_02275ab4);
        else
            func_ov002_022592ec(pc_request_reference(func_ov002_02275ab4));
        data_ov002_022cd300.phase = 1;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int limit;
            data_ov002_022cd300.list[data_ov002_022cd300.count++] =
                (u8)data_ov002_022cf16c.selectedPlayer |
                ((u8)(data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex) << 8);
            switch (data_ov002_022cd300.card) {
            case 0x19c8:
                limit = 2;
                break;
            default:
                limit = 3;
                break;
            }
            if (data_ov002_022cd300.count >= limit) {
                data_ov002_022cd300.phase = 10;
                return 0;
            }
            data_ov002_022cd300.phase++;
            return 0;
        }
        return -1;
    case 10: {
        Card021c1e44 card = {0};
        int i;
        u32 mask = 0;
        card.flag0 = data_ov002_022cd300.player;
        for (i = 0; i < data_ov002_022cd300.count; i++) {
            u16 key = data_ov002_022cd300.list[i];
            mask |= 1u << ((u8)(key >> 8) + ((u8)key << 4));
        }
        Ov002_MoveSlotsByEffect(&card, mask, 14, 0);
        data_ov002_022cd300.count = 0;
        data_ov002_022cd300.phase++;
        return 0;
    }
    case 11:
        return 1;
    }
    return 0;
}
