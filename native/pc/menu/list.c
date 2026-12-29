#include "menu.h"
#include "card_list.h"
#include "dialog_text.h"
#include <stdlib.h>
#include <stdio.h>
extern int gOv002_DuelInfo[];
extern int Ov002_GetListSelectionLimit(void), Ov002_GetCardListCount(void), Ov002_GetDialogTop(PcMenu *);

/* 022ac2fc up to the focus transition. The heading can be a file pointer
 * or formatted on the stack. Opening consumes it synchronously. */
void pc_open_list(PcMenu *m, int kind) {
    char buf[256];
    const char *text;
    if (kind < 5) {
        int away = gOv002_CardList.player == (gOv002_DuelInfo[1] ^ 1);
        text = DialogText_Get(0x246 + 2 * (kind - 1) + away);
    } else if (kind == 5)
        text = DialogText_Get(0x24e);
    else if ((kind >= 8 && kind <= 0x26) || (kind >= 0x29 && kind <= 0x47)) {
        int n = snprintf(buf, sizeof buf, DialogText_Get(kind <= 0x26 ? 0x250 : 0x251),
                         Ov002_GetListSelectionLimit());
        if (n < 0 || (size_t)n >= sizeof buf)
            abort();
        text = buf;
    } else
        text = DialogText_Get(kind == 0x48 ? 0x252 : 0x24f);
    Ov002_OpenDialog(m, -kind, (uintptr_t)text, 0);
    Ov002_BuildCardListIndices(m);
    m->scroll = 0;
    m->count = Ov002_GetCardListCount();
    m->cursor = m->sort = 0;
    Ov002_DrawDialogFrame(m, m->sort);
    Ov002_SortCardList(m, 0);
    if (kind <= 5) {
        Ov002_InitDialogButton(m->buttons, 14, 16, 1, 0xac40, 0);
        m->options = 1;
        m->selection = m->cancel = 0;
    } else if (Ov002_GetListSelectionLimit() > 1 || kind == 0x48) {
        Ov002_InitDialogButton(m->buttons + 1, 10, 16, 14, 0xa040, 0);
        Ov002_InitDialogButton(m->buttons + 2, 10, 16, 13, 0xac40, 0);
        Ov002_InitDialogButton(m->buttons, 18, 16, 11, 0xb840, 0);
        m->buttons[2].f0 = m->buttons[2].state = 0;
        m->options = 3;
        m->selection = 0;
    } else {
        Ov002_InitDialogButton(m->buttons, 14, 16, 10, 0xac40, 0);
        m->options = 1;
        m->selection = 0;
    }
    if (Ov002_GetCardListCount() > 6) {
        PcSliderState *s = pc_menu_slider(m);
        if (s->active != 1) {
            s->active = 1;
            s->selected = -1;
        }
        s->x = 32;
        s->y = Ov002_GetDialogTop(m) + 105;
        s->extent = 22;
        s->offset = 24;
        s->min = 24;
        s->max = 144;
        s->page = 6;
        s->enabled = 1;
        s->start = 0;
        s->end = Ov002_GetCardListCount() - 6;
        s->selected = -1;
    }
}
