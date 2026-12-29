#include "card_text.h"

extern int Link_GetKind(void);
extern void *func_0201d530(int layer);

void CardText_Init(int background, int foreground)
{
    gCardText.background = background;
    gCardText.foreground = foreground;
    CardText_SetView(0);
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
