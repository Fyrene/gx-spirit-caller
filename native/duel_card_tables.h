#pragma once
#include <stdint.h>
#include "pc/card_storage.h"
extern DuelCardTables *gCardData;
void CardData_SetWork(DuelCardTables *);
void CardData_Load(int);
void CardData_Free(void);
char *Card_GetName(int);
#include "pc/dialog_text.h"
unsigned short Card_GetIndex(int);
void *Card_GetData(int id);
unsigned int Card_GetId(int index);
unsigned short Card_GetSortOrder(int id);
