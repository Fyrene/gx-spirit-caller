#include "ai.h"


extern const CardFunctionEntry data_ov002_022c9508[];

int func_ov002_02297c3c(int thing) {
    const CardFunctionEntry *rec;
    unsigned int i;
    for (i = 0, rec = data_ov002_022c9508; i < 0xb9; i++, rec++) {
        if (func_ov002_02297158(thing, rec))
            return 1;
    }
    return 0;
}
