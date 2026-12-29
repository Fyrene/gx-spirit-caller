/* Side-by-side execution of the unchanged EUR activation routine and the
 * production port. Observe call order, message parameters and all exits.
 * The queue consumers and AI are outside this test's boundary. */
#include "links/summon.h"
#include "effects/effects.h"
#include "list_owner.h"
#include "game/ov002_duel.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Ov002Duel gOv002_Duel;
LegacyEvents gOv002_Chain;
static LegacyEvents *const events = &gOv002_Chain;
int gOv002_PlayerTypes[2];

enum { NOTIFY = 1, CHECK, AI, PROMPT, DECLINE, ACTIVATE };
static int trace[12], used, allowed, answer;
static void *expected, *context;
static void observe(int op, int a, int b, int c) {
    if (used > 8) abort();
    trace[used++] = op;
    trace[used++] = a;
    trace[used++] = b;
    trace[used++] = c;
}
void Ov002_ShowPrompt(int side, int message) { observe(NOTIFY, side, message, 0); }
int Ov002_CanActivateEffect(void *card, void *arg) {
    if (card != expected || arg != context) abort();
    observe(CHECK, 0, 0, 0);
    return allowed;
}
static int choose(void *card) {
    if (card != expected) abort();
    observe(AI, 0, 0, 0);
    return answer;
}
int Ov002_AiAnswerEffectPrompt(PcTrigger *card) { return choose(card); }
int Ov002_AskYesNoAboutCard(int message, int index) { observe(PROMPT, message, index, 0); return 0; }
void Ov002_RequestCardPrompt(int side, int id) { observe(DECLINE, side, id, 0); }
void Ov002_QueueCardActivation(int side, int slot, int index) { observe(ACTIVATE, side, slot, index); }

/* Rename only the reference entry, private state and differently typed
 * callbacks. The original source itself is compiled directly. */
#undef gOv002_Chain
#undef Ov002_AiAnswerEffectPrompt
#define gOv002_Chain eur_state
#define Ov002_StartOptionalActivation eur_activation
#define Ov002_IsTriggerEventMissing eur_blocked
#define Ov002_AiAnswerEffectPrompt eur_choose
#include "../src/overlay002/func_ov002_021f4a84.c"
#undef Ov002_StartOptionalActivation
#undef Ov002_IsTriggerEventMissing
#undef Ov002_AiAnswerEffectPrompt
#undef gOv002_Chain

struct State eur_state;
static int blocked;
int eur_blocked(struct Card *self) {
    if (self != expected) abort();
    return blocked;
}
int eur_choose(struct Card *self) { return choose(self); }

static int one(u16 id, u16 location, u16 copy, int stage, int dialog, int ai) {
    u16 words[] = {id, location, copy};
    struct Card raw;
    PcTrigger native = {0}, previous = {0};
    _Static_assert(sizeof raw == sizeof words, "six-byte EUR card");
    memcpy(&raw, words, sizeof words);
    memcpy(&native, words, sizeof words);
    int baseline[12];
    gOv002_PlayerTypes[0] = ai;
    gOv002_PlayerTypes[1] = 1 - ai;
    context = &previous;
    expected = &raw;
    used = 0;
    eur_state.state = stage;
    gOv002_Duel.dialogResult = dialog;
    int result = eur_activation(&raw, context);
    int end = gOv002_Duel.dialogResult;
    int length = used;
    memcpy(baseline, trace, sizeof baseline);

    expected = &native;
    used = 0;
    events->first_result = stage;
    gOv002_Duel.dialogResult = dialog;
    /* Kind 6 with an empty reaction list triggers the real native veto.
     * Kind zero passes. Both are independently selected in the EUR observer. */
    int actual = Ov002_StartOptionalActivation(&native, &previous);
    return result == actual && end == gOv002_Duel.dialogResult &&
           eur_state.state == events->first_result &&
           used == length && !memcmp(baseline, trace, used * sizeof(int));
}

int main(void) {
    static const u16 ids[] = {0x10d6,0x10df,0x10e7,0x1294,0x18ec,0x1445,0x17c9,
                              0x17cc,0x190a,0x197d,0x1a28,0x1000};
    unsigned cases = 0;
    for (unsigned i = 0; i < sizeof ids / sizeof ids[0]; ++i)
        for (int slot = 0; slot < 32; ++slot)
            for (int flags = 0; flags < 128; ++flags)
                for (int stage = 0; stage <= 3; ++stage) {
                    blocked = flags >> 2 & 1;
                    allowed = flags >> 3 & 1;
                    answer = flags >> 4 & 1;
                    u16 location = (flags & 1) | slot << 1 | (blocked ? 6 << 6 : 0) |
                                   ((flags & 2) << 13) | 0xb000;
                    u16 copy = 0x803f | ((slot * 16 + (flags & 15)) << 6);
                    if (!one(ids[i], location, copy, stage, flags >> 5 & 1, flags >> 6)) {
                        fprintf(stderr, "activation id=%x slot=%d flags=%d stage=%d\n",
                                ids[i], slot, flags, stage);
                        return 1;
                    }
                    ++cases;
                }
    printf("activation=%u\n", cases);
    return 0;
}
