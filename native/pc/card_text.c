#include "card_text.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

_Static_assert(offsetof(PcCardText, enabled)==0x24, "card selection flag");
_Static_assert(offsetof(PcCardText, description)==0x30, "shared text prefix");
_Static_assert(offsetof(PcCardText, ticks)==0x30+sizeof(TextState), "native text endpoint");
_Static_assert(offsetof(PcCardText, background)==offsetof(PcCardText, ticks)+4,"layer selector");
_Static_assert(offsetof(PcCardText, foreground)==offsetof(PcCardText, ticks)+8,"layer pair");

PcCardText gCardText;

PcCardText *CardText_GetState(void)
{
    return &gCardText;
}

void CardText_SetView(int mode)
{
    gCardText.mode = mode;
    gCardText.dirty = 1;
}

/* EUR loads one word here. Reading a pointer would also read mode. */
int CardText_IsEnabled(void)
{
    return gCardText.enabled;
}

int CardText_HasMore(void)
{
    return gCardText.active && gCardText.enabled && gCardText.more;
}

int CardText_Update(void)
{
    if (!gCardText.active) return 0;
    ++gCardText.ticks;
    if (gCardText.enabled && ++gCardText.end >= gCardText.width + 96)
        gCardText.end = 0;
    return 1;
}

/* CardText_StartPage.legacy_sp3 clears just the text area in BG tiles. */
void pc_start_page(PcCardText *state, unsigned char *tiles, int next)
{
    memset(tiles + 0x24e0, 0, 0x2d20);
    state->more = next;
    state->phase = 1;
}


/* CardText_DrawPageIndicator, first table of gCardTextPageFramesAndTypes. The indicator spans
 * five columns on each of three rows of a 32-column background. */
void pc_card_indicator(uint16_t *map, int ticks, int enabled)
{
    static const int frames[20] = {
        0,0,0,0,1,2,3,4,5,-1,-1,5,4,3,2,1,0,0,0,0
    };
    int frame = frames[(unsigned)(ticks / 4) % 20];
    for (int y=0; y<3; ++y)
        for (int x=0; x<5; ++x)
            map[19*32 + 27 + y*32 + x] = enabled && frame>=0
                ? (uint16_t)(0x4290 + 15*frame + 5*y + x) : 0;
}

void pc_set_card(PcCardText *s, int card, int language, const PcCardTextRender *render)
{
    if (!s->active) return;
    s->enabled = card > 0;
    if (card == 1) card = 0;
    if (!s->enabled) {
        if (s->id != card) memset(render->map(s->background), 0, 0xc0);
        s->id = card;
        pc_card_indicator(render->map(s->background), s->ticks, 0);
        return;
    }
    if (s->id == card && !s->dirty) return;
    if (!render->language || !render->draw_name || !render->draw_data || !render->start_page) {
        fputs("Unbound selection card page\n", stderr);
        abort();
    }
    render->language(language);
    s->id = card;
    render->draw_name();
    if (s->mode == 1) s->id = 0;
    render->draw_data();
    if (s->mode == 2) s->id = 0;
    render->start_page(0);
    if (s->mode == 1 || s->mode == 2) {
        s->phase = 0;
        s->id = card;
    }
    s->dirty = 0;
}
