#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 rest:15; u16 pad:6; u16 index:9; u16 last:1; };
struct State { char pad[0x5a8]; int mode; int count; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AskYesNoAboutCard(int self, int idx);
extern int Ov002_FindInDeckById(int player, int arg1);
extern int Ov002_AddDeckCardToHand(int a, void *b);
extern void Ov002_QueueDeckShuffle(int arg0);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_RequestShowOtherDeck(int arg0);
int Ov002_ResolveSearchDeckForMoreCopies(struct Self *self) {
    switch (gOv002_Chain.mode) {
    case 0x80:
        if (self->id == 0x1919) gOv002_Chain.count = 9; else gOv002_Chain.count = 2;
        return 0x7f;
    case 0x7f: {
        int idx = Ov002_FindInDeckById(self->player, self->id);
        if (idx >= 0) {
            int player = self->player;
            if (Ov002_AddDeckCardToHand(player, &gOv002_Duel.players[player & 1].deck[idx])) {
                gOv002_Chain.count--;
                return gOv002_Chain.count > 0 ? 0x7e : 0x64;
            }
        }
        Ov002_ShowPrompt(self->player, 0x15);
        return 0x6f;
    }
    case 0x7e:
        if (Ov002_ListCards(self->player, self->id, 0) <= 0) return 0x64;
        if (gOv002_PlayerTypes[self->player] == 1) {
            gOv002_Duel.dialogResult = 1;
            return 0x7d;
        }
        Ov002_AskYesNoAboutCard(0x1c, self->index);
        return 0x7d;
    case 0x7d:
        return gOv002_Duel.dialogResult != 0 ? 0x7f : 0x64;
    case 0x6f:
        Ov002_RequestShowOtherDeck(1 - self->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(self->player);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSearchDeckForMoreCopies)
