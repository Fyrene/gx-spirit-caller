#include "game/ov002_duel.h"

struct Self0220c0b8 {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
};

extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);

int Ov002_CanActivateAncientGearFactory(struct Self0220c0b8 *self) {
    int i;
    if (Ov002_CanRemoveFromGrave(self->side, self->side) == 0)
        return 0;
    i = 0;
    if ((unsigned)i < data_ov002_022cf16c.players[self->side & 1].handCount) {
        do {
            if (Ov002_CountListableCards(self->side, self->id, i) != 0)
                return 1;
            i++;
        } while ((unsigned)i < data_ov002_022cf16c.players[self->side & 1].handCount);
    }
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateAncientGearFactory(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateAncientGearFactory(card);
}
