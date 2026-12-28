/* Exercise resident EUR effect requests without mixing any archive samples. */
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include "card.h"
#include "effect_audio.h"

int main(int argc, char **argv) {
    assert(argc == 2 && card_open_eur(argv[1]));
    void *s = func_02006c0c("sound/sound_data.sdat",4,0);
    void *h = func_02006c0c("sound/ds_data_hed.sdat",4,0);
    assert(s && h && pc_effect_attach(s,card_length(s)));
    assert(pc_sound_open(h,card_length(h),pc_effect_driver()));
    int accepted[156], n = 0;
    for (int id = 49; id < 205; ++id) {
        int result = Sound_PlayEffect(id,-1,0,1);
        if (!result) continue;
        assert(result == 20 && Sound_GetStatus(id) == 8);
        accepted[n++] = id;
        assert(Sound_FadeOut(id,0) && !Sound_GetStatus(id));
    }
    assert(n == 101);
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
