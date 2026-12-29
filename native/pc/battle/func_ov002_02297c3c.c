#include "ai.h"


extern const PcAiEntry gOv002_AiMainPhaseOneCards[];

int Ov002_AiTryMainPhaseOneCards(int thing) {
    const PcAiEntry *rec;
    unsigned int i;
    for (i = 0, rec = gOv002_AiMainPhaseOneCards; i < 0xb9; i++, rec++) {
        if (Ov002_AiTryActivateCard(thing, rec))
            return 1;
    }
    return 0;
}
