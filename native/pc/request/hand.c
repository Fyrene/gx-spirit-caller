#include "request.h"
#include "duel_commands.h"

void Ov002_DiscardHandCardForHandLimit(int player, int index) {
    if (index >= 0)
        Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, 11, index), 0, 14, 1, 2);
}

void func_ov002_021d7a1c(int player, int index) {
    if (index >= 0)
        Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, 11, index), 0, 14, 1, 1);
}

void func_ov002_021d7c40(int player, int index) {
    if (index >= 0)
        Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, 11, index), 0, 14, 0, 1);
}

void Ov002_SendHandCardToGrave(int player, Ov002CardWord *card, int show) {
    Ov002_QueueHandCardDeparture(player, card, show, 14, 0, 0);
}
