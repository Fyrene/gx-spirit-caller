#include "game/ov002_duel.h"

struct Self { u16 id; u16 bit:1; u16 rest:15; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;

extern int Ov002_FindInGrave(int player, int id);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern void Ov002_RequestCardPrompt(int arg0, int arg1);
extern void Ov002_RequestCardListChoice(int arg0, int arg1, int arg2);
int Ov002_ResolveRemoveChosenGraveCopies(struct Self *self) {
    int player = gOv002_Duel.turnPlayer ^ gOv002_Chain.count;
    int i;
    int opponent;
    switch (gOv002_Chain.state) {
    case 128:
        gOv002_Chain.count = 0;
        Ov002_BeginEventGroup();
        /* fall through */
    case 127:
        if (Ov002_CanRemoveFromGrave(self->bit, 1-player) == 0) return 100;
        if (Ov002_ListCards(player, self->id, 0) == 0) return 100;
        Ov002_RequestCardPrompt(player, self->id);
        return 126;
    case 126:
        if (gOv002_Duel.replyValues[0] == 0) return 100;
        Ov002_RequestCardListChoice(player, self->id, 3);
        return 125;
    case 125:
        i = 0;
        if (i < gOv002_Duel.replyValues[0]) {
            opponent = 1-player;
            do {
                int index = Ov002_FindInGrave(opponent, gOv002_Duel.replyValues[i + 1]);
                Ov002_QueueRemoveFromPlayByGraveCopy(opponent, &gOv002_Duel.players[opponent & 1].grave[index], 1);
                i++;
            } while (i < gOv002_Duel.replyValues[0]);
        }
        return 100;
    case 100:
        if (++gOv002_Chain.count < 2) return 127;
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveRemoveChosenGraveCopies)
