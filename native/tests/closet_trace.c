#include "list/game/ov005_core.h"
#include "closet/game/ov017_core.h"
#include "scanout.h"
#include <stdio.h>

void trace_closet(int tick) {
    ClosetMenu *menu = &gOv017_Menu;
    ClosetPlayer *player = &gOv017_Player;
    ChoiceList *list = &gOv017_List;
    fprintf(stderr, "closet %d %d %d %d %d %d %d %u %d %d %d %d %d %d %d %08x\n", tick,
            gOv017_SceneState.step, menu->state, menu->page, menu->button,
            gOv017_Dialog.visible, list->state, (unsigned)list->kind, list->count,
            list->cursor, list->chosen, player->clothes, player->disk, player->spirit,
            player->title, (unsigned)gSave.looks);
}
