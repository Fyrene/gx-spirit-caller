#pragma once
#include <stdint.h>

/* EUR data_02106810 lives directly after Save, in the same backup block. */
enum { MAIL_CAPACITY = 80 };
typedef struct {
    uint8_t kind, extra;
    uint16_t detail, flags;
} PcMailEntry;
typedef struct {
    PcMailEntry entries[MAIL_CAPACITY];
    uint16_t count, next;
} PcMailbox;
extern PcMailbox pc_mail;
int Mail_TakeNew(void);
int Mail_HasUnread(void);
void Mail_ClearDayMarks(void);
PcMailEntry *Mail_Get(int age);
