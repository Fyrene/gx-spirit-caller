#include "ai.h"
struct State524 {
    int pad[2];
    int step;
};


extern struct State524 gOv002_AiState;

extern int Ov002_AiTrySpecialSummon(int obj, int a);
extern int Ov002_AiTryEffectsAndFlips(int obj);
extern int Ov002_AiTryChangePosition(int obj, int a, int b);

int Ov002_AiRunLateSummonsAndPositions(void)
{
    int obj = gOv002_Duel.turnPlayer;
    int i;

    switch (gOv002_AiState.step) {
    case 0:
        if (Ov002_AiTrySpecialSummon(obj, 1)) {
            return 0;
        }
        gOv002_AiState.step++;
        /* fall through */
    case 1:
        if (Ov002_AiTryEffectsAndFlips(obj)) {
            return 0;
        }
        gOv002_AiState.step++;
        /* fall through */
    case 2:
        for (i = 0; i <= 4; i++) {
            if (Ov002_AiTryChangePosition(obj, i, 1)) {
                return 0;
            }
        }
        return 1;
    default:
        return 1;
    }
}
