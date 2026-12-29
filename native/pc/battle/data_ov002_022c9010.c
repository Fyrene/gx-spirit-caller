#include "ai.h"

int Ov002_AiAlwaysAcceptCard(void);
static int use_func_ov002_0229110c(PcAiCard *card, PcAiCard *other)
{
    (void)card;
    (void)other;
    return Ov002_AiAlwaysAcceptCard();
}

int Ov002_AiUsesBeastSoulSwap(PcAiCard *, PcAiCard *);
int Ov002_AiUsesSpiritualEarthArtKurogane(PcAiCard *, PcAiCard *);
int Ov002_AiUsesDeFusion(PcAiCard *, PcAiCard *);

const PcAiEntry gOv002_AiNoAttackCardRules[5] = {
    { 0x15e4, use_func_ov002_0229110c },
    { 0x192f, use_func_ov002_0229110c },
    { 0x13fe, Ov002_AiUsesDeFusion },
    { 0x1889, Ov002_AiUsesBeastSoulSwap },
    { 0x1927, Ov002_AiUsesSpiritualEarthArtKurogane },
};
