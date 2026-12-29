#include "reply.h"
#include "duel_commands.h"
void Ov002_SendShortLinkMessage(int, int, int, int);
int pc_continue_reply(LegacyEvents *e, Ov002Duel *d) {
    switch (e->reply_step) {
    case 2:
        if (d->dialogResult == 0) {
            Ov002_SendShortLinkMessage(0x10, 0, 0, 0);
            e->reactions.count = 0;
            return 1;
        }
        e->reply_step++;
        d->selectionDone = 0;
        return 0;
    case 3:
        if (e->reply_chain != 0)
            Ov002_StartLocalSelection(5);
        else
            Ov002_StartLocalSelection(4);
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
            Ov002_SendShortLinkMessage(0x11, (unsigned short)d->selectedPlayer,
                                (unsigned short)d->selectedArea, (unsigned short)d->selectedIndex);
        else
            Ov002_SendShortLinkMessage(0xe, (unsigned short)d->selectedPlayer, (unsigned short)d->selectedArea,
                                (unsigned short)d->selectedIndex);
        return 1;
    }
    return 1;
}
