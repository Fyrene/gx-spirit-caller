#include "ai.h"

int func_ov002_0229110c(void);
static int use_func_ov002_0229110c(PcAiCard *card, PcAiCard *other)
{
    (void)card;
    (void)other;
    return func_ov002_0229110c();
}

int Ov002_AiUsesBeastSoulSwap(PcAiCard *, PcAiCard *);
int Ov002_AiUsesSpiritualEarthArtKurogane(PcAiCard *, PcAiCard *);
int Ov002_AiUsesDeFusion(PcAiCard *, PcAiCard *);

const PcAiEntry data_ov002_022c9010[5] = {
    { 0x15e4, use_func_ov002_0229110c },
    { 0x192f, use_func_ov002_0229110c },
    { 0x13fe, Ov002_AiUsesDeFusion },
    { 0x1889, Ov002_AiUsesBeastSoulSwap },
    { 0x1927, Ov002_AiUsesSpiritualEarthArtKurogane },
};
