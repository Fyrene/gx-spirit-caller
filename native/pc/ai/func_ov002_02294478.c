typedef unsigned short u16;
typedef struct {
    u16 f0;
    u16 side : 1;
    u16 pad1 : 11;
    u16 kind : 2;
    u16 flip : 1;
    u16 rest : 1;
} Obj;
extern int Ov002_GetCardListArgument(Obj *self);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern int Ov002_AiPickEquipTarget(Obj *self, int side, int excluded, int mode);
extern int Ov002_AiAcceptsFieldDuplicate(Obj *self, int arg);
int Ov002_AiCanEquipOrListCards(Obj *self, int arg) {
    if (self->kind == 0) {
        if (Ov002_AiPickEquipTarget(self, self->side, -1, 0) >= 0) {
            if (Ov002_AiAcceptsFieldDuplicate(self, arg)) return 1;
        }
        return 0;
    } else {
        int value = Ov002_GetCardListArgument(self);
        return Ov002_CountListableCards(self->side ^ self->flip, self->f0, value) > 0;
    }
}

#include "tests.h"

int test_Ov002_AiCanEquipOrListCards(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiCanEquipOrListCards((void *)card, 0);
}
