#include "game/ov002_duel.h"

struct Arg {
    unsigned short a;
    unsigned short b : 1;
};

int Ov002_AiCanReplaceDifferentFieldSpell(struct Arg *arg, int unused1)
{
    (void)unused1;
    int found;

    if (gOv002_Duel.fieldSpell != arg->a) {
        found = 0;
        if (gOv002_Duel.players[arg->b & 1].slots[10].card.id != 0 && gOv002_Duel.players[arg->b & 1].slots[10].active != 0) {
            found = 1;
        }
        return found == 0;
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiCanReplaceDifferentFieldSpell(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiCanReplaceDifferentFieldSpell((void *)card, 0);
}
