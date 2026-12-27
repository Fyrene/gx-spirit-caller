/* main/Card_FindByPassword.c and Card_GetPasswordPrice.c. Both tables use
 * the EUR card index, including the unused element at index zero. */
#include "game/ov009_core.h"
#include "resources.h"
#include "card.h"
#include <stdlib.h>
#include <string.h>

extern const int gCardTableLength;
extern unsigned Card_GetId(int index);
extern unsigned short Card_GetIndex(int id);

static void *load_table(unsigned address, size_t width) {
    char path[20];
    if (!card_main_data(address, path, sizeof path) || !memchr(path, 0, sizeof path))
        abort();
    void *table = File_Load(path, 4, 0);
    if (!table || duel_block_length(table) / width < (size_t)gCardTableLength)
        abort();
    return table;
}

int Card_FindByPassword(int key) {
    int result = -1;
    if (!key)
        return result;
    int *table = load_table(0x020c6a88, sizeof *table);
    for (int i = 1; i < gCardTableLength; ++i) {
        if (key == table[i]) {
            result = Card_GetId(i);
            break;
        }
    }
    Task_InvokeLocked(table);
    return result;
}

int Card_GetPasswordPrice(int card) {
    unsigned short *prices = load_table(0x020c6ae0, sizeof *prices);
    int index = Card_GetIndex(card);
    if (index >= gCardTableLength)
        abort();
    int price = prices[index];
    Task_InvokeLocked(prices);
    return price;
}
