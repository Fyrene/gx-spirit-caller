#pragma once
#include "game/ov011_core.h"

typedef struct {
    short start, end;
    u8 categories[16];
} Schedule;

extern Schedule gDuelistSchedules[8][96][2];
int pc_load_schedule(void);
int Spirit_GetEffect(int id);
int Spirit_IsObtained(int id);
void Mail_SendSpecial(int entry);
#include "save/mail.h"
void Mail_Add(int id, int value);
int PlayerTitle_IsUnlocked(int title);
