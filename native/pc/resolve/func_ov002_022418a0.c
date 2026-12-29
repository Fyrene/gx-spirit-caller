#include "game/ov002_duel.h"

struct Self { u16 id; u16 unused; u16 pad:6; u16 value:9; u16 tail:1; };
struct SelfDE04;
struct State { char pad[0x5b8]; int state; int count; };
extern struct State gOv002_Chain;

extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern void Ov002_RequestGraveCardChoice(int arg0, int arg1, int arg2);
extern int Ov002_FindInGrave(int player, int id);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);
int Ov002_ChooseGraveTargetsForBothPlayers(struct Self *self) {
    int player = gOv002_Duel.turnPlayer ^ gOv002_Chain.count;
    switch (gOv002_Chain.state) {
    case 0:
        gOv002_Chain.count = 0;
        gOv002_Chain.state++;
        return 0;
    case 1:
        if (Ov002_CountFreeMonsterZones(player) && Ov002_CanSpecialSummon(player) && Ov002_CountListableCards(player, self->id, self->value)) {
            Ov002_RequestGraveCardChoice(player, self->id, self->value);
            gOv002_Chain.state++;
        } else {
            gOv002_Chain.state += 2;
        }
        return 0;
    case 2: {
        int idx = Ov002_FindInGrave(player, gOv002_Duel.replyValues[0]);
        Ov002CardWord *slots = gOv002_Duel.players[player & 1].grave;
        Ov002_AddListTarget((struct SelfDE04 *)self, slots[idx].player, 0xe, slots[idx].index * 2 + slots[idx].player);
        gOv002_Chain.state++;
        return 0;
    }
    case 3:
        if (++gOv002_Chain.count >= 2) gOv002_Chain.state++;
        else gOv002_Chain.state = 1;
        return 0;
    default: return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseGraveTargetsForBothPlayers)
