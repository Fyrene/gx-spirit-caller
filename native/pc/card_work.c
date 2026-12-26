#include "duel_card_tables.h"

/* CardData_SetWork binds this pointer before the first card lookup. */
DuelCardTables *gCardData;

void pc_bind_card_tables(DuelCardTables *work) {
    CardData_SetWork(work);
}
