#include "dispatch.h"
#include <stdio.h>
#include <stdlib.h>
void Ov002_SendLinkMessage(int, int, void *, int);

_Static_assert(offsetof(LegacyEvents, entries[32]) == 0x300 && offsetof(LegacyEvents, depth) == 0x484 &&
                   offsetof(LegacyEvents, first_result) == 0x5b4 &&
                   offsetof(LegacyEvents, callback_step) == 0x5bc &&
                   offsetof(LegacyEvents, result) == 0x5a8 && sizeof(PcTrigger) == 24,
               "EUR link trigger and response fields");

static PcTrigger *active(LegacyEvents *events) {
    if ((unsigned)events->depth >= 16) {
        fprintf(stderr, "Invalid chain depth %d\n", events->depth);
        abort();
    }
    return &events->entries[32 + events->depth];
}

/* 02269758 and 02269874 report completion in different bits and
   independent bytes. The transport always sends the original 24 bytes. */
static int prepare(int second, u8 *step) {
    LegacyEvents *events = &gOv002_Chain;
    PcTrigger *current = active(events);
    PcTrigger *previous = events->depth ? current - 1 : NULL;
    switch (*step) {
    case 0:
        if (second)
            events->second_result = 0;
        else
            events->first_result = 0;
        events->callback_step = 0;
        ++*step;
        /* fall through */
    case 1: {
        pc_swap_list_owner(current);
        int result = pc_chain_dispatch(current, previous, second);
        if (result) {
            if (second)
                current->blocked = result > 0;
            else
                current->disabled = result > 0;
            ++*step;
        }
        return 0;
    }
    case 2:
        Ov002_SendLinkMessage(second ? 0x1b : 0x1d, -1, current, sizeof *current);
        return 1;
    default:
        return 1;
    }
}
int Ov002_AnswerLinkStartEffectRequest(void) { return prepare(0, &gOv002_LinkHandlerStep[1]); }
int Ov002_AnswerLinkChooseTargetsRequest(void) { return prepare(1, &gOv002_LinkAnswerSteps[0]); }
int Ov002_AnswerLinkResolveEffectRequest(void) {
    LegacyEvents *events = &gOv002_Chain;
    PcTrigger *current = active(events), *previous = events->depth ? current - 1 : NULL;
    u8 *step = &gOv002_LinkAnswerSteps[1];
    switch (*step) {
    case 0:
        events->result = 0x80;
        events->target = 0;
        events->attempt = 0;
        ++*step;
    /* fall through */
    case 1:
        pc_swap_list_owner(current);
        events->result = pc_resolve_effect(current, previous);
        if (!events->result)
            ++*step;
        return 0;
    case 2:
        Ov002_SendLinkMessage(0x19, -1, previous ? previous : current,
                            (previous ? 2 : 1) * sizeof *current);
        return 1;
    default:
        return 1;
    }
}
