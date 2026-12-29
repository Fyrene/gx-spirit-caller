#pragma once
/* The selection helpers at 0223b584 and 0223b5cc share the six words
   before the five material slots. Both views alias the EUR event pool. */
typedef struct {
    int id, field6a0, count, value;
    unsigned selected;
    int forbid_substitute;
} PcFusionWork;
_Static_assert(sizeof(PcFusionWork) == 24, "EUR fusion parameters");
extern PcFusionWork pc_fusion_work;
/* Shared event storage, +0x6b4 from 022ce288. */
_Alignas(4) extern int gOv002_FusionMaterials[5];
int Ov002_CheckFusionMaterialArray(int id, int count, int *entries);
