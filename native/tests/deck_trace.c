#include "deck/game/ov006_core.h"
#include "story_scene.h"
#include <stdio.h>
#include <string.h>

void trace_deck(int tick) {
    ListPage *p = &gOv006_ListPage;
    Popup *menu = &data_ov006_0225df3c;
    Dialog *dialog = &gOv006_Dialog;
    ListView *v = &p->views[p->list];
    u32 related, counts[2];
    memcpy(&related, v->hasRelated, sizeof related);
    memcpy(counts, gOv006_CardStore.amounts, sizeof counts);
    fprintf(stderr, "deck %d %d %d %d %d %d %d %d %d %d %u %u %u %u %d %d %d %d %d %d\n",
        tick, pc_deck_editor_step(), p->step, p->ready, p->list, v->column, v->row, v->first,
        v->count, v->rows, related, v->pictures | (v->scrolls << 1), counts[0], counts[1],
        IsPopupOpen(menu) ? menu->menu : -1, menu->column, menu->row, menu->card,
        IsDialogOpen(dialog) ? dialog->number : -1, dialog->answer);
}
