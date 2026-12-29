#include "predicates.h"

struct Card {
    unsigned short id;
    unsigned short side : 1;
    unsigned short slot : 5;
    unsigned short rest : 10;
};
extern int Ov002_CountSlotMatches(int self, int arg2);
extern unsigned int Card_GetIcon(int id);
extern unsigned int Card_GetType(int id);
extern int Ov002_AiHasCardInDeckHandGraveOrField(int a, int b);

int Ov002_AiAcceptsFieldDuplicate(void *source, int unused1) {
    struct Card *self = source;
    (void)unused1;
    if (Ov002_CountSlotMatches(self->side, self->id) - (self->slot <= 10) <= 0)
        return 1;
    if (Card_GetIcon(self->id) == 4) {
        if (Card_GetType(self->id) == 23) {
            if (Ov002_AiHasCardInDeckHandGraveOrField(self->side, 0x19a3)) return 1;
        } else {
            if (Ov002_AiHasCardInDeckHandGraveOrField(self->side, 0x19a4)) return 1;
        }
    }
    return 0;
}

#include "tests.h"

int test_Ov002_AiAcceptsFieldDuplicate(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiAcceptsFieldDuplicate((void *)card, 0);
}
