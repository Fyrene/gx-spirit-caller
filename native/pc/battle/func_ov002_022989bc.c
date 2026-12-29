#include "ai.h"
extern int gOv002_AiState[];
extern const PcAiEntry gOv002_AiClosingPlayCards[];

extern int Ov002_CountFreeSpellZones(int);
extern int Ov002_CanSetSpellOrTrap(int);
extern int Ov002_AiShouldUseHandCard(int);
extern int Ov002_AiShouldSetBackRow(int, int);
extern int Ov002_AiTrySetSpellOrTrap(int);

int Ov002_AiRunClosingPlays(void)
{
    int p = gOv002_Duel.turnPlayer;
    unsigned int i;

    switch (gOv002_AiState[2]) {
    case 0:
        for (i = 0; i < 0x57; i++) {
            if (Ov002_AiTryActivateCard(p, &gOv002_AiClosingPlayCards[i]) != 0) {
                return 0;
            }
        }
        gOv002_AiState[2]++;
        /* fall through */
    case 1:
        if (Ov002_CountFreeSpellZones(p) >= 2 && Ov002_CanSetSpellOrTrap(p) != 0
            && Ov002_AiShouldUseHandCard(p) != 0 && Ov002_AiShouldSetBackRow(p, 1) != 0) {
            if (Ov002_AiTrySetSpellOrTrap(p) != 0) {
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
