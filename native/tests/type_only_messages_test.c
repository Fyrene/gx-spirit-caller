/* Compare the typed PC handlers with the EUR C, including the whole
 * pointer-free message prefix and the exact effect and sound requests. */
#include "message/states.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { int active, id; } Pair;
Pair eur_data_ov002_022d28fc[16];
int eur_data_ov002_022d1af8[2];
extern int data_ov002_022cd73c[];
#define BOTH(s) extern int eur_func_ov002_022##s(char *);
BOTH(bb6fc) BOTH(bb84c) BOTH(bb9d8) BOTH(bbb18) BOTH(bd080) BOTH(bd2c4) BOTH(bc0b8) BOTH(bced8) BOTH(bbe88)
BOTH(bd1fc) BOTH(bd428) BOTH(bd5a4) BOTH(bd804) BOTH(bd940)
#define CASE(s,id) {#s, eur_func_ov002_022##s, func_ov002_022##s, id}
static const struct {
    const char *name;
    int (*original)(char *);
    int (*native)(BoardMessage *);
    int effect;
} cases[] = {
    CASE(bb6fc,0x35), CASE(bb84c,0x34), CASE(bb9d8,0x33),
    CASE(bbb18,0x4b), CASE(bd080,0x38), CASE(bd2c4,0x4a),
    CASE(bc0b8,14), CASE(bced8,26), CASE(bbe88,15),
    CASE(bd1fc,-1), CASE(bd428,7), CASE(bd5a4,8), CASE(bd804,25), CASE(bd940,-2)
};

typedef struct { int effect, flags, sound, selection, queries; } Calls;
static Calls calls;
static char *position;
static struct { signed char active; char pad[9]; uint16_t flags; int id; } entry;
void *func_ov002_022a6324(char *base, int side, int type, int sub) {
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
int eur_func_ov002_022bdb88(Pair *array, int id, int flags, void *p, int arg) {
    if (array != eur_data_ov002_022d28fc || arg) abort();
    effect(id,flags,p);
    return 0;
}
int eur_pointer_effect(Pair *array, int id, int flags, void *p, void *arg) {
    if (arg) abort();
    return eur_func_ov002_022bdb88(array,id,flags,p,0);
}
void *func_ov002_022bdb88(BoardEffect *array, int id, unsigned flags, int *p, int *arg) {
    if (array != data_ov002_022d28fc.slots || arg) abort();
    effect(id,flags,p);
    return NULL;
}
int main(void) {
    extern char data_ov002_022ccfd8[], data_ov002_022ccfec[];
    strcpy(data_ov002_022ccfd8, "/card128/%04d.5tx");
    strcpy(data_ov002_022ccfec, "/card128/0000.5tx");
    unsigned checks = 0, sounds = 0, effects = 0;
    for (unsigned k = 0; k < sizeof cases/sizeof *cases; ++k)
    for (int step = 0; step < 6; ++step)
    for (int timer = 0; timer <= 230; ++timer)
    for (int bits = 0; bits < 64; ++bits) {
        BoardMessage m = {.mode=9, .step=step, .timer=timer, .card_id=4507,
                          .value=0x12340000 | (bits&1), .overlap=!!(bits&2),
                          .selected={bits&1,5,7,0}};
        int effect_id = cases[k].effect;
        /* Pulse ends on tick 16. Never feed an impossible negative
         * shift operand to the original C. */
        if (effect_id == -1 && step == 1 && timer > 16) continue;
        int no_position = effect_id == 26 || effect_id == 7 || effect_id == 8 || effect_id == 25;
        if (effect_id == 8) m.value = (bits%4) | ((bits&3)<<16) | ((bits&12)<<22);
        m.selected.slot = bits & 31;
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
        entry.id = 6385;
        data_ov002_022cd73c[1] = (bits>>3)&1;
        data_ov002_022d1af8.visible = eur_data_ov002_022d1af8[1] = 2;
        for (int j = 0; j < 16; ++j) {
            int active = (bits&16) && j == (bits&15);
            int id = effect_id + !!(bits&32);
            eur_data_ov002_022d28fc[j] = (Pair){active,id};
            data_ov002_022d28fc.slots[j] = (BoardEffect){active ? &entry : NULL,id};
        }
        enum { SIZE = 0xd3c };
        _Alignas(8) char raw[SIZE];
        char *native = (char *)&m + 8;
        _Static_assert(offsetof(BoardMessage,effects) >= SIZE + 8, "pointer-free end");
        memcpy(raw,native,SIZE);
        position = no_position ? NULL : raw+0xc80;
        calls = (Calls){0};
        int want = cases[k].original(raw);
        Calls trace = calls;
        position = no_position ? NULL : native+0xc80;
        calls = (Calls){0};
        int got = cases[k].native(&m);
        if (got != want || memcmp(raw,native,SIZE) || memcmp(&trace,&calls,sizeof trace) ||
            data_ov002_022d1af8.visible != eur_data_ov002_022d1af8[1]) {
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
