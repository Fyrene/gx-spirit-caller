typedef unsigned short u16;
typedef unsigned char u8;
typedef struct {
    u16 f_0;
    u16 bit0:1;
    u16 index:5;
    u16 pad1:6;
    u16 hibits:2;
    u16 pad2:2;
} Self;
typedef Self Card021c1e44;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct State { char pad[0x5b8]; int state; };
struct Entry { unsigned int id:13; unsigned int rest:19; char pad[0x10]; };
struct Side { char pad[0x30]; struct Entry entries[16]; char tail[0x6f8]; };
extern struct State gOv002_Chain;
extern struct Side gOv002_Duel[];
extern int Card_IsToken(int unused0);
extern int Ov002_IsNormalMonsterInSlot(int arg0, int arg1);
extern int Ov002_IsSlotUnaffectedByEffect(Card021c1e44 *a0, int a1, int a2);
extern void Ov002_QueueSetSlotCounter(int flag, int arg1, int arg2);
extern void Ov002_TributeOwnSlot(int a, int b);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_ChooseEquipTarget(Self *self, void *arg1);
static inline int high_byte(int packed) {
    return (u8)((u16)packed >> 8);
}
int Ov002_ChooseSwordOfTheSoulEater(Self *self, void *arg1) {
    int i;
    int count;
    int offset;
    int index;
    if (gOv002_Chain.state != 10) {
        if (Ov002_ChooseEquipTarget(self, arg1) != 0)
            gOv002_Chain.state = 10;
        return 0;
    }
    index = high_byte(Ov002_GetTargetSlot((struct node *)self, 0));
    count = 0;
    for (i = 0, offset = 0; i <= 4; i++, offset += 0x14) {
        int id = ((struct Entry *)((char *)gOv002_Duel[self->bit0 & 1].entries + offset))->id;
        if (i != index && id != 0 && Card_IsToken(id) == 0 &&
            Ov002_IsNormalMonsterInSlot(self->bit0, i) != 0 &&
            Ov002_IsSlotUnaffectedByEffect(self, self->bit0, i) == 0) {
            Ov002_TributeOwnSlot(self->bit0, i);
            count++;
        }
    }
    Ov002_QueueSetSlotCounter(self->bit0, self->index, count);
    return 1;
}






#include "adapter.h"
GX_RECORDS(Ov002_ChooseSwordOfTheSoulEater, 0)
