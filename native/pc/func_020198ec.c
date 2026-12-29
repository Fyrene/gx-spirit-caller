#include "game/system_work.h"
extern int Duelist_GetDuelCount(int o);
extern int Spirit_GetEffect(int v);

int Duelist_GetCardGiftChance(int arg0) {
    int value;
    int result;
    const char *entry;
    GetSystemWork();
    entry = (const char *)&gDuelistParams[arg0];
    value = (signed char)entry[5];
    if (value + (Duelist_GetDuelCount(arg0) >> 1) > 30) {
        value = 30;
    } else {
        value += Duelist_GetDuelCount(arg0) >> 1;
    }
    result = Spirit_GetEffect(10);
    result += value;
    return result;
}
