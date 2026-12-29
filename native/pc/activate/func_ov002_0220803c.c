#include "game/ov002_duel.h"

typedef struct {
    unsigned short bit0:1;
    unsigned short pad:5;
    unsigned short tag:6;
    unsigned short rest:4;
} Flags;
typedef struct {
    unsigned short pad:6;
    unsigned short value:9;
    unsigned short rest:1;
} Value;
typedef struct { unsigned short id; Flags flags; Value value; } Self;

extern int Ov002_CountListableCards(unsigned int side, int arg1, int arg2);
int Ov002_CanActivateWithListableOtherHandCard(Self *self, int unused1) {
    (void)unused1;
    u32 i;
    if (self->flags.tag != 0x23) {
        i = 0;
        if (i < gOv002_Duel.players[self->flags.bit0 & 1U].handCount) do {
            Ov002CardWord *entry = &gOv002_Duel.players[self->flags.bit0 & 1].hand[i];
            u32 value = entry->index * 2 + entry->player;
            if (value != self->value.value) {
                if (Ov002_CountListableCards(self->flags.bit0, self->id, i) != 0) return 1;
            }
        } while (++i < gOv002_Duel.players[self->flags.bit0 & 1].handCount);
        return 0;
    }
    return 1;
}

#include "checks.h"

int check_Ov002_CanActivateWithListableOtherHandCard(void *card, void *context)
{
    return Ov002_CanActivateWithListableOtherHandCard(card, context != 0);
}
