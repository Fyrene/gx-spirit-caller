#include "request.h"
#include "duel_commands.h"

void Ov002_DiscardHandCardForHandLimit(int player, int index) {
    if (index < 0)
        return;
    Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, 0xB, index), 0, 0xE, 1, 2);
}

void Ov002_DiscardHandCardAsCost(int player, int index) {
    if (index < 0)
        return;
    Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, 0xB, index), 0, 0xE, 1, 1);
}

void Ov002_SendHandCardAsCost(int player, int index) {
    if (index < 0)
        return;
    Ov002_QueueHandCardDeparture(player, Ov002_GetCardWord(player, 0xB, index), 0, 0xE, 0, 1);
}

void Ov002_SendHandCardToGrave(int player, Ov002CardWord *card, int show) {
    Ov002_QueueHandCardDeparture(player, card, show, 14, 0, 0);
}
