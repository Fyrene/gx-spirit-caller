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
