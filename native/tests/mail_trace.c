#include "list/mail.h"
#include "scanout.h"
#include <stdio.h>

static unsigned fingerprint(const PcScreen *screen) {
    unsigned hash = 2166136261u;
    for (int y = 0; y < 192; y++)
        for (int x = 0; x < 256; x++)
            hash = (hash ^ screen->pixel[y][x]) * 16777619u;
    return hash;
}

#include "pda/game/ov019_core.h"
void trace_pda(int tick) {
    const PcDisplay *image = pc_visible_display();
    const DuelistList *list = &gOv019_List;
    int index = list->top + list->cursor;
    const ListEntry *entry = (unsigned)index < (unsigned)list->count ? list->entries + index : NULL;
    fprintf(stderr, "pda %d %d %d %d %d %d %d %d %d %d %d %08x %08x\n",
            tick, gOv019_SceneState.step, list->state, list->count, list->button,
            gOv019_Info.duelist, gOv019_Info.x, entry ? entry->showPlace : 0,
            entry ? entry->place : 0, gSharedState.goalDuelist, gOv019_Dialog.visible,
            fingerprint(&image->upper), fingerprint(&image->lower));
}

#include "academy/lessons/view.h"
void trace_lesson(int tick, int mode) {
    const PcDisplay *image = pc_visible_display();
    PcLessonView v = mode == 26 ? pc_tutorial_view() : pc_puzzle_view();
    fprintf(stderr, "lesson %d %d %d %d %d %d %d %d %08x %08x\n", tick, mode,
            v.page, v.row, v.chosen, v.position, v.extent, v.weight,
            fingerprint(&image->upper), fingerprint(&image->lower));
}

void trace_mail(int tick, int mode) {
    const PcDisplay *image = pc_visible_display();
    const PcMailList *screen = &pc_mail_list;
    if (mode == 6 && tick % 10) return;
    fprintf(stderr, "mail %d %d %d %d %d %d %u %08x %08x",
            tick, mode, mode == 30 ? screen->page : (int)gSharedState.result,
            mode == 30 ? screen->cursor.row : (int)gSharedState.choice,
            screen->picture.y, screen->picture.height, pc_mail.count,
            fingerprint(&image->upper), fingerprint(&image->lower));
    for (int i = 0; i < pc_mail.count; i++) {
        const PcMailEntry *mail = Mail_Get(i);
        fprintf(stderr, " %u/%u", mail->kind, mail->flags);
    }
    fputc('\n', stderr);
}
