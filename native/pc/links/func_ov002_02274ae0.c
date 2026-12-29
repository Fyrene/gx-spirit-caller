#include "game/ov002_selection.h"
#include "trial/fusion.h"

extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_IsSlotProhibited(int a, int b);
extern int Ov002_CountFreeMonsterZones(int a);
extern int Ov002_IsZoneUsable(int a, int b);

/* EUR 02274b84..02274bac iterates every material at +0x6b4. The
 * reconstructed one-element tail makes the second read undefined in C.
 * Use the same five-word pool as the writer and the other fusion paths. */
int Ov002_FilterExtraDeckSummonMaterial(int a, int b, int c) {
    int r4;
    int i;
    int n = b + c;
    if (n > 10) return 0;
    if (a != gOv002_Selection.player) return 0;
    r4 = Ov002_GetSlotCardId(a, n);
    if (r4 == 0) return 0;
    if (Ov002_IsSlotProhibited(a, n) != 0) return 0;
    if (gOv002_Selection.count == 0) {
        if (Ov002_CountFreeMonsterZones(gOv002_Selection.player) == 0) {
            if (Ov002_IsZoneUsable(a, n) == 0) return 0;
        }
    }
    for (i = 0; i < pc_fusion_work.count; i++) {
        if (r4 == gOv002_FusionMaterials[i]) return 0x800;
    }
    return 0;
}
