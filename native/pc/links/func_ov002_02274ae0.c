#include "game/ov002_selection.h"
#include "trial/fusion.h"

extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_IsSlotProhibited(int a, int b);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_IsZoneUsable(int a, int b);

/* EUR 02274b84..02274bac iterates every material at +0x6b4. The
 * reconstructed one-element tail makes the second read undefined in C.
 * Use the same five-word pool as the writer and the other fusion paths. */
int func_ov002_02274ae0(int a, int b, int c) {
    int r4;
    int i;
    int n = b + c;
    if (n > 10) return 0;
    if (a != data_ov002_022cd300.player) return 0;
    r4 = Ov002_GetSlotCardId(a, n);
    if (r4 == 0) return 0;
    if (Ov002_IsSlotProhibited(a, n) != 0) return 0;
    if (data_ov002_022cd300.count == 0) {
        if (Ov002_CountFreeMonsterZones(data_ov002_022cd300.player) == 0) {
            if (Ov002_IsZoneUsable(a, n) == 0) return 0;
        }
    }
    for (i = 0; i < pc_fusion_work.count; i++) {
        if (r4 == data_ov002_022ce93c[i]) return 0x800;
    }
    return 0;
}
