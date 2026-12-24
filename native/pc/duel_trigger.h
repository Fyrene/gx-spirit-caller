#ifndef GX_PC_TRIGGER_H
#define GX_PC_TRIGGER_H
#include "duel.h"
typedef struct {
    u16 id, location, copy_bits, rest[7];
    u32 value;
} PcTrigger;
typedef enum { PC_INSERTED, PC_DUPLICATE, PC_FULL } PcInsertResult;
PcInsertResult pc_insert_trigger(PcTrigger *entries, unsigned capacity, u32 *count,
                                 int secondary, u32 packed, unsigned index, u32 value);
int pc_promote_triggers(PcTrigger entries[48], u32 *primary, u32 *secondary, int *active, int *step);
#endif
