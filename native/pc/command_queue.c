/* Ov002_RunCommandQueue. The header and each waiting item occupy eight
 * bytes. Move the remaining entries without pointer-to-integer casts. */
#include "command_queue.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

extern int Ov002_IsScreenCommandBusy(int command);
extern void Ov002_DispatchCommand(void);
extern void func_ov002_021b085c(int arg);

static _Noreturn void missing_link(void)
{
    fputs("Unbound duel command transport\n", stderr);
    abort();
}

int pc_run_queue(Ov002Duel *duel, PcCommandQueue *queue, u8 *flags, int mode,
                 const PcCommandLink *link)
{
    enum { RECEIVE = 4, BUSY = 8 };
    if (Ov002_IsScreenCommandBusy(0)) return 1;
    if (duel->linked && (*flags & RECEIVE)) {
        if (!link || !link->receive) missing_link();
        return link->receive();
    }
    switch (duel->commandState) {
    case 0:
        if (!queue->count) return 0;
        queue->current = queue->entries[0];
        --queue->count;
        memmove(queue->entries, queue->entries + 1, queue->count * sizeof(PcCommand));
        *flags |= BUSY;
        queue->active = 1;
        if (duel->linked) {
            if (!link || !link->send) missing_link();
            link->send(7, -1, &queue->current, sizeof(PcCommand));
            *flags &= ~BUSY;
        }
        queue->next = 0;
        queue->other = 0;
        ++duel->commandState;
        /* fall through */
    case 1:
        Ov002_DispatchCommand();
        if (queue->active) return 1;
        ++duel->commandState;
        /* fall through */
    case 2:
        if (!(*flags & BUSY)) return 1;
        duel->commandState = 0;
        if (queue->count) return 1;
        if (mode == 3 && !queue->active) {
            func_ov002_021b085c(0);
            return 1;
        }
        return 0;
    }
    return 0;
}
