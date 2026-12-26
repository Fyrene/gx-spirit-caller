#include "game/scene2d.h"
#include "card_text.h"

extern void *func_0201d4b4(int layer);
extern void CardText_DrawName(void);
extern void CardText_DrawData(void);

void func_0202d1d8(int enabled)
{
    pc_card_indicator(func_0201d4b4(gCardText.background), gCardText.ticks, enabled);
}

void CardText_SetCard(int card)
{
    static const PcCardTextRender render = {
        .map = func_0201d4b4,
#ifdef GX_DIRECT
        .language = Text_SetLanguage,
        .draw_name = CardText_DrawName,
        .draw_data = CardText_DrawData,
        .start_page = CardText_StartPage,
#endif
    };
    pc_set_card(&gCardText, card, gSave.language, &render);
}
