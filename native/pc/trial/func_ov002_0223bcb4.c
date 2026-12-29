#include "summon.h"
#include "fusion.h"
#include "game/ov002_duel.h"
#include <string.h>

int Card_AllowsFusionSummon(int);
int Card_AllowsFusionSubstitute(int);
void Ov002_LoadFusionRequirements(void);
int Ov002_MatchFusionMaterialCard(int, int);

int Ov002_CheckFusionMaterialArray(int id, int count, int *entries) {
    if (!Card_AllowsFusionSummon(id))
        return 0;
    pc_fusion_work.id = id;
    pc_fusion_work.count = count;
    pc_fusion_work.forbid_substitute = !Card_AllowsFusionSubstitute(id);
    pc_fusion_work.value = 0;
    Ov002_LoadFusionRequirements();
    for (int i = 0; i < pc_fusion_work.count; i++) {
        Ov002CardWord card;
        memcpy(&card, &entries[i], sizeof card);
        int copy = card.index * 2 + card.player;
        if (!Ov002_MatchFusionMaterialCard(gOv002_Duel.records[copy].id, 2))
            return 0;
    }
    if (pc_fusion_work.id == 0x1a4e && gOv002_FusionMaterials[0] && !pc_fusion_work.value)
        return 0;
    return 1;
}
