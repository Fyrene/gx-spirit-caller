#include "mail.h"
#include <stddef.h>

PcMailbox pc_mail;

/* Mail_Get, Mail_TakeNew, Mail_HasUnread and Mail_ClearDayMarks share
 * the EUR ring. Use masks for the three original halfword bitfields. */
enum { DAY_MARK = 1, READ_MARK = 2, ANNOUNCED = 4 };
PcMailEntry *Mail_Get(int age) {
    if ((unsigned)age >= pc_mail.count || pc_mail.count > MAIL_CAPACITY)
        return NULL;
    int index = (pc_mail.next + MAIL_CAPACITY - 1 - age) % MAIL_CAPACITY;
    PcMailEntry *entry = &pc_mail.entries[index];
    return entry->kind ? entry : NULL;
}

int Mail_TakeNew(void) {
    int result = 0;
    PcMailEntry *entry = pc_mail.entries;
    for (int i = 0; i < MAIL_CAPACITY; i++, entry++) {
        if (entry->kind && !(entry->flags & ANNOUNCED)) {
            entry->flags |= ANNOUNCED;
            result = 1;
        }
    }
    return result;
}

int Mail_HasUnread(void) {
    PcMailEntry *entry = pc_mail.entries;
    for (int i = 0; i < MAIL_CAPACITY; i++, entry++)
        if (entry->kind && !(entry->flags & READ_MARK))
            return 1;
    return 0;
}

void Mail_ClearDayMarks(void) {
    PcMailEntry *entry = pc_mail.entries;
    for (int i = 0; i < MAIL_CAPACITY; i++, entry++)
        if (entry->kind)
            entry->flags &= ~DAY_MARK;
}
