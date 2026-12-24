#pragma once
#include "duel_card_tables.h"

/* File and ownership services already used by the deck loaders. */
void *File_Load(const char *path, int heap, int flags);
void Task_InvokeLocked(void *block);
void Fill32(int word, void *destination, unsigned size);
void MonsterPicture_SetWork(void **slot);
void MonsterPicture_LoadIndex(void);
void MonsterPicture_FreeIndex(void);
void *Card_ReadText(int id);
