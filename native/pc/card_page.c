#include "card_text.h"

extern int Link_GetKind(void);
extern void *func_0201d530(int layer);
extern int Sound_PlayEffect(int id, int channel, int volume, int flags);

void CardText_Init(int background, int foreground)
{
    gCardText.background = background;
    gCardText.foreground = foreground;
    func_0202cc8c(0);
    CardText_SetVisible(0);
    gCardText.id = -1;
    gCardText.more = 0;
    gCardText.phase = 0;
    gCardText.start = Link_GetKind() ? 240 : 256;
}

void CardText_StartPage(int next)
{
    pc_start_page(&gCardText, func_0201d530(gCardText.foreground), next);
}

void CardText_TurnPage(void)
{
    if (CardText_HasMore() && !gCardText.phase) {
        CardText_StartPage(1);
        Sound_PlayEffect(0x35, -1, 0, 1);
    }
}
