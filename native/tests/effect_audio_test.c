#include "effect_audio.h"
#include "card.h"
#include <stdio.h>
#include <math.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr, "Audio line %d failed: %s\n", __LINE__, #x); return 1; } } while (0)
int main(int argc, char **argv) {
    CHECK(argc == 2 && card_open_eur(argv[1]));
    void *s = func_02006c0c("sound/sound_data.sdat",4,0);
    void *h = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(s && h && card_length(s) == 15573728);
    CHECK(!pc_effect_attach(s,63) && !pc_effect_attach(s,card_length(s)-1));
    CHECK(!Sound_SetCaptureEffect(0));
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
    CHECK(count == 101 && samples == 2776576 && hash == 0x50da8f37u);
    CHECK(Sound_PlayEffect(56,-1,0,1) && Sound_PlayEffect(58,-1,0,1));
    CHECK(pc_effect_mix(pcm,300) == 300);
    CHECK(Sound_SetPitch(56,128,2,0));
    CHECK(Sound_FadeOut(56,1) && Sound_FadeOut(58,1));
    /* The game owns the control clock, including for a short device write. */
    CHECK(pc_effect_mix(pcm,PC_EFFECT_HZ/60) == PC_EFFECT_HZ/60);
    pc_sound_update();
    CHECK(!pc_effect_mix(pcm,400-PC_EFFECT_HZ/60));
    /* Counts derived from the nine EUR STRM headers at 32728 Hz. */
    CHECK(Sound_SetCaptureEffect(0) && Sound_SetCaptureEffect(2) && Sound_SetCaptureEffect(0));
    static const unsigned frames[] = {81801,127482,132868,199027,148831,222537,206712,192430,2038813};
    for (int id = 40; id <= 48; ++id) {
        CHECK(Sound_PlayMusic(id, 1, 0, -1));
        unsigned left = frames[id - 40];
        int distinct = 0;
        while (left) {
            unsigned n = left < 509 ? left : 509;
            CHECK(Sound_GetCurrentMusic() == id);
            CHECK(pc_audio_stereo(pcm, n) == n);
            for (unsigned j = 0; j < n; ++j)
                distinct |= pcm[j*2] != pcm[j*2+1];
            left -= n;
        }
        CHECK(Sound_GetCurrentMusic() == -1 && !pc_audio_stereo(pcm, 1));
        printf("Stream %d frames %u distinct %d\n", id, frames[id - 40], distinct);
        CHECK(distinct);
    }
    int16_t dry[1024], wet[1024];
    CHECK(Sound_PlayMusic(48, 1, 0, -1) && pc_audio_stereo(dry, 512) == 512);
    CHECK(Sound_FadeOut(48, 0));
    NNS_SndCaptureStopEffect(); /* Start at a known capture boundary. */
    CHECK(Sound_SetCaptureEffect(1) && Sound_PlayMusic(48, 1, 0, -1));
    CHECK(pc_audio_stereo(wet, 1) == 1 && pc_audio_stereo(wet+2, 511) == 511);
    for (unsigned j = 0; j < 1024; j += 2) {
        /* Independent time-domain reference inside the first capture block. */
        double f = 2.0 * PC_EFFECT_HZ / (16756991.0 / 512) - 1;
        int a = j < 2 ? 0 : dry[j-2] - dry[j-1];
        int b = j < 4 ? 0 : dry[j-4] - dry[j-3];
        int d = (int)lround(a + (b-a)*f);
        int l = dry[j] + d, r = dry[j+1] - d;
        CHECK(wet[j] == (l < -32768 ? -32768 : l > 32767 ? 32767 : l));
        CHECK(wet[j+1] == (r < -32768 ? -32768 : r > 32767 ? 32767 : r));
    }
    CHECK(Sound_SetCaptureEffect(3) && pc_audio_stereo(wet, 512) == 512);
    for (unsigned j = 0; j < 1024; j += 2)
        CHECK(wet[j] == wet[j+1]);
    pc_sound_close();
    pc_effect_detach();
    CHECK(!Sound_SetCaptureEffect(1));
    return 0;
}
