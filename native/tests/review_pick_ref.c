/* Compile the packed EUR readers separately from the native declarations. */
#include <stddef.h>
#include "../../src/overlay002/ov002_core.h"
/* The unused f_d10 is a four-byte reference on DS. Re-declare the
 * selection window only. Read and write the real EUR storage alias. */
struct PackedWindow {
    unsigned char before[0xd10];
    unsigned int f_d10;
    unsigned char gap[0xd48-0xd14];
    int f_d48, f_d4c, f_d50, f_d54, f_d58, f_d5c, f_d60, f_d64;
    int f_d68, f_d6c, f_d70, f_d74, f_d78, f_d7c, f_d80, f_d84;
};
#undef D016C
#define D016C ((struct PackedWindow *)data_ov002_022d016c)
#define OFFSET(field) _Static_assert(offsetof(struct PackedWindow,f_##field)==0x##field,#field)
OFFSET(d10); OFFSET(d48); OFFSET(d50); OFFSET(d54); OFFSET(d58); OFFSET(d5c);
OFFSET(d60); OFFSET(d64); OFFSET(d68); OFFSET(d6c); OFFSET(d70); OFFSET(d74);
OFFSET(d78); OFFSET(d84);
#define Ov002_AiPickFilteredEffectTarget review_ai_pick
#define Ov002_StartKind10SlotSelection review_start10
#define Ov002_RecordSelectedAction review_commit_pick
#define Ov002_GetCardWord review_word
#include "../../src/overlay002/Ov002_StartKind10SlotSelection.c"
#include "../../src/overlay002/Ov002_RecordSelectedAction.c"
