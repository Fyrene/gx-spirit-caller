#include "game/ov002_duel.h"

typedef struct { u16 id; u16 player:1; u16 unused:5; u16 kind:6; u16 rest:4; u32 pad; u16 masks[2]; u16 count; } Self;

extern struct { char pad[0x5b4]; int state; } gOv002_Chain;
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern int Ov002_EffectFitsUnmarkedSlot(void *arg0, int arg1, int arg2);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
int Ov002_StartChooseTwoOrThreeTributes(Self *self) {
    int count = 2;
    int player, a, b;
    Ov002Player *table;
    Ov002Slot *entry;
    if (self->kind == 0x23) return 1;
    if (self->id == 0x195c) count = 3;
    switch (gOv002_Chain.state) {
    case 0:
        self->masks[1] = 0;
        self->masks[0] = 0;
        self->count = 0;
        Ov002_ShowPrompt(self->player, 0x12);
        gOv002_Chain.state++;
        return 0;
    case 1:
        Ov002_StartSlotSelection(self->player, 1, Ov002_EffectFitsUnmarkedSlot);
        gOv002_Chain.state++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            player = gOv002_Duel.selectedPlayer;
            a = gOv002_Duel.selectedArea;
            b = gOv002_Duel.selectedIndex;
            table = &gOv002_Duel.players[player & 1];
            self->masks[player] |= 1 << (a + b);
            entry = &table->slots[a + b];
            Ov002_StartScreenCommand(0x28, player, a + b, entry->card.index * 2 + entry->card.player);
            self->count++;
            if (self->count < count) {
                gOv002_Chain.state--;
                return 0;
            }
            Ov002_TributeOwnSlots(self->player, self->masks[0] | (self->masks[1] << 16));
            return 1;
        } else {
            gOv002_Chain.state = 0;
            Ov002_StartScreenCommand(0x29, 0, 0, 0);
            return 0;
        }
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartChooseTwoOrThreeTributes)
