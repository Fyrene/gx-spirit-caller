#pragma once

/* The dispatcher owns a complete trigger. The ritual's shorter view
 * never crosses the call that consumes the slot and effect flags. */
struct PcTrigger;
int Ov002_ResolveRitualSummon(struct PcTrigger *trigger);
int Ov002_TributeSlots(struct PcTrigger *trigger, int mask);
