#pragma once
#include "chain.h"
#include <stddef.h>
_Static_assert(offsetof(PcTrigger,target_slots[2])==12,"list owner value");
extern LegacyEvents gOv002_Chain;
PcTrigger *pc_list_owner(void);
PcTrigger *pc_swap_list_owner(PcTrigger *next);
