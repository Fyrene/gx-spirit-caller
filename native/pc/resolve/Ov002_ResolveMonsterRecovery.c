#include "game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; u16 pad2:15; u16 pad4:2; u16 blocked:1; u16 rest:13; };
struct Node;
struct node;
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_ReturnSlotToDeck(void *a, int b, int c);
extern void Ov002_QueueMoveCopyHandToDeck(int a, int b, int c);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_DrawCards(int a, int b);
struct State { char pad[0x5a8]; int state, value, flag; };
extern struct State gOv002_Chain;

int Ov002_ResolveMonsterRecovery(struct Self *self) {
    int raw;
    if (self->blocked) return 0;
    switch (gOv002_Chain.state) {
    case 0x80:
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
            raw = Ov002_GetTargetSlot((struct node *)self, 0);
            if (!Ov002_ReturnSlotToDeck(self, (u8)raw, (u8)((u16)raw >> 8))) return 0;
            gOv002_Chain.value = gOv002_Duel.players[self->side & 1].handCount;
            gOv002_Chain.flag = 0;
            return 0x7f;
        }
        return 0;
    case 0x7f:
        if (gOv002_Duel.players[self->side & 1].handCount) {
            if (self->side != gOv002_Duel.players[self->side & 1].hand[0].player)
                gOv002_Chain.flag = 1;
            Ov002_QueueMoveCopyHandToDeck(self->side, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(self->side);
        if (gOv002_Chain.flag) Ov002_QueueDeckShuffle(1 - self->side);
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(self->side, gOv002_Chain.value);
        return 0x7c;
    default: return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMonsterRecovery)
