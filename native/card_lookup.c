/* Main module card readers, using the same typed owner as CardData_Load. */
#include "duel_card_tables.h"

unsigned short Card_GetIndex(int id)
{
    return id < 4000 ? 0 : gCardData->indices[id - 4000];
}

void *Card_GetData(int id)
{
    return &gCardData->properties[Card_GetIndex(id)];
}

char *DialogText_Get(int index)
{
    return gCardData->dialog + gCardData->dialog_offsets[index];
}

char *Card_GetName(int id)
{
    return gCardData->names + gCardData->name_offsets[2 * Card_GetIndex(id)];
}

unsigned int Card_GetId(int index)
{
    return gCardData->properties[index][0] & 0x1fffu;
}

unsigned short Card_GetSortOrder(int id)
{
    return gCardData->sort[Card_GetIndex(id)];
}
