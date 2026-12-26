#pragma once
#include "card_storage.h"
void PackText_SetWork(PcPackTables *work);
void PackText_Load(int language);
void PackText_LoadNames(int language);
void PackText_Free(void);
char *PackText_GetName(int pack);
char *PackText_GetText(int pack);
unsigned Card_GetPack(int id);
unsigned Card_GetRarity(int id);
int Pack_ListCards(int pack, int *out, int max);
