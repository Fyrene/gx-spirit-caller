#include "card_text.h"

extern int Sound_PlayEffect(int id, int channel, int volume, int flags);

void CardText_TurnPage(void)
{
    if (CardText_HasMore() && !gCardText.phase) {
        CardText_StartPage(1);
        Sound_PlayEffect(0x35, -1, 0, 1);
    }
}
