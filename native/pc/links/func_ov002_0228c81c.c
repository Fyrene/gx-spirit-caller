extern int gOv002_AiState;
extern int Ov002_GetFittingSlotsInCurrentMode(void *a);
extern int Ov002_AiPickMaskedMonsterByStats(int a, unsigned int b, int c, int d);

int Ov002_AiPickFittingMonsterExcept(void *a, int b, int c, int d, int e)
{
    unsigned int v = Ov002_GetFittingSlotsInCurrentMode(a);
    /* A skip of -1 means no slot. Never shift by a negative count. */
    unsigned int bit = (unsigned int)e + 16u * (unsigned int)b;
    if (bit < 32) v &= ~(1u << bit);
    gOv002_AiState = b;
    return Ov002_AiPickMaskedMonsterByStats(b, v, c, d);
}
