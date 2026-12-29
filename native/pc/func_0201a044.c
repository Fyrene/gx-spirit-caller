struct LowWord { unsigned value:16; unsigned rest:16; };
struct Flags { unsigned low:13; unsigned value:8; unsigned high:11; };
struct SystemWork {
    char pad[0x8d4];
    struct LowWord a;
    char pad2[8];
    struct Flags b;
    struct LowWord c;
};
#include "game/system_work.h"
extern int Spirit_GetEffect(int id);
#include "game/scene2d.h"
static inline unsigned int getBase(void) {
    return gSave.level >> 1;
}

unsigned int Area_GetSpecialDuelistChance(void) {
    struct SystemWork *sw = (struct SystemWork *)GetSystemWork();
    int x = Spirit_GetEffect(5);
    return ((getBase() + (sw->b.value << 1) +
             (sw->a.value - sw->c.value) * 2 + 1) * 50 * x / 100) >> 12;
}
