#pragma once
#include <stdint.h>
#include "pc/card_storage.h"
extern DuelCardTables *gCardData;
void CardData_SetWork(DuelCardTables *);
void CardData_Load(int);
void CardData_Free(void);
#include "pc/card_readers.h"
