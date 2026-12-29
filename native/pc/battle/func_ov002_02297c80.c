#include "ai.h"
extern const PcAiEntry gOv002_AiBattleCards[];
extern const PcAiEntry gOv002_AiNoAttackCardRules[];

int Ov002_AiTryBattleCards(int thing, int flag) {
    unsigned int i;
    const PcAiEntry *rec;
    for (i = 0, rec = gOv002_AiBattleCards; i < 4; i++, rec++) {
        if (Ov002_AiTryActivateCard(thing, rec))
            return 1;
    }
    if (flag != 0)
        return 0;
    {
        const PcAiEntry *rec2;
        unsigned int j;
        for (j = 0, rec2 = gOv002_AiNoAttackCardRules; j < 5; j++, rec2++) {
            if (Ov002_AiTryActivateCard(thing, rec2))
                return 1;
        }
    }
    return 0;
}
