#include "duel_card_tables.h"
#include "resources.h"
static DuelCardTables work;
int exercise_card_tables(void) {
    CardData_SetWork(&work);
    CardData_Load(-1);
    return duel_block_length(work.indices) == 3040 * 2 &&
           duel_block_length(work.properties) == 1460 * 8 && duel_block_length(work.pictures) > 0;
}
