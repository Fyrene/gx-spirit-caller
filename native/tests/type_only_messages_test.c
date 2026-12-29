/* Compare the typed PC handlers with the EUR C, including the whole
 * pointer-free message prefix and the exact effect and sound requests. */
#include "message/states.h"
#include "game/scene2d.h"
#include "game/ov002_duel.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int active, id; } Pair;
Pair eur_gOv002_SpriteEffects[16];
int eur_gOv002_DuelStatus[2];
extern int gOv002_DuelInfo[];
#define BOTH(s) extern int eur_func_ov002_022##s(char *);
BOTH(baf44) BOTH(bb074) BOTH(bb4b8) BOTH(bd9c0) BOTH(bb6fc) BOTH(bb84c) BOTH(bb9d8) BOTH(bbb18) BOTH(bd080) BOTH(bd2c4) BOTH(bc0b8) BOTH(bced8) BOTH(bbe88)
BOTH(bd1fc) BOTH(bd428) BOTH(bd5a4) BOTH(bd804) BOTH(bd940)
#define CASE(s,id) {#s, eur_func_ov002_022##s, func_ov002_022##s, id}
static const struct {
    const char *name;
    int (*original)(char *);
    int (*native)(BoardMessage *);
    int effect;
} cases[] = {
    CASE(baf44,28), CASE(bb074,48), CASE(bb4b8,0x3a), CASE(bd9c0,76),
    CASE(bb6fc,0x35), CASE(bb84c,0x34), CASE(bb9d8,0x33),
    CASE(bbb18,0x4b), CASE(bd080,0x38), CASE(bd2c4,0x4a),
    CASE(bc0b8,14), CASE(bced8,26), CASE(bbe88,15),
    CASE(bd1fc,-1), CASE(bd428,7), CASE(bd5a4,8), CASE(bd804,25), CASE(bd940,-2)
};

typedef struct { int effect, flags, sound, selection, queries, locate, fade, music, hud; } Calls;
static Calls calls;
static char *position;
int review_spell_read(void);
void Ov002_StartResultBanner(PcLifeHud *);
int Ov002_GetDuelEffectPosition(char *base, int side, int type, int sub, void *out) {
    if (out != position || calls.locate++) abort();
    int xyz[] = {11 + side, -14 - type, 101 + sub};
    memcpy(out, xyz, sizeof xyz);
    if ((char *)out - base != (ptrdiff_t)offsetof(BoardMessage, position)) abort();
    return 0;
}
int eur_locate(char *base, int side, int type, int sub, int *out) {
    if ((char *)out - base != 0xc80 || (char *)out != position || calls.locate++) abort();
    out[0] = 11 + side;
    out[1] = -14 - type;
    out[2] = 101 + sub;
    return 0;
}
int Sound_FadeOut(unsigned id, int frames) {
    if (frames || calls.fade) abort();
    calls.fade = 1 + (int)id;
    return 0;
}
int eur_fade(int id, int frames) { return Sound_FadeOut(id, frames); }
int Sound_PlayMusic(int id, int start, int volume, int channel) {
    if (!calls.fade || calls.music || start != 1 || volume || channel != -1) abort();
    calls.music = id;
    return 0;
}
void Ov002_LoadResultBanner(PcLifeHud *hud, int result, int unused) {
    if (hud != &gOv002_DuelStatus || unused || calls.hud) abort();
    calls.hud = 1 + result;
}
void eur_hud(void *hud) {
    if (hud != eur_gOv002_DuelStatus) abort();
    Ov002_StartResultBanner(&gOv002_DuelStatus);
}
static struct { signed char active; char pad[9]; uint16_t flags; int id; } entry;
void *Ov002_FetchBoardCardEntry(char *base, int side, int type, int sub) {
    if (!base || calls.queries++) abort();
    calls.selection = side + type*2 + sub*64;
    return &entry;
}
int Sound_PlayEffect(int id, int channel, int volume, int flags) {
    if (channel != -1 || volume || flags != 1 || calls.sound) abort();
    calls.sound = id;
    return 0;
}
static void effect(int id, int flags, void *p) {
    if (p != position || calls.effect) abort();
    calls.effect = id;
    calls.flags = flags;
}
int eur_Ov002_StartSpriteEffect(Pair *array, int id, int flags, void *p, int arg) {
    if (array != eur_gOv002_SpriteEffects || arg) abort();
    effect(id,flags,p);
    return 0;
}
int eur_pointer_effect(Pair *array, int id, int flags, void *p, void *arg) {
    if (arg) abort();
    return eur_Ov002_StartSpriteEffect(array,id,flags,p,0);
}
void *Ov002_StartSpriteEffect(BoardEffect *array, int id, unsigned flags, int *p, int *arg) {
    if (array != gOv002_SpriteEffects.slots || arg) abort();
    effect(id,flags,p);
    return NULL;
}
int main(void) {
    extern char gOv002_CardPictureNameFormat[], gOv002_SharedCardEffectPath[];
    strcpy(gOv002_CardPictureNameFormat, "/card128/%04d.5tx");
    strcpy(gOv002_SharedCardEffectPath, "/card128/0000.5tx");
    unsigned checks = 0, sounds = 0, effects = 0;
    for (unsigned k = 0; k < sizeof cases/sizeof *cases; ++k)
    for (int step = 0; step < 6; ++step)
    for (int timer = 0; timer <= (cases[k].effect == 76 ? 321 : 230); ++timer)
    for (int bits = 0; bits < (cases[k].effect == 0x3a ? 256 : 64); ++bits) {
        BoardMessage m = {.mode=9, .step=step, .timer=timer, .card_id=4507,
                          .value=0x12340000 | (bits&1), .overlap=!!(bits&2),
                          .selected={bits&1,5,7,0}};
        int effect_id = cases[k].effect;
        /* Pulse ends on tick 16. Never feed an impossible negative
         * shift operand to the original C. */
        if (effect_id == -1 && step == 1 && timer > 16) continue;
        int no_position = effect_id == 76 || effect_id == 26 || effect_id == 7 || effect_id == 8 || effect_id == 25;
        if (effect_id == 8) m.value = (bits%4) | ((bits&3)<<16) | ((bits&12)<<22);
        m.selected.slot = bits & 31;
        /* Placement and activation allocate real scripts on entry.
         * Their step zero is exercised by check_placement_scripts. */
        if (!step && (effect_id == 28 || effect_id == 48)) continue;
        if (effect_id == 48 && m.selected.slot >= 16) effect_id = 49;
        if (effect_id == 0x3a) {
            m.value = (bits >> 6) & 1;
            if (m.value) effect_id = 0x36;
            m.nextCard = bits % 5;
            for (int j = 0; j < 5; j++) m.recentCards[j] = 4507 + j;
            m.unused[0] = 17;
        }
        if (effect_id == 76) {
            m.enabled = 1;
            m.value = bits & 3;
            gOv002_Duel.fieldSpell = (bits & 8) ? 0 : 0x10f0 + (bits & 7);
            if (review_spell_read() != gOv002_Duel.fieldSpell) abort();
            gSharedState.duelType = (bits >> 2) & 3;
            gSharedState.duelResult = !!(bits & 16);
            gOv002_DuelStatus.enabled = !!(bits & 32);
            gOv002_DuelStatus.countdown = 7;
        }
        if (effect_id == 14) {
            if (bits & 32) m.card_id = 0x169c;
            m.value = timer-96;
        }
        if (effect_id == 15) {
            m.variant = bits%3;
            if (m.variant) effect_id = 63;
            m.value = timer | ((bits&4)<<6) | ((bits*5 & 255)<<16);
        }
        entry.active = !!(bits&4);
        entry.flags = (bits&3)<<14;
        if (cases[k].effect == 0x3a) entry.flags = (bits & 128) << 8;
        entry.id = 6385;
        gOv002_DuelInfo[1] = (bits>>3)&1;
        gOv002_DuelStatus.visible = eur_gOv002_DuelStatus[1] = 2;
        for (int j = 0; j < 16; ++j) {
            int active = (bits&16) && j == (bits&15);
            int id = effect_id + !!(bits&32);
            eur_gOv002_SpriteEffects[j] = (Pair){active,id};
            gOv002_SpriteEffects.slots[j] = (BoardEffect){active ? &entry : NULL,id};
        }
        enum { SIZE = 0xd3c };
        _Alignas(8) char raw[SIZE];
        char *native = (char *)&m + 8;
        _Static_assert(offsetof(BoardMessage,effects) >= SIZE + 8, "pointer-free end");
        memcpy(raw,native,SIZE);
        position = no_position ? NULL : raw+0xc80;
        calls = (Calls){0};
        PcLifeHud before = gOv002_DuelStatus;
        int want = cases[k].original(raw);
        int countdown = gOv002_DuelStatus.countdown;
        gOv002_DuelStatus = before;
        Calls trace = calls;
        position = no_position ? NULL : native+0xc80;
        calls = (Calls){0};
        int got = cases[k].native(&m);
        if (got != want || countdown != gOv002_DuelStatus.countdown || memcmp(raw,native,SIZE) || memcmp(&trace,&calls,sizeof trace) ||
            gOv002_DuelStatus.visible != eur_gOv002_DuelStatus[1]) {
            fprintf(stderr,"%s step %d time %d bits %d\n",cases[k].name,step,timer,bits);
            return 1;
        }
        ++checks;
        sounds += !!calls.sound;
        effects += !!calls.effect;
    }
    printf("messages=%u sounds=%u effects=%u\n",checks,sounds,effects);
    return 0;
}
