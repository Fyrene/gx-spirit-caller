#include "ai.h"

int Ov002_AiUsesWildNaturesRelease(PcAiCard *, PcAiCard *);
int Ov002_AiOpponentHasDefenseMonster(PcAiCard *, PcAiCard *);

const PcAiEntry gOv002_AiBattleCards[4] = {
    { 0x16ce, Ov002_AiUsesWildNaturesRelease },
    { 0x15f2, Ov002_AiOpponentHasDefenseMonster },
    { 0x14e3, Ov002_AiOpponentHasDefenseMonster },
    { 0x12bf, Ov002_AiOpponentHasDefenseMonster },
};
