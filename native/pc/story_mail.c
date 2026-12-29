#include "map_schedule.h"
#include <stdlib.h>

/* Mail_ResetOpen, initial event mask from EUR gMailInitialOpenMask. */
void Mail_ResetOpen(void) {
    const uint32_t open[] = {0x0e7fff7e, 0xdf82100f, 0x03c39fff, 0x02ffe084};
    for (unsigned i = 0; i < 4; ++i)
        pc_mail.open[i] = open[i];
}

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
    PcMailbox *mail = &pc_mail;
    if ((unsigned)id >= 128 || mail->next >= MAIL_CAPACITY)
        abort();
    u32 mask = 1u << (id & 31);
    if (!(mail->open[id >> 5] & mask))
        return;
    PcMailEntry *event = &mail->entries[mail->next];
    event->kind = id;
    event->detail = SYSTEM_WORK()->day;
    event->extra = 0;
    event->flags = (event->flags & 0xfc00) | ((value & 127) << 3) | (id == 0x79 ? 6 : 1);
    if (mail->count < MAIL_CAPACITY)
        ++mail->count;
    mail->next = (mail->next + 1) % MAIL_CAPACITY;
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
