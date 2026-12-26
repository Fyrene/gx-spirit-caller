#include "card_text.h"
#include <stddef.h>
#include <string.h>

_Static_assert(offsetof(PcCardText, enabled)==0x24, "card selection flag");
_Static_assert(offsetof(PcCardText, ticks)==0x64, "tile animation");
_Static_assert(offsetof(PcCardText, background)==0x68, "layer selector");
_Static_assert(sizeof(PcCardText)==0x70, "legacy text state consumers");

PcCardText gCardText;

PcCardText *CardText_GetState(void)
{
    return &gCardText;
}

void func_0202cc8c(int mode)
{
    gCardText.mode = mode;
    gCardText.dirty = 1;
}

/* EUR loads one word here. Reading a pointer would also read mode. */
int func_0202c9a0(void)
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
