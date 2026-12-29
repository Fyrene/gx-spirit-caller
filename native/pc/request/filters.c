#include "request.h"
#include <stdio.h>
#include <stdlib.h>
int Ov002_GetHandActionByCardKind(int, int, int);
int Ov002_GetRitualMonsterAction(int, int, int);
int Ov002_GetRitualTributeAction(int, int, int);
int Ov002_GetOwnListableHandAction(int, int, int);
int Ov002_FilterHandMonsterByTargetAttack(int, int, int);
int Ov002_FilterManticoreOfDarknessCost(int, int, int);
int Ov002_GetOwnHandAction(int, int, int);
int Ov002_RejectRevealSelection(int, int, int);
int Ov002_GetUnusedDarkScorpionAction(int, int, int);
int Ov002_GetOpponentHandOrSlotAction(int, int, int);
int Ov002_GetOwnFusionMaterialAction(int, int, int);
int Ov002_GetOpponentHandAction(int, int, int);
int Ov002_FilterHandDiscardOrSend(int, int, int);
int Ov002_FilterOtherHandCard(int, int, int);
int Ov002_FilterFengshengMirrorSpirit(int, int, int);
int Ov002_FilterOtherHandMonster(int, int, int);
int Ov002_FilterRequestedHandCard(int, int, int);
int Ov002_FilterRequestedTribute(int, int, int);
int Ov002_FilterEctoplasmerTribute(int, int, int);
int Ov002_FilterPatricianOfDarknessTarget(int, int, int);
int Ov002_FilterControlExchangeMonster(int, int, int);
int Ov002_FilterBubbleCrashCard(int, int, int);
int Ov002_FilterRequestPlayerMonster(int, int, int);
int Ov002_FilterSpatialCollapseCard(int, int, int);
int Ov002_FilterInfernoRecklessSummonMonster(int, int, int);

int Ov002_FilterSummonTribute(int, int, int);
int Ov002_FilterPetitMothTribute(int, int, int);
int Ov002_FilterSpecialSummonTribute(int, int, int);
int Ov002_FilterRequiredSummonMonster(int, int, int);
int Ov002_FilterGateGuardianTribute(int, int, int);
int Ov002_FilterValkyrionTheMagnaWarriorTribute(int, int, int);
int Ov002_FilterSummonRemovalMonster(int, int, int);
int Ov002_FilterTributeForCard5097(int, int, int);
int Ov002_FilterLavaGolemTribute(int, int, int);
int Ov002_FilterLowLevelOpposingTribute(int, int, int);
int Ov002_FilterTheTrickyDiscard(int, int, int);
int Ov002_FilterAncientGearCastle(int, int, int);
int Ov002_FilterTributeForCard6757(int, int, int);
int Ov002_FilterExtraDeckSummonMaterial(int, int, int);
int Ov002_FilterPairedSummonMaterial(int, int, int);
int Ov002_FilterSpellTrapSummonMaterial(int, int, int);

static const struct {
    int reference, kind;
    TargetFilter filter;
} filters[] = {
    {0x022107b4, 7, Ov002_GetOwnListableHandAction},
    {0x021f9624, 7, Ov002_FilterHandMonsterByTargetAttack},
    {0x021f8a14, 7, Ov002_FilterManticoreOfDarknessCost},
    {0x0221292c, 7, Ov002_GetOwnHandAction},
    {0x02213654, 7, Ov002_RejectRevealSelection},
    {0x0221beac, 7, Ov002_GetHandActionByCardKind},
    {0x0221beac, 9, Ov002_GetHandActionByCardKind},
    {0x022476e8, 9, Ov002_GetRitualMonsterAction},
    {0x022477a0, 9, Ov002_GetRitualTributeAction},
    {0x02229dcc, 7, Ov002_GetUnusedDarkScorpionAction},
    {0x0222ca78, 7, Ov002_GetOpponentHandOrSlotAction},
    {0x0223ba28, 7, Ov002_GetOwnFusionMaterialAction},
    {0x02216530, 7, Ov002_GetOpponentHandAction},
    {0x02270184, 7, Ov002_FilterSummonTribute}, {0x022705f8, 7, Ov002_FilterPetitMothTribute},
    {0x02270ba0, 7, Ov002_FilterSpecialSummonTribute}, {0x02270ca8, 7, Ov002_FilterRequiredSummonMonster},
    {0x02270de8, 7, Ov002_FilterGateGuardianTribute}, {0x02270fcc, 7, Ov002_FilterValkyrionTheMagnaWarriorTribute},
    {0x02271278, 9, Ov002_FilterSummonRemovalMonster}, {0x022713a8, 7, Ov002_FilterTributeForCard5097},
    {0x02271524, 7, Ov002_FilterLavaGolemTribute}, {0x02271608, 7, Ov002_FilterLowLevelOpposingTribute},
    {0x022716a8, 7, Ov002_FilterTheTrickyDiscard}, {0x02271710, 7, Ov002_FilterAncientGearCastle},
    {0x022717f8, 7, Ov002_FilterTributeForCard6757}, {0x02274ae0, 7, Ov002_FilterExtraDeckSummonMaterial},
    {0x0227548c, 7, Ov002_FilterPairedSummonMaterial}, {0x02275ab4, 7, Ov002_FilterSpellTrapSummonMaterial},

    {0x0226b2b8, 9, Ov002_FilterHandDiscardOrSend}, {0x0226bad0, 7, Ov002_FilterOtherHandCard},
    {0x0226baf8, 7, Ov002_FilterFengshengMirrorSpirit}, {0x0226bb58, 7, Ov002_FilterOtherHandMonster},
    {0x0226be44, 7, Ov002_FilterRequestedHandCard}, {0x0226c2b8, 7, Ov002_FilterRequestedTribute},
    {0x0226c584, 7, Ov002_FilterEctoplasmerTribute}, {0x0226c930, 7, Ov002_FilterPatricianOfDarknessTarget},
    {0x0226c5f4, 7, Ov002_FilterControlExchangeMonster}, {0x0226c7cc, 7, Ov002_FilterBubbleCrashCard},
    {0x0226c6a8, 7, Ov002_FilterRequestPlayerMonster}, {0x0226c884, 7, Ov002_FilterSpatialCollapseCard},
    {0x0226c708, 7, Ov002_FilterInfernoRecklessSummonMonster},
};
int pc_request_reference(TargetFilter filter) {
    for (size_t i = 0; i < sizeof filters / sizeof *filters; i++)
        if (filters[i].filter == filter)
            return filters[i].reference;
    fputs("Unregistered request filter\n", stderr);
    abort();
}
TargetFilter pc_request_filter(int kind, int reference) {
    for (size_t i = 0; i < sizeof filters / sizeof *filters; i++)
        if (filters[i].kind == kind && filters[i].reference == reference)
            return filters[i].filter;
    return NULL;
}
