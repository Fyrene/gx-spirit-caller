#include "map_schedule.h"
#include <stdlib.h>

PcMailbox pc_mailbox;
_Static_assert(sizeof(PcMailEvent) == 6 && sizeof(PcMailbox) == 500, "EUR mail ring");

int PlayerTitle_IsUnlocked(int title) {
    if ((unsigned)title >= 64)
        abort();
    return gSave.titles[title / 32] & (1u << (title % 32));
}

void PlayerTitle_Unlock(int title) {
    if (PlayerTitle_IsUnlocked(title))
        return;
    gSave.titles[title / 32] |= 1u << (title % 32);
    gSave.newTitle = 1;
}

void Mail_Add(int id, int value) {
    PcMailbox *mail = &pc_mailbox;
    if ((unsigned)id >= 128 || mail->index >= 80)
        abort();
    u32 mask = 1u << (id & 31);
    if (!(mail->open[id >> 5] & mask))
        return;
    PcMailEvent *event = &mail->events[mail->index];
    event->id = id;
    event->day = SYSTEM_WORK()->day;
    event->age = 0;
    event->fresh = id != 0x79;
    event->read = event->special = id == 0x79;
    event->value = value;
    if (mail->count < 80)
        ++mail->count;
    mail->index = (mail->index + 1) % 80;
    mail->open[id >> 5] &= ~mask;
    if (PlayerTitle_IsUnlocked(10))
        return;
    for (int i = 0; i < 4; ++i)
        if (mail->open[i])
            return;
    PlayerTitle_Unlock(10);
}

void Mail_SendSpecial(int entry) {
    static const u16 ids[] = {109,110,111,112,113,114,115,116,117,118,119,121};
    static const u16 values[] = {24,24,24,1,31,31,24,24,30,1,0,4};
    if ((unsigned)entry >= 12)
        abort();
    Mail_Add(ids[entry], values[entry]);
}
