#include "summon.h"
/* Ov002_AiPickSummonForBattle: which card in the hand is best for the computer to summon, or -1. `flag` is 1
 * for cards that need tributes only, 0 for cards that need none, -1 for any card. The first five slots
 * of both players are saved, each card is tried on the real duel state, and the saved slots are put
 * back. */
#include "game/ov002_core.h"
#include "game/ov002_duel.h"

typedef struct {
    char pad[0x1d4];
    u32 otherRemoved; /* 0x1d4: the opponent's cards removed; Ov002_AiSimulateBattle counts them */
    int ownCards;     /* 0x1d8: cards left in the first five slots after the trial */
    int otherCards;
} TrialState;

extern TrialState gOv002_AiState;
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountsAsTwoTributes(int self, int id, int player, int slot);
extern void Ov002_ComputeCardStats(int player, int slot, Ov002CardStats *stats);
extern int Ov002_GetNormalSummonOrSetMask(int player, int copy);
extern int Ov002_AiGetCardPositionPreference(int player, int id, int flag, int other);
extern int Ov002_AiShouldKeepCard(int player, int level, int id);
extern int Ov002_AiPickNextTribute(int player, int id, int mode, int count, u16 *list);
extern int Ov002_AiGetTributeCount(int player, int copy, int flag);
extern void Ov002_AiSimulateAttackPositions(int player);
extern int Ov002_AiSimulateSummon(int player, int id, u16 value, int count, u16 *list);
extern int Ov002_AiSimulateBattle(int player);
extern int Ov002_AiGetPredictedBattleDamage(int player);

int Ov002_AiPickSummonForBattle(int player, int flag) {
    int id;
    char backup[0xc8];
    int used;
    Ov002CardStats stats;
    u32 i;
    int best = -1;
    int score = Ov002_AiGetPredictedBattleDamage(player);
    u32 kept = gOv002_AiState.otherRemoved;
    int slot;
    int n;
    int result;
    int better;
    int j;
    for (i = 0; i < gOv002_Duel.players[player & 1].handCount; i++) {
        u16 list[4];
        int packed;
        id = gOv002_Duel.players[player & 1].hand[i].id;
        if (!(Ov002_GetNormalSummonOrSetMask(player, gOv002_Duel.players[player & 1].hand[i].index * 2 +
                                              gOv002_Duel.players[player & 1].hand[i].player) &
              0x10)) {
            continue;
        }
        if (Ov002_AiShouldKeepCard(player, 2, (u16)id) != 0) {
            continue;
        }
        if (Ov002_AiGetCardPositionPreference(player, id, 0, 0) == 1) {
            continue;
        }
        n = Ov002_AiGetTributeCount(player,
                                gOv002_Duel.players[player & 1].hand[i].index * 2 +
                                    gOv002_Duel.players[player & 1].hand[i].player,
                                0);
        int valid = 1;
        if (flag == (n == 0)) {
            continue;
        }
        j = 0;
        while (j < n) {
            packed = Ov002_AiPickNextTribute(player, id, 0, j, list);
            if (packed < 0) {
                valid = 0;
                break;
            }
            /* A card that counts as two tributes is entered twice. */
            if (Ov002_CountsAsTwoTributes(player, id, (u8)packed, (u8)((u16)packed >> 8)) != 0) {
                list[j++] = packed;
            }
            list[j++] = packed;
        }
        if (!valid) {
            continue;
        }
        better = 0;
        Ov002_AiSaveMonsterRows(backup, player);
        Ov002_AiSimulateAttackPositions(player);
        slot = Ov002_AiSimulateSummon(player, id, 0, n, list);
        if (slot >= 0) {
            Ov002_ComputeCardStats(player, slot, &stats);
        }
        result = Ov002_AiSimulateBattle(player);
        gOv002_AiState.ownCards = Ov002_CountMonsters(player);
        gOv002_AiState.otherCards = Ov002_CountMonsters(1 - player);
        used = slot >= 0 && (gOv002_Duel.players[player & 1].slots[slot].flags >> 22 & 1);
        Ov002_AiRestoreMonsterRows(backup, player);
        if (slot >= 0 && stats.attack >= 900 && used != 0) {
            if (score < result) {
                better = 1;
            }
            if (result == score && kept < gOv002_AiState.otherRemoved) {
                if (gOv002_AiState.ownCards != 0) {
                    better = 1;
                }
            }
            if (better) {
                kept = gOv002_AiState.otherRemoved;
                score = result;
                best = i;
            }
        }
    }
    return best;
}
