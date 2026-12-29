#include "posture.h"
extern int gOv002_AiState;
extern int Ov002_AiGetCardPositionPreference(int a, int b, int c, int d);
extern int Ov002_AiWeighBattlePosition(int a, int x, int y);

int Ov002_AiChooseSummonPosition(int a, int b, int c, int d, u16 *entries, int arg6) {
    Ov002CardStats buf;
    int r;
    gOv002_AiState = a;
    r = Ov002_AiGetCardPositionPreference(a, b, c, arg6);
    if (r != -1)
        return r;
    Ov002_AiPredictSummonedStats(a, b, d, entries, &buf);
    r = Ov002_AiWeighBattlePosition(a, buf.attack, buf.defense);
    if (r != -1)
        return r;
    return buf.attack <= buf.defense;
}
