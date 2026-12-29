#pragma once
#include "list_owner.h"
#include "links/trigger_actions.h"
#include <string.h>

/* EUR 14a7 uses target_base as its count. The keys span the generic
 * target slots, extra and value. Copy only the live prefix of the
 * record representation, never index past a generic array member. */
enum { ROPE_OFFSET = 8, ROPE_CAPACITY = 8 };
typedef struct { u16 key[ROPE_CAPACITY]; } RopeKeys;
_Static_assert(sizeof(PcTrigger) == 24 && offsetof(PcTrigger, target_slots) == ROPE_OFFSET &&
               ROPE_OFFSET + sizeof(RopeKeys) == sizeof(PcTrigger), "EUR Rope of Life keys");

static inline unsigned rope_count(unsigned count)
{
    if (count > ROPE_CAPACITY)
        pc_bad_target("Rope of Life count", count);
    return count;
}
