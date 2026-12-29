/* Single-player entry points of the three end-phase lists. The final
 * three unused ARM parameters are absent from the actual table calls. */
#include "duel.h"

extern int Ov002_ScanBothBackRowEffects(int);
extern int Ov002_ScanBothMonsterEffects(int, int);
extern int Ov002_ScanPlayerMonsterEffects(int, int);
extern int Ov002_TriggerEndPhaseGraveEffect(int, int);
extern int Ov002_TriggerEndPhaseNeosFusions(int, int);
extern int Ov002_ReturnEndPhaseMonsters(u32, u16);
extern int Ov002_DestroyEndPhaseMonsters(u32, int);

int Ov002_EndPhaseCard5974(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x1756); }
int Ov002_EndPhaseCard5825(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x16c1); }
int Ov002_EndPhaseCard6829(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x1aad); }
int Ov002_EndPhaseInsectQueen(int player) { return Ov002_ScanBothMonsterEffects(player, 0x12a0); }
int Ov002_EndPhaseCard6197(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1835); }
int Ov002_EndPhaseCard6592(int player) { return Ov002_ScanBothMonsterEffects(player, 0x19c0); }
int Ov002_EndPhaseCard5699(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1643); }
int Ov002_EndPhaseCard6076(int player) { return Ov002_ScanBothMonsterEffects(player, 0x17bc); }
int Ov002_EndPhaseCard6687(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1a1f); }
int Ov002_EndPhaseCard6688(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1a20); }
int Ov002_EndPhaseCard6689(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1a21); }
int Ov002_EndPhaseCard6720(int player) { return Ov002_ScanBothMonsterEffects(player, 0x1a40); }
int Ov002_EndPhaseCard4559(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x11cf); }
int Ov002_EndPhaseSatelliteCannon(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x12ac); }
int Ov002_EndPhaseCard5700(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x1644); }
int Ov002_EndPhaseCard6417(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x1911); }
int Ov002_TriggerEndPhaseNeosFusionsWithZero(int player) { return Ov002_TriggerEndPhaseNeosFusions(player, 0); }
int Ov002_TriggerEndPhaseNeosFusionsWithOne(int player) { return Ov002_TriggerEndPhaseNeosFusions(player, 1); }
int Ov002_EndPhaseMagicalScientist(int player) { return Ov002_ReturnEndPhaseMonsters(player, 0x1619); }
int Ov002_EndPhaseFakeHero(int player) { return Ov002_ReturnEndPhaseMonsters(player, 0x1a7b); }
int Ov002_EndPhaseLimiterRemoval(int player) { return Ov002_DestroyEndPhaseMonsters(player, 0x1409); }
int Ov002_EndPhaseCard4919(int player) { return Ov002_DestroyEndPhaseMonsters(player, 0x1337); }
int Ov002_EndPhaseWildNaturesRelease(int player) { return Ov002_DestroyEndPhaseMonsters(player, 0x16ce); }
int Ov002_EndPhaseArchfiendsRoar(int player) { return Ov002_DestroyEndPhaseMonsters(player, 0x16a4); }
int Ov002_EndPhaseCard6262(int player) { return Ov002_DestroyEndPhaseMonsters(player, 0x1876); }
int Ov002_EndPhaseCelestialTransformation(int player) { return Ov002_DestroyEndPhaseMonsters(player, 0x1a31); }
int Ov002_EndPhaseRitualForegone(int player) { return Ov002_DestroyEndPhaseMonsters(player, 0x1af4); }
int Ov002_EndPhaseInstantFusion(int player) { return Ov002_DestroyEndPhaseMonsters(player, 0x1af5); }
int Ov002_EndPhaseOverDestiny(int player) { return Ov002_DestroyEndPhaseMonsters(player, 0x1b27); }
int Ov002_EndPhaseDarkNecrofear(int player) { return Ov002_TriggerEndPhaseGraveEffect(player, 0x1466); }
int Ov002_EndPhaseManticoreOfDarkness(int player) { return Ov002_TriggerEndPhaseGraveEffect(player, 0x16f9); }
int Ov002_EndPhaseCard6198(int player) { return Ov002_TriggerEndPhaseGraveEffect(player, 0x1836); }
int Ov002_EndPhaseHeliosDuoMegistus(int player) { return Ov002_TriggerEndPhaseGraveEffect(player, 0x19f7); }
int Ov002_EndPhaseHeliosTrisMegistus(int player) { return Ov002_TriggerEndPhaseGraveEffect(player, 0x19f8); }
int Ov002_EndPhaseCard6815(int player) { return Ov002_TriggerEndPhaseGraveEffect(player, 0x1a9f); }
int Ov002_EndPhaseHumanWaveTactics(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x17b2); }
int Ov002_EndPhaseLittleWinguard(int player) { return Ov002_ScanPlayerMonsterEffects(player, 0x12a3); }
int Ov002_EndPhaseEctoplasmer(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x12dc); }
int Ov002_EndPhaseLabyrinthOfNightmare(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x17b6); }
int Ov002_EndPhaseCard6514(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x1972); }
int Ov002_EndPhaseGreed(int player) { (void)player; return Ov002_ScanBothBackRowEffects(0x1802); }
