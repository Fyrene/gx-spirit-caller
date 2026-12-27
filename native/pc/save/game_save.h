#pragma once
#include "backup.h"
#include <stdint.h>
typedef struct {
    uint32_t questionsSeen[10], questionsSolved[10];
    uint16_t perfectQuizzes, reserved;
} PcQuizHistory;
extern PcQuizHistory pc_quiz_history;
int Save_CheckBackup(void);
int Save_Exists(void);
int Save_Write(void);
int Save_Read(void);
int pc_read_recipe(unsigned slot, unsigned char record[0x124]);
int pc_write_recipe(unsigned slot, const unsigned char *record);
void pc_save_snapshot(unsigned char bytes[PC_SAVE_BYTES]);
void pc_restore_snapshot(const unsigned char bytes[PC_SAVE_BYTES]);
unsigned Save_GetChecksum(unsigned char *data, unsigned length);
void pc_save_detach(void);
void Sleep_SetDisabled(int value);
int Sleep_IsDisabled(void);
int Save_SetStarterDeck(void);
int Save_DeleteAll(void);
int pc_set_owner(unsigned language, const uint16_t *name, unsigned count);
int Save_GetConsoleLanguage(void);
void Save_SetOwnerName(void);
int Save_ResetData(void);
