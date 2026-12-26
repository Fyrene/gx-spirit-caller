#include "catalog.h"
#include "duel_card_tables.h"

/* Card_GetPack and Card_GetRarity use the same second word in EUR.
 * Access the existing two-word storage without a compiler-specific bitfield. */
unsigned Card_GetPack(int id) {
    const uint32_t *entry = Card_GetData(id);
    return (entry[1] >> 23) & 31u;
}

unsigned Card_GetRarity(int id) {
    const uint32_t *entry = Card_GetData(id);
    return (entry[1] >> 20) & 7u;
}
