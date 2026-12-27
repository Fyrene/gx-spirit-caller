#pragma once
/* Card and dialog readers shared with the scene ABI. */
char *Card_GetName(int);
#include "dialog_text.h"
unsigned short Card_GetIndex(int);
void *Card_GetData(int id);
unsigned int Card_GetId(int index);
unsigned short Card_GetSortOrder(int id);
