#include "effects.h"
#include "../list_owner.h"

static PcFit *slot_test(void *card)
{
    const PcEffect *entry = func_ov002_02257464(card);
    return entry ? pc_slot_tests[entry->fitsSlot] : NULL;
}

int Ov002_EffectFitsSlot(void *card, int side, int i)
{
    PcFit *test = slot_test(card);
    if (test != NULL) {
        data_ov002_022ce288.fit_flag = 0;
        if ((data_ov002_022cf16c.players[side & 1].slots[i].flags & 4u) == 0) {
            return test(card, side, i);
        }
        return 0;
    }
    return 1;
}

int func_ov002_0225764c(void *card, int side, int i)
{
    PcFit *test = slot_test(card);
    int result = 1;
    if (test) {
        data_ov002_022ce288.fit_flag = 1;
        if (data_ov002_022cf16c.players[side & 1].slots[i].flags & 4) result = 0;
        else result = test(card, side, i);
    }
    data_ov002_022ce288.fit_flag = 0;
    return result;
}

int func_ov002_022576d8(void *card)
{
    PcFit *test = slot_test(card);
    return test ? (int)func_ov002_02257750(card, test) : -1;
}

int Ov002_GetFittingSlots(void *card)
{
    PcFit *test = slot_test(card);
    if (!test) return -1;
    data_ov002_022ce288.fit_flag = 1;
    int result = (int)func_ov002_02257750(card, test);
    data_ov002_022ce288.fit_flag = 0;
    return result;
}

int Ov002_CountFittingSlotsOf(void *card, int side)
{
    PcFit *test = slot_test(card);
    data_ov002_022ce288.fit_flag = 0;
    return test ? pc_count_slots(card, test, side, 0, 10, 1) : 0;
}

static int count_both(void *card, int first, int last, int skip_blocked)
{
    PcFit *test = slot_test(card);
    data_ov002_022ce288.fit_flag = 0;
    if (!test) return 0;
    int count = pc_count_slots(card, test, 0, first, last, skip_blocked);
    return count + pc_count_slots(card, test, 1, first, last, skip_blocked);
}

int Ov002_CountFittingSlots(void *card) { return count_both(card, 0, 10, 1); }
int func_ov002_022579a8(void *card) { return count_both(card, 0, 4, 1); }
/* 02257a44 deliberately does not apply the blocked-slot bit. */
int func_ov002_02257a44(void *card) { return count_both(card, 5, 10, 0); }
