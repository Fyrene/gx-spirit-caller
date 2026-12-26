#include "game/ov011_core.h"
#include <stdlib.h>

typedef struct { short tiers[3][10]; } PresentCardEntry;
extern const PresentCardEntry data_020b5e20[71];
extern int Duelist_GetPerson(int);

int Duelist_PickCardOfKind(int id, int kind) {
    int person = Duelist_GetPerson(id);
    if (person < 1 || person >= 71)
        abort();
    for (; (unsigned)kind < 3; ++kind) {
        const short *list = data_020b5e20[person].tiers[kind];
        unsigned count = 0;
        while (count < 10 && list[count] != -1)
            ++count;
        if (!count)
            continue;
        if (count == 1)
            return list[0];
        data_02102c64.state = data_02102c64.state * data_02102c64.multiplier + data_02102c64.increment;
        return list[((data_02102c64.state >> 32) * count) >> 32];
    }
    abort();
}
