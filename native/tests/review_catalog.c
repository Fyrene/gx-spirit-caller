#include "effects/effects.h"
#include "list_owner.h"
#include <stdio.h>
extern int func_ov002_022579a8(void *);
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "%d %s\n", __LINE__, #x); return 1; } } while (0)

static int slots(void)
{
    /* Eternal Dread checks the field zone only. Vary occupancy, identity,
       face and blocked state independently on both sides. */
    PcTrigger t = {.id = 0x1b29};
    for (unsigned state = 0; state < 256; ++state) {
        unsigned mask = 0;
        int total = 0, unblocked = 0;
        for (int p = 0; p < 2; ++p) {
            unsigned bits = (state >> (4 * p)) & 15;
            for (int i = 0; i <= 10; ++i) {
                data_ov002_022cf16c.players[p].slots[i].card.id = (bits & 1) ? 0x1a0c : 4507;
                data_ov002_022cf16c.players[p].slots[i].active = (bits & 2) != 0;
                data_ov002_022cf16c.players[p].slots[i].flags =
                    (bits & 4) | ((bits & 8) ? 64 : 0);
                CHECK(func_ov002_0225764c(&t, p, i) == (bits == 3 && i == 10));
                CHECK(!data_ov002_022ce288.fit_flag);
            }
            total += (bits & 11) == 3;
            unblocked += bits == 3;
            if (bits == 3) mask |= 1u << (10 + 16 * p);
            CHECK(Ov002_CountFittingSlotsOf(&t, p) == (bits == 3));
        }
        CHECK(Ov002_CountFittingSlots(&t) == unblocked);
        CHECK(func_ov002_022579a8(&t) == 0);
        CHECK(func_ov002_02257a44(&t) == total);
        CHECK((unsigned)Ov002_GetFittingSlots(&t) == mask);
        CHECK(!data_ov002_022ce288.fit_flag);
        CHECK((unsigned)func_ov002_022576d8(&t) == mask);
    }
    t.id = 0;
    CHECK(Ov002_GetFittingSlots(&t) == -1 && func_ov002_022576d8(&t) == -1);
    CHECK(func_ov002_0225764c(&t, 0, 0) == 1 && !Ov002_CountFittingSlots(&t));
    return 0;
}

int main(void)
{
    CHECK(slots() == 0);
    for (unsigned pass = 0; pass <= 4; ++pass) {
        for (unsigned id = 0; id <= 65535; ++id) {
            PcTrigger t = {.id = id, .mode = pass == 4 ? 2 : pass, .kind = pass == 4 ? 0x23 : 0};
            const PcEffect *e = func_ov002_02257464(&t);
            CHECK(func_ov002_02257c88(&t) == !!(e && e->start));
            CHECK(func_ov002_02257cdc(&t) == !!(e && e->choose));
            CHECK(func_ov002_02257d94(&t) == !!(e && e->resolve));
            if (pass == 3) CHECK(func_ov002_0225753c(id) == (e != NULL));
            if (e) printf("%u %u %u %u %u %u %u %u\n", pass, id, e->card, e->resolve,
                          e->fitsSlot, e->canActivate, e->start, e->choose);
        }
    }
    puts("done");
    return 0;
}
