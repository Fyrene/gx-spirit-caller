#include "duel.h"

typedef int (*EndEffect)(int player);
extern int Ov002_EndPhaseCard5974(int);
extern int Ov002_EndPhaseCard5825(int);
extern int Ov002_EndPhaseCard6829(int);
extern int Ov002_EndPhaseInsectQueen(int);
extern int Ov002_EndPhaseCard6197(int);
extern int Ov002_EndPhaseCard6592(int);
extern int Ov002_EndPhaseCard5699(int);
extern int Ov002_EndPhaseCard6076(int);
extern int Ov002_EndPhaseCard6687(int);
extern int Ov002_EndPhaseCard6688(int);
extern int Ov002_EndPhaseCard6689(int);
extern int Ov002_EndPhaseCard6720(int);
extern int Ov002_EndPhaseLevelMonsters(void);
extern int Ov002_EndInterdimensionalMatterTransporter(int);
extern int Ov002_EndPhaseStrikeNinja(int);
extern int Ov002_EndPhaseCard5822(int);
extern int Ov002_EndPhaseCard6332(int);
extern int Ov002_EndPhaseCard4559(int);
extern int Ov002_EndPhaseSatelliteCannon(int);
extern int Ov002_EndPhaseCard5700(int);
extern int Ov002_EndPhaseCard6417(int);
extern int Ov002_EndPhaseTheWickedWormBeast(int);
extern int Ov002_EndPhaseSpiritMonsters(int);
extern int Ov002_EndPhaseGodCards(int);
extern int Ov002_TriggerEndPhaseNeosFusionsWithZero(int);
extern int Ov002_TriggerEndPhaseNeosFusionsWithOne(int);
extern int Ov002_EndPhaseMagicalScientist(int);
extern int Ov002_EndPhaseFakeHero(int);
extern int Ov002_EndPhaseLimiterRemoval(int);
extern int Ov002_EndPhaseCard4919(int);
extern int Ov002_EndPhaseWildNaturesRelease(int);
extern int Ov002_EndPhaseSummonerOfIllusions(int);
extern int Ov002_EndPhaseArchfiendsRoar(int);
extern int Ov002_EndPhaseCard6262(int);
extern int Ov002_EndPhaseCelestialTransformation(int);
extern int Ov002_EndPhaseRitualForegone(int);
extern int Ov002_EndPhaseInstantFusion(int);
extern int Ov002_EndPhaseOverDestiny(int);
extern int Ov002_EndPhaseCard5640(u32);
extern int Ov002_EndPhaseReturnFromTheDifferentDimension(u32);
extern int Ov002_EndPhaseInfiniteDismissal(int);
extern int Ov002_EndPhaseDestroyMatchingSlots(int);
extern int Ov002_EndPhaseDestinyBoard(int);
extern int Ov002_EndPhaseBottomlessShiftingSand(int);
extern int Ov002_EndPhaseTheFirstSarcophagus(int);
extern int Ov002_EndPhaseCard5255(int);
extern int Ov002_EndPhaseCard6858(int);
extern int Ov002_EndPhaseReturnOfTheDoomed(int);
extern int Ov002_EndPhaseGraverobber(int);
extern int Ov002_EndPhaseDarkNecrofear(int);
extern int Ov002_EndPhaseManticoreOfDarkness(int);
extern int Ov002_EndPhaseCard6198(int);
extern int Ov002_EndPhaseHeliosDuoMegistus(int);
extern int Ov002_EndPhaseHeliosTrisMegistus(int);
extern int Ov002_EndPhaseCard6815(int);
extern int Ov002_EndPhaseSuperRejuvenation(int);
extern int Ov002_EndPhaseTwinHeadedBehemoth(int);
extern int Ov002_EndPhaseHumanWaveTactics(int);
extern int Ov002_EndPhaseLittleWinguard(int);
extern int Ov002_EndPhaseEctoplasmer(int);
extern int Ov002_EndPhaseLabyrinthOfNightmare(int);
extern int Ov002_EndPhaseCard6514(int);
extern int Ov002_EndPhaseGreed(int);
extern int Ov002_EndPhaseTwoManCellBattle(u32);
extern int Ov002_EndPhaseRoyalWritOfTaxation(int);
extern int Ov002_EndPhaseCheckPlayerEffects(u32);
extern int Ov002_EndPhaseLastTurn(int);
extern int Ov002_EndPhasePowerBond(int);
extern int Ov002_EndPhaseClearPairedEffects(u32);
extern int Ov002_EndPhaseCrushCardVirus(int);
extern int Ov002_EndPhaseDeckDevastationVirus(int);
extern int Ov002_EndPhasePikerusSecondSight(int);
extern int Ov002_EndPhaseFinalCountdown(int);
extern int Ov002_EndPhaseCard5181(int);
extern int Ov002_EnforceEndPhaseHandLimit(int);
static int call_02263510(int player) { (void)player; return Ov002_EndPhaseLevelMonsters(); }
static int call_022640f4(int player) { return Ov002_EndPhaseCard5640(player); }
static int call_022641a8(int player) { return Ov002_EndPhaseReturnFromTheDifferentDimension(player); }
static int call_02264a00(int player) { return Ov002_EndPhaseTwoManCellBattle(player); }
static int call_02264b84(int player) { return Ov002_EndPhaseCheckPlayerEffects(player); }
static int call_02264e14(int player) { return Ov002_EndPhaseClearPairedEffects(player); }

EndEffect gOv002_EndPhaseSteps[] = {
    Ov002_EndPhaseSpiritMonsters,
    Ov002_EndPhaseCard5699,
    Ov002_EndInterdimensionalMatterTransporter,
    Ov002_EndPhaseStrikeNinja,
    Ov002_EndPhaseCard5822,
    Ov002_EndPhaseCard6332,
    call_02263510,
    Ov002_TriggerEndPhaseNeosFusionsWithZero,
    Ov002_EndPhaseFakeHero,
    Ov002_EndPhaseSuperRejuvenation,
    call_02264a00,
    Ov002_EndPhaseCard5974,
    Ov002_EndPhaseRoyalWritOfTaxation,
    Ov002_EndPhaseSatelliteCannon,
    Ov002_EndPhaseEctoplasmer,
    Ov002_EndPhaseCard5700,
    Ov002_EndPhaseCard4559,
    Ov002_EndPhaseReturnOfTheDoomed,
    call_02264b84,
    Ov002_EndPhaseInsectQueen,
    Ov002_EndPhaseInfiniteDismissal,
    Ov002_EndPhaseDestroyMatchingSlots,
    Ov002_EndPhaseCard6592,
    Ov002_EndPhaseCard4919,
    Ov002_EndPhaseWildNaturesRelease,
    Ov002_EndPhaseLimiterRemoval,
    Ov002_EndPhaseCard6720,
    Ov002_EndPhaseCard5825,
    Ov002_EndPhaseCard6829,
    call_02264e14,
    Ov002_EndPhaseBottomlessShiftingSand,
    Ov002_EndPhaseDestinyBoard,
    Ov002_EndPhaseTheFirstSarcophagus,
    Ov002_EndPhaseCard5255,
    Ov002_EndPhaseCard6198,
    Ov002_EndPhaseHumanWaveTactics,
    Ov002_EndPhaseCard6514,
    Ov002_EndPhaseCard6858,
    Ov002_EndPhaseHeliosDuoMegistus,
    Ov002_EndPhaseHeliosTrisMegistus,
    Ov002_EndPhaseLittleWinguard,
    Ov002_EndPhaseLabyrinthOfNightmare,
};

EndEffect gOv002_EndPhaseRepeatedHandlers[] = {
    Ov002_EndPhaseGreed,
    Ov002_EndPhasePowerBond,
    Ov002_EndPhaseCard6417,
    Ov002_EndPhaseGodCards,
    Ov002_EndPhaseSpiritMonsters,
    Ov002_TriggerEndPhaseNeosFusionsWithOne,
    Ov002_EndPhaseCard6076,
    Ov002_EndPhaseCard6687,
    Ov002_EndPhaseCard6688,
    Ov002_EndPhaseCard6689,
    Ov002_EndPhaseTheWickedWormBeast,
    Ov002_EndPhaseMagicalScientist,
    Ov002_EndPhaseCard6197,
    Ov002_EndPhaseLimiterRemoval,
    Ov002_EndPhaseSummonerOfIllusions,
    Ov002_EndPhaseArchfiendsRoar,
    Ov002_EndPhaseCard6262,
    Ov002_EndPhaseCelestialTransformation,
    Ov002_EndPhaseRitualForegone,
    Ov002_EndPhaseInstantFusion,
    Ov002_EndPhaseOverDestiny,
    call_022640f4,
    call_022641a8,
    Ov002_EndPhaseGraverobber,
    Ov002_EndPhaseSuperRejuvenation,
    Ov002_EndPhaseTwinHeadedBehemoth,
    Ov002_EndPhaseDarkNecrofear,
    Ov002_EndInterdimensionalMatterTransporter,
    Ov002_EndPhaseStrikeNinja,
    Ov002_EndPhaseCard5822,
    Ov002_EndPhaseCard6332,
    Ov002_EndPhaseManticoreOfDarkness,
    Ov002_EndPhaseCard6815,
    Ov002_EnforceEndPhaseHandLimit,
    Ov002_EndPhaseLastTurn,
};

EndEffect gOv002_EndPhaseStep20Handlers[] = {
    Ov002_EndPhaseCrushCardVirus,
    Ov002_EndPhaseDeckDevastationVirus,
    Ov002_EndPhasePikerusSecondSight,
    Ov002_EndPhaseFinalCountdown,
    Ov002_EndPhaseCard5181,
};
