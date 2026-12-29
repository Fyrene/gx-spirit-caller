#include "game/ov002_duel.h"

struct SelfDE04 { u16 f0; u16 side:1; u16 rest:15; char pad[8]; u16 fc; };
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;

extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern void Ov002_RequestCardListChoice(int arg0, int arg1, int arg2);
extern void Ov002_AddListTarget(struct SelfDE04 *self, int arg1, int arg2, int arg3);
int Ov002_ChooseSoulDemolition(struct SelfDE04 *self) {
    if (self->fc == 0) return 1;
    switch (gOv002_Chain.state) {
    case 0:
        if (Ov002_CanRemoveFromGrave(self->side, 1 - self->side) != 0 &&
            Ov002_CountListableCards(self->side, self->f0, 0) != 0) {
            Ov002_RequestCardListChoice(self->side, self->f0, 0);
            gOv002_Chain.state++;
            return 0;
        }
        gOv002_Chain.state += 2;
        /* fall through */
    case 2:
        if (Ov002_CanRemoveFromGrave(self->side, self->side) != 0 &&
            Ov002_CountListableCards(1 - self->side, self->f0, 0) != 0) {
            Ov002_RequestCardListChoice(1 - self->side, self->f0, 0);
            gOv002_Chain.state++;
            return 0;
        }
        gOv002_Chain.state += 2;
        /* fall through */
    case 4:
        return 1;
    case 1:
    case 3:
        Ov002_AddListTarget(self, gOv002_Duel.replyValues[1] & 1, 0xe, gOv002_Duel.replyValues[1]);
        gOv002_Chain.state++;
        return 0;
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseSoulDemolition)
