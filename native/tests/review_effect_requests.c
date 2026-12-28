/* Exercise resident EUR effect requests without mixing any archive samples. */
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "card.h"
#include "effect_audio.h"
#include "duel_video.h"
#include "duel_host.h"
#include "game/scene2d.h"

static unsigned observed;
static void observe_blank(void) {
    observed = pc_sound_elapsed();
}

static unsigned word(const uint8_t *p) {
    return p[0] | p[1]<<8 | p[2]<<16 | (unsigned)p[3]<<24;
}
int main(int argc, char **argv) {
    assert(argc == 2 && card_open_eur(argv[1]));
    void *s = func_02006c0c("sound/sound_data.sdat",4,0);
    void *h = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    assert(s && h && pc_effect_attach(s,card_length(s)));
    assert(pc_sound_open(h,card_length(h),pc_effect_driver()));
    const uint8_t *header = h;
    const PcSoundRecord *records = (const void *)(header+20+word(header+12)+word(header+16));
    int accepted[156], n = 0;
    for (int id = 49; id < 205; ++id) {
        int result = Sound_PlayEffect(id,-1,0,1);
        if (!result) continue;
        assert(result == 20 && Sound_GetStatus(id) == 8);
        accepted[n++] = id;
        assert(Sound_FadeOut(id,0) && !Sound_GetStatus(id));
    }
    assert(n == 101);
    VBlank_SetCallback(observe_blank);
    int single = 0, multi = 0, delayed = 0;
    for (int i = 0; i < n; ++i) {
        int id = accepted[i];
        int delay = 2*(records[id].attr & 15);
        if (delay) {
            ++delayed;
            int limit = 1+(records[id].limit & 15);
            for (int j = 0; j < limit; ++j)
                assert(Sound_PlayEffect(id,-1,0,1) == 20-j);
            for (int j = 0; j < delay; ++j) {
                assert(!Sound_PlayEffect(id,-1,0,1));
                pc_vblank();
                assert(observed == (unsigned)j+1);
            }
            assert(Sound_PlayEffect(id,-1,0,1) == 20);
            pc_sound_update();
            assert(Sound_FadeOut(id,0) && !Sound_GetStatus(id));
            /* The foreground update consumes the preceding blanks and
             * then waits for one more. First update has a minimum of 1. */
            for (int j = 0; j < limit; ++j)
                assert(Sound_PlayEffect(id,-1,0,1) == 20-j);
            for (int j = 1; j < delay; ++j) {
                assert(!Sound_PlayEffect(id,-1,0,1));
                assert(pc_finish_tick() && pc_sound_elapsed() == 1);
            }
            assert(Sound_PlayEffect(id,-1,0,1) == 20);
            assert(Sound_FadeOut(id,0) && !Sound_GetStatus(id));
            pc_sound_update();
        }
        assert(!Sound_PlayEffect(id,16,0,1) && !Sound_PlayEffect(id,-2,0,1));
        for (int slot = 0; slot < 16; ++slot) {
            int fixed = !(records[id].limit & 15);
            assert(Sound_PlayEffect(id,slot,0,1) == (fixed ? 5+slot : 20));
            assert(Sound_GetStatus(id) == 8);
            assert(Sound_FadeOut(id,0) && !Sound_GetStatus(id));
            if (fixed) ++single;
            else ++multi;
        }
    }
    VBlank_ClearCallback();
    assert(single == 1216 && multi == 400 && delayed == 6);
    printf("explicit effects %d pinned %d shared\n", single, multi);
    for (int i = 0; i < n; ++i) {
        assert(Sound_PlayEffect(accepted[i],-1,0,1) == 20-i%16);
        if (i >= 16) assert(!Sound_GetStatus(accepted[i-16]));
        assert(Sound_GetStatus(accepted[i]) == 8);
    }
    pc_sound_close();
    pc_effect_detach();
    printf("resident effects %d accepted, %d replacements\n", n, n-16);
    return 0;
}
