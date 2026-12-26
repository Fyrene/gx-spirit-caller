/* Ov002_DiscardHandCard. The owner is an integer and the card is a
 * pointer throughout, even when the host uses 64-bit addresses. */
#include "duel_commands.h"

void Ov002_DiscardHandCard(int player, int index, int show)
{
    if (index < 0)
        return;
    Ov002CardWord *card = Ov002_GetCardWord(player, 11, index);
    Ov002_QueueHandCardDeparture(player, card, show != 0, 14, 1, 0);
}
