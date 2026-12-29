/* Standby checks from 02267fd4. The original thunks consume only the
 * player argument. Keep the same callee and literal card and zone IDs. */
#include "standby.h"
#include "duel_commands.h"

extern int Ov002_ScanStandbyMonsterEffects(int, int);
extern int Ov002_ScanStandbySpellTrapEffects(int, int);
extern int Ov002_TriggerUnusedStandbyGraveCard(unsigned, int);
extern int Ov002_TriggerSavedStandbyEffect(int, int, int);
extern int Ov002_OfferStandbyEffect(int, int);
extern int Ov002_StandbyBottomlessShiftingSand(int);
extern int Ov002_StandbyCard6005(unsigned);
extern int Ov002_StandbyDimensionhole(int);
extern int Ov002_StandbyCard6658(int);
extern int Ov002_StandbyCard4920(int);
extern int Ov002_StandbyMarieTheFallenOne(int);
extern int Ov002_StandbyGraverobbersRetribution(int);
extern int Ov002_StandbyMucusYolk(int);
extern int Ov002_StandbyMirageOfNightmare(int);
extern int Ov002_TriggerStandbyLevelUpEffects(unsigned);
extern int Ov002_StandbyClockTowerPrison(int);
extern int Ov002_StandbyBurningLand(int);
extern int Ov002_StandbyCard4976(int);
extern int Ov002_StandbyCard6757(int);
extern int Ov002_StandbyBlastSphere(int);
extern int Ov002_StandbyAdhesiveExplosive(int);
extern int Ov002_StandbyMinorGoblinOfficial(int);
extern int Ov002_StandbyCard6608(int);
extern int Ov002_StandbySnatchSteal(int);
extern int Ov002_StandbyCard6263(int);
extern int Ov002_StandbyTheEyeOfTruth(int);
extern int Ov002_StandbyCard6755(int);
extern int Ov002_StandbyFallingDown(int);
extern int Ov002_StandbyFutureFusion(int);
extern int Ov002_StandbyCard6287Opponent(int);
extern int Ov002_StandbyCard5776(int);
extern int Ov002_StandbyInspection(int);
extern int Ov002_StandbyCard5253(int);

static int side_func_ov002_02267338(int a) { return Ov002_StandbyCard6005((unsigned)a); }
static int Ov002_StandbySinisterSerpent(int a) { return Ov002_TriggerUnusedStandbyGraveCard(a, 0x1181); }
static int Ov002_StandbyTreebornFrog(int a) { return Ov002_TriggerUnusedStandbyGraveCard(a, 0x19cb); }
static int Ov002_StandbyCard5200(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1450); }
static int Ov002_StandbyDancingFairy(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1451); }
static int Ov002_StandbyCard5204(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1454); }
static int Ov002_StandbyLifeAbsorbingMachine(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x14c0); }
static int Ov002_StandbyWhiteMagicianPikeru(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1757); }
static int Ov002_StandbyCard6605(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x19cd); }
static int Ov002_StandbyBowganian(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1637); }
static int Ov002_StandbyMaskOfDispel(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x13f0); }
static int Ov002_StandbyMaskOfTheAccursed(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x13f3); }
static int Ov002_StandbyNightmareWheel(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x14b2); }
static int Ov002_StandbyOminousFortunetelling(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x1519); }
static int Ov002_StandbyEbonMagicianCurran(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x191d); }
static int Ov002_StandbyCard6606(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x19ce); }
static int Ov002_StandbyCard5886(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x16fe); }
static int Ov002_StandbyCard6392(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x18f8); }
static int Ov002_StandbyCard4586(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x11ea); }
static int Ov002_StandbyCard5518(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x158e); }
static int Ov002_StandbyCard4423(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1147); }
static int Ov002_StandbyBlindDestruction(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x1494); }
static int Ov002_StandbyNeedleWall(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x1545); }
static int Ov002_StandbyDangerousMachineTYPE6(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x1738); }
static int Ov002_StandbyCard5453(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x154d); }
static int Ov002_StandbyExodiaNecross(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1645); }
static int Ov002_StandbyCard5952(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1740); }
static int Ov002_StandbyCard5646(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x160e); }
static int side_func_ov002_02267644(int a) { return Ov002_TriggerStandbyLevelUpEffects((unsigned)a); }
static int Ov002_StandbyJigenBakudan(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1282); }
static int Ov002_StandbyCard4559(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x11cf); }
static int Ov002_StandbyLavaGolem(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1578); }
static int Ov002_StandbyCard5483(int a) { return Ov002_TriggerSavedStandbyEffect(a, 0xe, 0x156b); }
static int Ov002_StandbyVampireLord(int a) { return Ov002_TriggerSavedStandbyEffect(a, 0xe, 0x1522); }
static int Ov002_StandbySacredPhoenixOfNephthys(int a) { return Ov002_TriggerSavedStandbyEffect(a, 0xe, 0x185c); }
static int Ov002_StandbyDestinyHeroCaptainTenacious(int a) { return Ov002_ScanStandbyMonsterEffects(a, 0x1a03); }
static int Ov002_StandbyDestinyHeroFearMonger(int a) { return Ov002_TriggerSavedStandbyEffect(a, 0xe, 0x1a64); }
static int Ov002_StandbyCard6754(int a) { return Ov002_TriggerSavedStandbyEffect(a, 0xe, 0x1a62); }
static int Ov002_StandbyCard6110(int a) { return Ov002_TriggerSavedStandbyEffect(a, 0xe, 0x17de); }
static int Ov002_StandbyRevivalJam(int a) { return Ov002_TriggerSavedStandbyEffect(a, 0xe, 0x13c7); }
static int Ov002_StandbyCard6287TurnPlayer(int a) { return Ov002_TriggerSavedStandbyEffect(a, 0xe, 0x188f); }
static int Ov002_StandbyJamBreedingMachine(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x13ff); }
static int Ov002_StandbyWeaponChange(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x175d); }
static int Ov002_StandbyRecycle(int a) { return Ov002_OfferStandbyEffect(a, 0x16d5); }
static int Ov002_StandbySenriEye(int a) { return Ov002_ScanStandbySpellTrapEffects(a, 0x1628); }

const StandbyCheck pc_standby_checks[4] = {
    Ov002_StandbyBottomlessShiftingSand,
    side_func_ov002_02267338,
    Ov002_StandbySinisterSerpent,
    Ov002_StandbyTreebornFrog,
};

const StandbyCheck pc_standby_effects[67] = {
    Ov002_StandbyDimensionhole,
    Ov002_StandbyCard6658,
    Ov002_StandbyCard4920,
    Ov002_StandbyCard5200,
    Ov002_StandbyDancingFairy,
    Ov002_StandbyCard5204,
    Ov002_StandbyMarieTheFallenOne,
    Ov002_StandbyLifeAbsorbingMachine,
    Ov002_StandbyWhiteMagicianPikeru,
    Ov002_StandbyCard6605,
    Ov002_StandbyBowganian,
    Ov002_StandbyGraverobbersRetribution,
    Ov002_StandbyMaskOfDispel,
    Ov002_StandbyMaskOfTheAccursed,
    Ov002_StandbyNightmareWheel,
    Ov002_StandbyOminousFortunetelling,
    Ov002_StandbyEbonMagicianCurran,
    Ov002_StandbyCard6606,
    Ov002_StandbyCard5886,
    Ov002_StandbyCard6392,
    Ov002_StandbyCard4586,
    Ov002_StandbyCard5518,
    Ov002_StandbyCard4423,
    Ov002_StandbyBlindDestruction,
    Ov002_StandbyNeedleWall,
    Ov002_StandbyDangerousMachineTYPE6,
    Ov002_StandbyMucusYolk,
    Ov002_StandbyCard5453,
    Ov002_StandbyExodiaNecross,
    Ov002_StandbyMirageOfNightmare,
    Ov002_StandbyCard5952,
    Ov002_StandbyCard5646,
    side_func_ov002_02267644,
    Ov002_StandbyJigenBakudan,
    Ov002_StandbyClockTowerPrison,
    Ov002_StandbyCard4559,
    Ov002_StandbyBurningLand,
    Ov002_StandbyLavaGolem,
    Ov002_StandbyCard4976,
    Ov002_StandbyCard6757,
    Ov002_StandbyBlastSphere,
    Ov002_StandbyAdhesiveExplosive,
    Ov002_StandbyMinorGoblinOfficial,
    Ov002_StandbyCard6608,
    Ov002_StandbySnatchSteal,
    Ov002_StandbyCard6263,
    Ov002_StandbyTheEyeOfTruth,
    Ov002_StandbyCard6755,
    Ov002_StandbyFallingDown,
    Ov002_StandbyFutureFusion,
    Ov002_StandbyCard5483,
    Ov002_StandbyVampireLord,
    Ov002_StandbySacredPhoenixOfNephthys,
    Ov002_StandbyDestinyHeroCaptainTenacious,
    Ov002_StandbyDestinyHeroFearMonger,
    Ov002_StandbyCard6754,
    Ov002_StandbyCard6110,
    Ov002_StandbyRevivalJam,
    Ov002_StandbyCard6287TurnPlayer,
    Ov002_StandbyCard6287Opponent,
    Ov002_StandbyJamBreedingMachine,
    Ov002_StandbyWeaponChange,
    Ov002_StandbyCard5776,
    Ov002_StandbyInspection,
    Ov002_StandbyRecycle,
    Ov002_StandbyCard5253,
    Ov002_StandbySenriEye,
};

/* 02267fd4 case 1. Preserve the slot cursor when an effect blocks.
 * The four initial checks run again on each update. */
int pc_standby_scan(void)
{
    Ov002Duel *duel = &gOv002_Duel;
    int player = duel->turnPlayer;
    for (unsigned i = 0; i < 4; ++i)
        if (!pc_standby_checks[i](player))
            return 0;
    while (duel->unk1d24 < 67) {
        if (!pc_standby_effects[duel->unk1d24](player))
            return 0;
        duel->scanIndex = 0;
        ++duel->unk1d24;
    }
    return 1;
}

/* 02267644. Read the player directly, avoiding the original conversion
 * of the entire address to a 32-bit unsigned intermediate. */
int Ov002_TriggerStandbyLevelUpEffects(unsigned player)
{
    Ov002Duel *duel = &gOv002_Duel;
    const Ov002Player *p = &duel->players[player & 1];
    while (duel->scanIndex < 5) {
        unsigned i = duel->scanIndex;
        int id = Ov002_GetSlotCardId(player, i);
        switch (id) {
        case 0x17d1: case 0x17d5: case 0x17d9:
        case 0x1812: case 0x1814: case 0x1817:
        case 0x1822: case 0x185e: case 0x1ad6:
        case 0x1ad7: case 0x1adc: case 0x1add:
            if (p->slots[i].active) {
                const Ov002CardWord *card = &p->slots[i].card;
                Ov002_TryTriggerEffect((player << 31) | 0x04200000u | (i << 16) | (u16)id,
                                    (u16)(card->player + (card->index << 1)), 0);
                ++duel->scanIndex;
                return 0;
            }
            break;
        }
        ++duel->scanIndex;
    }
    return 1;
}
