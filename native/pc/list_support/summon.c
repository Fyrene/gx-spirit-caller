#include "summon.h"

int Ov002_CanActivateAreaEffectById(int,unsigned);
int Ov002_CanActivateGraveEffectById(int,int);
int Ov002_CanSummonFromDeckById(int,int);
int Ov002_CanSummonFromExtraDeckById(int,int);
int Ov002_TriggerAreaEffectById(int,unsigned);
int Ov002_TriggerGraveEffectByCopy(int,unsigned,unsigned);
int Ov002_StartDeckSummon(int,int,int);
int Ov002_StartExtraDeckSummon(int,int,int);

static int test_packed(int player,int card)
{
    return Ov002_CanActivateAreaEffectById(player,card);
}

int pc_summon_without_index(int player,int card,int index)
{
    (void)index;
    return Ov002_TriggerAreaEffectById(player,card);
}

static int summon_packed(int player,int card,int index)
{
    return Ov002_TriggerGraveEffectByCopy(player,card,index);
}

const PcSummonEntry gOv002_AreaActions[27] = {
    { 0x128c, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x112e, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x1315, 13, test_packed, pc_summon_without_index },
    { 0x196b, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x196c, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x196d, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x196e, 13, Ov002_CanSummonFromDeckById, Ov002_StartDeckSummon },
    { 0x1449, 14, test_packed, pc_summon_without_index },
    { 0x144c, 14, test_packed, pc_summon_without_index },
    { 0x1452, 14, test_packed, pc_summon_without_index },
    { 0x1457, 14, test_packed, pc_summon_without_index },
    { 0x193a, 14, Ov002_CanActivateGraveEffectById, summon_packed },
    { 0x1aac, 14, Ov002_CanActivateGraveEffectById, summon_packed },
    { 0x1b25, 14, Ov002_CanActivateGraveEffectById, summon_packed },
    { 0x1b2c, 14, Ov002_CanActivateGraveEffectById, summon_packed },
    { 0x15b4, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x15b1, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x15f9, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x15fa, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1953, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1954, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1a6d, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1a6e, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1a6f, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1b4c, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1b4d, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
    { 0x1b4e, 12, Ov002_CanSummonFromExtraDeckById, Ov002_StartExtraDeckSummon },
};
