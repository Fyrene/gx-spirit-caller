#include "reply.h"
#include "duel_commands.h"
void func_ov002_021b1458(int, int, int, int);
int pc_continue_reply(LegacyEvents *e, Ov002Duel *d) {
    switch (e->reply_step) {
    case 2:
        if (d->dialogResult == 0) {
            func_ov002_021b1458(0x10, 0, 0, 0);
            e->reactions.count = 0;
            return 1;
        }
        e->reply_step++;
        d->selectionDone = 0;
        return 0;
    case 3:
        if (e->reply_chain != 0)
            func_ov002_022592b8(5);
        else
            func_ov002_022592b8(4);
        e->reply_step++;
        return 0;
    case 4:
        if (d->selectionDone == 0) {
            e->reply_step = 5;
            return 0;
        }
        if (d->selectedAction != 3) {
            d->actionRunning = 1;
            e->reply_step--;
            return 0;
        }
        d->selectionDone = 0;
        e->reply_step = 10;
        return 0;
    case 10:
        if (e->reply_chain != 0)
            func_ov002_021b1458(0x11, (unsigned short)d->selectedPlayer,
                                (unsigned short)d->selectedArea, (unsigned short)d->selectedIndex);
        else
            func_ov002_021b1458(0xe, (unsigned short)d->selectedPlayer, (unsigned short)d->selectedArea,
                                (unsigned short)d->selectedIndex);
        return 1;
    }
    return 1;
}
