#include "duel_card_tables.h"
/* gameText[15] is a DS work buffer, too small for x64 pointers. */
void pc_janken_card_work(void) {
    static DuelCardTables work;
    CardData_SetWork(&work);
}
