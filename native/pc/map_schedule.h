#pragma once
#include "game/ov011_core.h"

typedef struct {
    short start, end;
    u8 categories[16];
} Schedule;

extern Schedule data_020b6ec4[8][96][2];
int pc_load_schedule(void);
int Spirit_GetEffect(int id);
int Spirit_IsObtained(int id);
void Mail_SendSpecial(int entry);
typedef struct {
    u16 id : 8, age : 8;
    u16 day;
    u16 fresh : 1, read : 1, special : 1, value : 7, reserved : 6;
} PcMailEvent;
typedef struct {
    PcMailEvent events[80];
    u16 count, index;
    u32 open[4];
} PcMailbox;
/* Save in scene2d.h ends immediately before the mail ring. Keep its
 * native owner separate until the persistent save reader includes it. */
extern PcMailbox pc_mailbox;
void Mail_Add(int id, int value);
int PlayerTitle_IsUnlocked(int title);
