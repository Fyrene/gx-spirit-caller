#include "ai.h"
struct D524 {
    char _pad[8];
    int field_8;
};

extern const PcAiEntry gOv002_AiOpeningPlayRules[67];
extern struct D524 gOv002_AiState;

extern int Ov002_AiShouldSetBackRow(int self, int x);
extern int Ov002_AiTrySetSpellOrTrap(int self);
extern int Ov002_AiTryEffectsAndFlips(int self);
extern int Ov002_AiTrySpecialSummon(int self, int x);

int Ov002_AiRunOpeningPlays(void) {
    int self = gOv002_Duel.turnPlayer;
    unsigned int i;
    const PcAiEntry *rec;

    switch (gOv002_AiState.field_8) {
    case 0:
        rec = gOv002_AiOpeningPlayRules;
        for (i = 0; i < 0x43; i++) {
            if (Ov002_AiTryActivateCard(self, rec) != 0) {
                return 0;
            }
            rec++;
        }
        (gOv002_AiState.field_8)++;
        /* fallthrough */
    case 1:
        if (Ov002_AiShouldSetBackRow(self, 0) != 0) {
            if (Ov002_AiTrySetSpellOrTrap(self) != 0) {
                return 0;
            }
        }
        (gOv002_AiState.field_8)++;
        /* fallthrough */
    case 2:
        if (Ov002_AiTryEffectsAndFlips(self) != 0) {
            return 0;
        }
        (gOv002_AiState.field_8)++;
        /* fallthrough */
    case 3:
        if (Ov002_AiTrySpecialSummon(self, 0) != 0) {
            return 0;
        }
        (gOv002_AiState.field_8)++;
        /* fallthrough */
    default:
        return 1;
    }
}
