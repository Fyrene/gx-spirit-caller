#include "menu.h"
#include "font.h"
#include "dialog_text.h"
#include <nitro/g2.h>
#include <stdlib.h>
#include <string.h>
extern int Ov002_GetVisibleListCardId(int);

void Ov002_DrawDialogText(PcMenu *m, uintptr_t text) {
    char *base = G2S_GetBG2CharPtr();
    gTextState.y = 0;
    if (text) {
        char *s = text <= 65535 ? DialogText_Get((int)text) : (char *)text;
        if (m->mode < 0) {
            Text_InitArea(&gTextState, 26, 2);
            memset(base + 64, 0, 0x680);
            Text_DrawWithOutline(&gTextState, s, base + 64, 4, 1, 12);
            Text_WriteMap(&gTextState, G2S_GetBG2ScrPtr() + 35, 2, 0);
        } else {
            Text_InitArea(&gTextState, 26, 18);
            memset(base + 64, 0, 0x7500);
            Text_Draw8bppWithPalette(&gTextState, s, base + 64, 0, 0, 12);
            Text_WriteMap(&gTextState, G2S_GetBG2ScrPtr() + 35, 1, 0);
        }
    }
    m->row = ((unsigned)(gTextState.y + 20) >> 3) + 1;
}

/* 0229cfa0 accepts both a message number and resolved text. Keep that
 * distinction in the caller so no native address is classified by bits. */
void pc_menu_plain_text(char *out, size_t size, const char *text) {
    if (!size)
        abort();
    while (text && *text) {
        if (text[0] == '@' && text[1] >= '0' && text[1] <= '9')
            text += 2;
        else {
            if (size <= 1)
                abort();
            *out++ = *text++;
            size--;
        }
    }
    *out = 0;
}
int Ov002_MeasureLongestReply(PcMenu *m) {
    char plain[256];
    size_t length = 0;
    int best = 0;
    for (int i = 0; i < m->count; i++) {
        int id = Ov002_GetVisibleListCardId(i);
        if (id) {
            pc_menu_plain_text(plain, sizeof plain, DialogText_Get(id));
            size_t n = strlen(plain);
            if (n > length) {
                length = n;
                best = id;
            }
        }
    }
    if ((unsigned)m->row > 18)
        abort();
    char *base = G2S_GetBG2CharPtr();
    Text_InitArea(&gTextState, 24, 18);
    Text_Draw8bppWithPalette(&gTextState, DialogText_Get(best), base + 64 * (m->row * 32 + 1), 0, 4, 12);
    return ((gTextState.y + 7 + 12 * (gTextState.x != 0)) >> 3) - 1;
}
