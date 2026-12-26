#include "dispatch.h"
struct node;
extern u16 Ov002_GetTargetSlot(struct node *, int);
int func_ov002_021c2798(int player, int slot, unsigned side, unsigned source) {
    u16 key = (u8)player | ((u8)slot << 8);
    for (int i = data_ov002_022ce288.depth - 1; i >= 0; i--) {
        PcTrigger *card = &data_ov002_022ce288.entries[32 + i];
        if (card->side == side && card->slot == source)
            for (int j = 0; j < card->target_count; j++)
                if (key == Ov002_GetTargetSlot((struct node *)card, j))
                    return 1;
    }
    return 0;
}
