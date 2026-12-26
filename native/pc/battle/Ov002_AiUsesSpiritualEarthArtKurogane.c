#include "ai.h"
extern int Card_GetLevel(unsigned int val);

int Ov002_AiUsesSpiritualEarthArtKurogane(PcAiCard *player, PcAiCard *other) {
    (void)other;
    int i;
    for (i = 0; i <= 4; i++) {
        int bit0 = player->side;
        if (Ov002_EffectFitsSlot(player, bit0, i)) {
            unsigned int bit = (player->side) & 1;
            unsigned int flags = data_ov002_022cf16c.players[bit].slots[i].flags;
            if (((flags >> 0x16) & 1) + ((flags >> 0x17) & 1)) {
                if (Card_GetLevel(data_ov002_022cf16c.players[bit].slots[i].card.id) <= 4) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
