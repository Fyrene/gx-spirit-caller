/* Ov002_ChooseUnionEquipTarget: if the 5-bit kind field (bits 5..9 of arg0[2]) exceeds 4,
 * return 1; else delegate to Ov002_ChooseEquipTarget (arg passed through). */
#include "../../../src/overlay002/ov002_core.h"
extern int Ov002_ChooseEquipTarget(void *a, void *b);
int Ov002_ChooseUnionEquipTarget(void *arg0, void *arg1) {
    if (((unsigned)(*(u16 *)((char *)arg0 + 2) << 26) >> 27) > 4) return 1;
    return Ov002_ChooseEquipTarget(arg0, arg1);
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseUnionEquipTarget, 0)
