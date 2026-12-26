#include "effect_audio.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "Audio line %d failed: %s\n", __LINE__, #x); return 1; } } while (0)
int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
    void *s = func_02006c0c("sound/sound_data.sdat",4,0);
    void *h = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(s && h && card_length(s) == 15573728);
    CHECK(!pc_effect_attach(s,63) && !pc_effect_attach(s,card_length(s)-1));
    CHECK(pc_effect_attach(s,card_length(s)));
    CHECK(pc_sound_open(h,card_length(h),pc_effect_driver()));
    CHECK(!Sound_PlayMusic(35,1,0,-1));
    static int16_t pcm[120000];
    unsigned count = 0, hash = 2166136261u;
    size_t samples = 0;
    for (int id = 49; id < 205; ++id) {
        if (!Sound_PlayEffect(id,-1,0,1))
            continue;
        size_t n = pc_effect_mix(pcm,120000);
        CHECK(n && n < 120000 && !pc_effect_mix(pcm+n,1));
        int nonzero = 0;
        for (size_t j = 0; j < n; ++j) {
            hash = (hash ^ (uint16_t)pcm[j])*16777619u;
            nonzero |= pcm[j];
        }
        CHECK(nonzero);
        samples += n;
        count++;
    }
    printf("Single effects %u samples %zu hash %08x\n",count,samples,hash);
    CHECK(count == 101 && samples == 2776576 && hash == 0xe7ccaebeu);
    CHECK(Sound_PlayEffect(56,-1,0,1) && Sound_PlayEffect(58,-1,0,1));
    CHECK(pc_effect_mix(pcm,300) == 300);
    CHECK(Sound_SetPitch(56,128,2,0));
    CHECK(Sound_FadeOut(56,1) && Sound_FadeOut(58,1));
    CHECK(pc_effect_mix(pcm,400) == PC_EFFECT_HZ/60);
    pc_sound_close();
    pc_effect_detach();
    return 0;
}
