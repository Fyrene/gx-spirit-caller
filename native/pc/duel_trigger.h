#ifndef GX_PC_TRIGGER_H
#define GX_PC_TRIGGER_H
#include "duel.h"
typedef struct PcTrigger {
    u16 id;
    union {
        u16 location;
        struct { u16 side:1, slot:5, kind:6, mode:2, flag14:1, disabled:1; };
    };
    union {
        u16 copy_bits;
        struct { u16 low:1, flag1:1, flag2:1, flag3:1, flag4:1, flag5:1, copy:9, spare:1; };
        struct { u16 blocked:1, lo:5, index:9, hi:1; };
    };
    union {
        u16 rest[7];
        struct { u16 ritual_pad, ritual_index, ritual_count, ritual_flags; };
        struct { u16 target_count:8, target_base:8; u16 target_slots[5], extra; };
    };
    u32 value;
} PcTrigger;
typedef enum { PC_INSERTED, PC_DUPLICATE, PC_FULL } PcInsertResult;
PcInsertResult pc_insert_trigger(PcTrigger *entries, unsigned capacity, u32 *count,
                                 int secondary, u32 packed, unsigned index, u32 value);
int pc_promote_triggers(PcTrigger entries[48], u32 *primary, u32 *secondary, int *active, int *step);
#endif
