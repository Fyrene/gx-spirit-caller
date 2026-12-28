#include "deck/game/ov006_core.h"
#include "story_scene.h"
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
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
    RecipePage *r = &gOv006_RecipePage;
    fprintf(stderr, "recipe %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
            tick, pc_deck_editor_step(), p->cursorOnList, p->buttonPlace, r->step,
            r->ready, r->column, r->row, r->purpose, r->request.kind, r->isClosing,
            IsDialogOpen(dialog) ? dialog->number : -1, dialog->answer);
}

void trace_card_menus(int tick, int mode) {
    const ListPage *list = &gOv006_ListPage;
    const PackPage *pack = &gOv006_PackPage;
    const RecipePage *recipe = &gOv006_RecipePage;
    const u16 *counts = gOv006_CardStore.amounts;
    /* Pre-step on PC corresponds to the preceding post-step EUR sample. */
    if (tick==1011 && getenv("GX_TEST_MENU_STORE")) {
        _Static_assert(offsetof(CardStore,readingIndex)==0xca88,"EUR store prefix");
        const unsigned char *data=(const unsigned char *)&gOv006_CardStore;
        static char hex[2*0xca88+1];
        const char digits[]="0123456789abcdef";
        for (size_t i=0;i<0xca88;i++) {
            hex[2*i]=digits[data[i]>>4];
            hex[2*i+1]=digits[data[i]&15];
        }
        fprintf(stderr,"menustore %s\n",hex);
    }
    fprintf(stderr, "lists %d %d %d %d %d %d %d %d %d %d %d %d %d\n",
            tick, mode, recipe->ready, recipe->kind, pack->ready, pack->pack,
            list->ready, list->mode, list->list, counts[0], counts[1], counts[2], counts[3]);
}
