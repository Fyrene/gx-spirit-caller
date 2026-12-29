extern int gOv002_AiState[];
extern char data_ov002_022d016c[];
extern int Ov002_AiTrySpecialSummon(int a, int b);
extern int Ov002_AiTryEffectsAndFlips(int a);
extern int Ov002_AiGetPredictedBattleDamage(int a);
extern int Ov002_AiTryChangePosition(int a, int b, int c);

int Ov002_AiRunBattlePreparation(void)
{
    int a = *(int *)(data_ov002_022d016c + 0xcec);
    int i;
    switch (gOv002_AiState[2]) {
    case 0:
        if (*(unsigned int *)(data_ov002_022d016c + 0xcf8) >= 3) return 1;
        if (Ov002_AiTrySpecialSummon(a, 0)) return 0;
        gOv002_AiState[2]++;
        /* fall through */
    case 1:
        if (Ov002_AiTryEffectsAndFlips(a)) return 0;
        gOv002_AiState[2]++;
        /* fall through */
    case 2:
        Ov002_AiGetPredictedBattleDamage(a);
        for (i = 0; i <= 4; i++) {
            if (Ov002_AiTryChangePosition(a, i, 0)) return 0;
        }
        gOv002_AiState[2]++;
        /* fall through */
    case 3:
        if (Ov002_AiTryEffectsAndFlips(a)) return 0;
        gOv002_AiState[2]++;
        /* fall through */
    case 4:
        return 1;
    default:
        return 1;
    }
}
