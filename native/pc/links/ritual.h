#pragma once

/* The dispatcher owns a complete trigger. The ritual's shorter view
 * never crosses the call that consumes the slot and effect flags. */
struct PcTrigger;
int func_ov002_02247b6c(struct PcTrigger *trigger);
int func_ov002_021dec10(struct PcTrigger *trigger, int mask);
