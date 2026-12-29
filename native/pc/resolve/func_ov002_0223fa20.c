typedef unsigned short u16;
struct Self {
    u16 f0;
    u16 bit0:1;
    u16 pad1:11;
    u16 kind:2;
    u16 bit14:1;
    u16 pad2:1;
};
struct SelfDE04 {
    char _pad[6];
    union U6 { u16 raw; struct { u16 byte0:8; u16 byte1:8; } b; } f6;
};
struct State { char pad[0x5b8]; int step; };
struct Word { unsigned pad:13; unsigned bit13:1; unsigned pad2:8; unsigned byte22:8; unsigned pad3:2; };
extern struct State gOv002_Chain;
extern int Ov002_GetCardListArgument(struct Self *self);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetChosenListArea(void);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);
extern int Ov002_CountListableCards(int self, int arg1, int arg2);
int Ov002_ChooseListTarget(struct Self *self, int unused1) {
    (void)unused1;
    int player = self->bit0 ^ self->bit14;
    int value = Ov002_GetCardListArgument(self);
    switch (gOv002_Chain.step) {
    case 0:
        if (Ov002_CountListableCards(player, self->f0, value) == 0) {
            return self->kind == 2 ? -1 : 1;
        }
        Ov002_ShowPrompt(player, 0x5e);
        gOv002_Chain.step++;
        return 0;
    case 1:
        Ov002_OpenCardList(player, 6, self->f0, value);
        gOv002_Chain.step++;
        return 0;
    case 2: {
        int *a = Ov002_GetChosenListCard();
        int b = Ov002_GetChosenListArea();
        int *c = Ov002_GetChosenListCard();
        int *d = Ov002_GetChosenListCard();
        Ov002_AddListTarget((struct SelfDE04 *)self, ((struct Word *)a)->bit13, b, ((struct Word *)d)->byte22 * 2 + ((struct Word *)c)->bit13);
        break;
    }
    }
    return 1;
}


#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_ChooseListTarget)
