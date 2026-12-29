typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 slot:5; u16 rest:10; };
extern int Ov002_CanTribute(int, int, int);
extern int Ov002_CountFreeMonsterZonesFor(void *unused_a, int b);
extern int Ov002_IsZoneUsable(int, int);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern char gOv002_HandCounts[];
extern char gOv002_Duel[];
int Ov002_CanActivateTributeSelfForHandSummon(struct Self *self) {
    unsigned int i;
    if (!Ov002_CanTribute(self->player, self->player, self->slot)) return 0;
    if (!Ov002_CountFreeMonsterZonesFor(self, self->player)) {
        if (!Ov002_IsZoneUsable(self->player, self->slot)) return 0;
    }
    if (!Ov002_CanSpecialSummon(self->player)) return 0;
    i = 0;
    if (*(unsigned int *)(gOv002_HandCounts + (self->player & 1) * 0x868) > i) do {
        if (Ov002_CountListableCards(self->player, self->id, i)) return 1;
        i++;
    } while (i < *(unsigned int *)(gOv002_Duel + (self->player & 1) * 0x868 + 0xc));
    return 0;
}

#include "checks.h"

int check_Ov002_CanActivateTributeSelfForHandSummon(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTributeSelfForHandSummon(card);
}
