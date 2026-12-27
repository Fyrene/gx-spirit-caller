#pragma once
#include <stdint.h>

/* EUR data_02106810 lives directly after Save, in the same backup block. */
enum { MAIL_CAPACITY = 80 };
enum { MAIL_DAY = 1, MAIL_READ = 2, MAIL_LISTED = 4 };
typedef struct {
    uint8_t kind, extra;
    uint16_t detail, flags;
} PcMailEntry;
typedef struct {
    PcMailEntry entries[MAIL_CAPACITY];
    uint16_t count, next;
    uint32_t open[4];
} PcMailbox;
extern PcMailbox pc_mail;
void Mail_ResetOpen(void);
int Mail_TakeNew(void);
int Mail_HasUnread(void);
void Mail_ClearDayMarks(void);
PcMailEntry *Mail_Get(int age);
