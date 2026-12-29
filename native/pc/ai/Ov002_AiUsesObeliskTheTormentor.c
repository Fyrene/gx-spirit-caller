typedef unsigned short u16;
typedef struct { u16 pad; u16 side : 1; } Obj;
struct Slot { unsigned int id : 13; unsigned int rest : 19; u16 pad; u16 value; char tail[12]; };
extern char gOv002_Duel[];
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_AiCountPriorityMonsterTargets(void *a0, int player, int mode);
int Ov002_AiUsesObeliskTheTormentor(Obj *self) {
    int count = 0;
    int i;
    struct Slot *p;
    int offset;
    char *row;
    /* EUR 02296d94..02296da8 compares the logical negation with 3. */
    int empty = !Ov002_CountMonsters(self->side);
    if (empty < 3) return 0;
    if (Ov002_AiCountPriorityMonsterTargets(self, 1 - self->side, 0)) return 1;
    row = gOv002_Duel + ((1 - self->side) & 1) * 0x868;
    p = (struct Slot *)(row + 0x30);
    for (i = 0, offset = 0; i < 5; i++, offset += 0x14) {
        if (p->id && *(u16 *)(row + offset + 0x36)) count++;
        p++;
    }
    return count >= 3;
}

#include "tests.h"

int test_Ov002_AiUsesObeliskTheTormentor(PcAiCard *card, PcAiCard *other)
{
    (void)other;
    return Ov002_AiUsesObeliskTheTormentor((void *)card);
}
