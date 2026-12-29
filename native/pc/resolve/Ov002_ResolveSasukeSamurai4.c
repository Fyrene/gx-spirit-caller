struct Self { unsigned short f0; unsigned short player:1; unsigned short idx:5; unsigned short rest:10; };
struct State { int player; int other; int pad[5]; int idx; int otheridx; };
extern struct State gOv002_Battle;
extern int gOv002_PlayerTypes[];
extern unsigned char gOv002_Chain[];
extern unsigned char data_ov002_022d016c[];
extern unsigned char gOv002_DuelRequestAndReply[];
extern int Ov002_AskForCoinChoice(int x);
extern unsigned int Ov002_Random(unsigned int x);
extern int Ov002_DestroySlot(void *, int, int);
extern void Ov002_RequestCoinToss(int arg0, int arg1, int arg2, int arg3);
int Ov002_ResolveSasukeSamurai4(struct Self *self) {
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        if (gOv002_PlayerTypes[self->player] == 1) {
            *(int *)(data_ov002_022d016c + 0xd44) = Ov002_Random(2);
        } else {
            Ov002_AskForCoinChoice(0x38);
        }
        return 0x7f;
    case 0x7f:
        Ov002_RequestCoinToss(self->player, self->idx, 1, *(int *)(data_ov002_022d016c + 0xd44));
        return 0x7e;
    case 0x7e:
        if (*(unsigned short *)(gOv002_DuelRequestAndReply + 0xb2)) {
            if (gOv002_Battle.player == self->player && gOv002_Battle.idx == self->idx) {
                Ov002_DestroySlot(self, gOv002_Battle.other, gOv002_Battle.otheridx);
            } else {
                Ov002_DestroySlot(self, gOv002_Battle.player, gOv002_Battle.idx);
            }
        }
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSasukeSamurai4)
