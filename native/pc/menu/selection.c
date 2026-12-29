#include "menu.h"
#include "font.h"
#include "dialog_text.h"
#include <nitro/g2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern char gOv002_HandPromptIndexFormat[], gOv002_TypeChoiceFormat[], gOv002_AttributeChoiceTextFormat[], gOv002_DisabledChoiceFormat[];
extern char *Card_GetTypeName(int), *Card_GetAttributeName(int);
extern int Ov002_GetListSelectionLimit(void), Ov002_GetVisibleListCardId(int);

static void select_card(PcMenu *m, int i) {
    m->choice = Ov002_GetDisplayedListCardId(m, i);
    if (!m->choice)
        m->choice = 1;
    m->index = i;
    if (i < m->scroll || i >= m->scroll + 6) {
        m->scroll = i < m->scroll ? i : i - 5;
        pc_menu_slider(m)->position = m->scroll;
        Ov002_DrawListCardDetails(m);
    }
    if (Ov002_GetListSelectionLimit() > 1 || m->mode == -0x48) {
        int marked = Ov002_GetDisplayedListSelectionOrder(m, i) > 0;
        m->buttons[1].f0 = !marked;
        m->buttons[2].f0 = marked;
        m->buttons[1].state = m->buttons[2].state = 0;
    }
}

void Ov002_DrawDialogChoice(PcMenu *m, int i) {
    if (m->mode < 0) {
        select_card(m, i);
        return;
    }
    int row = m->row, tile = row * 26 + 1, top = row, col = 3, width = 26, height = 2, x = 0, y = 2;
    switch (m->mode) {
    case 5:
        tile += 184;
        top += 4;
        break;
    case 6:
        tile += 72;
        top += 2;
        break;
    case 3:
    case 10:
    case 12:
        break;
    default:
        return;
    }
    if ((unsigned)row > 18)
        abort();
    char *pixels = (char *)G2S_GetBG2CharPtr() + tile * 64;
    u16 *map = G2S_GetBG2ScrPtr() + 32 * top;
    memset(pixels, 0, (18 - row) * 26 * 64);
    memset(map, 0, (18 - row) * 32 * sizeof *map);
    char text[512], temp[512];
    int n;
    switch (m->mode) {
    case 12:
        n = snprintf(text, sizeof text, gOv002_HandPromptIndexFormat, i);
        height = 18;
        x = 104;
        y = 4;
        col += 32;
        break;
    case 5:
        n = snprintf(text, sizeof text, gOv002_TypeChoiceFormat, Card_GetTypeName(i + 1));
        break;
    case 6:
        n = snprintf(text, sizeof text, gOv002_AttributeChoiceTextFormat, 4 - 3 * Ov002_IsDialogChoiceEnabled(m, i),
                     Card_GetAttributeName(i + 1));
        break;
    case 10:
        memcpy(text, "@1", 2);
        n = snprintf(text + 2, sizeof text - 2, DialogText_Get((u16)m->bits), i);
        if (n < 0 || (size_t)n >= sizeof text - 2)
            abort();
        col = 12;
        break;
    case 3: {
        int id = Ov002_GetVisibleListCardId(i);
        if (!id)
            return;
        if (!Ov002_IsDialogChoiceEnabled(m, i)) {
            pc_menu_plain_text(temp, sizeof temp, DialogText_Get(id));
            n = snprintf(text, sizeof text, gOv002_DisabledChoiceFormat, temp);
        } else
            n = snprintf(text, sizeof text, "%s", DialogText_Get(id));
        width = 24;
        height = 18;
        y = 5;
        col = 68;
        break;
    }
    default:
        abort();
    }
    if (n < 0 || (size_t)n >= sizeof text)
        abort();
    Text_InitArea(&gTextState, width, height);
    if (m->mode == 5 || m->mode == 6)
        x = 104 - Text_GetWidth(text, 12) / 2;
    if (m->mode == 10 || m->mode == 12)
        Text_DrawMixed8bppWithPalette(&gTextState, text, pixels, x, y, 12);
    else
        Text_Draw8bppWithPalette(&gTextState, text, pixels, x, y, 12);
    Text_WriteMap(&gTextState, map + col, tile, 0);
    if (m->mode == 12) {
        map[46] = 0x2281;
        map[47] = 0x2282;
        map[78] = 0x2283;
        map[79] = 0x2284;
    }
}
