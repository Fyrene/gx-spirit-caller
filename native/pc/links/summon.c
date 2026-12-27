#include "summon.h"
#include "activate/checks.h"
#include "card_list.h"
#include "effects/effects.h"
#include "list_owner.h"

_Static_assert(offsetof(LegacyEvents, first_result) == 0x5b4 && offsetof(LegacyEvents, result) == 0x5a8,
               "EUR start and resolution cursors");
extern int data_ov002_022cd744[];
void func_ov002_021ae400(int, int);
int func_ov002_021ae4bc(int, int);
void func_ov002_0226b094(int, int);
void Ov002_QueueCardActivation(int, int, int);
void Ov002_OpenCardList(int, int, int, int);
int Ov002_CountFreeMonsterZones(int);
int Ov002_LacksPlayerEffect1A1B(int);
int Ov002_CanSpecialSummon(int);
void Ov002_QueueDeckShuffle(int);
int func_ov002_0223f6c4(PcTrigger *);
int Ov002_ListCards(int, int, int);
void func_ov002_0226acf8(int, int, u16, u16);
struct Record;
void func_ov002_0227ac64(int, struct Record *, int, int, u32);
void func_ov002_0227adb8(int, void *, int, int);

/* The DS cursor advanced one byte through the reaction kind array.
 * Traverse the two parallel arrays without misaligned struct accesses. */
int func_ov002_021fdc08(PcTrigger *self) {
    PcReactions *r = &data_ov002_022ce288.reactions;
    switch (self->kind) {
    case 6:
    case 7:
    case 8:
    case 11:
    case 12:
    case 22:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
        for (unsigned i = 0; i < r->count; i++)
            if (self->kind == r->kind[i] && (self->value & 511) == (r->value[i] & 511))
                return 0;
        return 1;
    default:
        return 0;
    }
}

int func_ov002_021f634c(PcTrigger *self, PcTrigger *previous) {
    if (!check_func_ov002_021ff3bc(self, previous))
        return -1;
    return func_ov002_021f4a84(self, previous);
}

int func_ov002_021f4a84(PcTrigger *self, PcTrigger *arg) {
    int player = self->side ^ self->flag14;
    int *state = &data_ov002_022ce288.first_result;
    switch (*state) {
    case 0:
        if (func_ov002_021fdc08(self)) {
            func_ov002_021ae400(player, 0x107);
            return -1;
        }
        if (!Ov002_CanActivateEffect(self, arg))
            return -1;
        if (data_ov002_022cd744[player] == 1) {
            data_ov002_022cf16c.dialogResult = func_ov002_0227ddf8(self);
        } else {
            int message = 0xfa;
            switch (self->id) {
            case 0x10d6:
                message = 0x17;
                break;
            case 0x10df:
            case 0x10e7:
                message = 0x18;
                break;
            case 0x1294:
                message = 0x2f;
                break;
            case 0x18ec:
                message = self->slot == 0xe ? 0x149 : 0x148;
                break;
            }
            func_ov002_021ae4bc(message, self->index);
        }
        ++*state;
        return 0;
    case 1:
        if (data_ov002_022cf16c.dialogResult == 0) {
            switch (self->id) {
            case 0x1445:
            case 0x17c9:
            case 0x17cc:
            case 0x18ec:
            case 0x190a:
            case 0x197d:
            case 0x1a28:
                break;
            default:
                func_ov002_0226b094(1 - player, 0x10d6);
                break;
            }
            ++*state;
            return 0;
        }
        Ov002_QueueCardActivation(self->side, self->slot, self->index);
        return 1;
    case 2:
        return -1;
    }
    return 1;
}

void func_ov002_0226b054(int side) {
    if (data_ov002_022cf16c.players[(1 - side) & 1].deckCount == 0)
        return;
    func_ov002_0226acf8(side, 8, 0, 0);
}

int func_ov002_02218068(PcTrigger *card) {
    int side = card->side ^ card->flag14;
    /* The local 'blocked' in 02218068 occupies bit 2, not bit 0. */
    if (card->flag2)
        return 0;
    switch (data_ov002_022ce288.result) {
    case 0x80:
        if (!Ov002_CountFreeMonsterZones(side) || !Ov002_CanSpecialSummon(side))
            return 0;
        if (card->id == 0x1612 && !Ov002_LacksPlayerEffect1A1B(side))
            return 0;
        if (Ov002_ListCards(side, card->id, func_ov002_0223f6c4(card)))
            return 0x7f;
        func_ov002_021ae400(side, 0xd);
        return 0x7b;
    case 0x7f:
        switch (card->id) {
        case 0x1232:
        case 0x14ba:
        case 0x14dd:
        case 0x15b6:
        case 0x194f:
        case 0x1b25:
            data_ov002_022cdc78.index = 0;
            return 0x7c;
        }
        func_ov002_021ae400(side, 0x30);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(side, 6, card->id, func_ov002_0223f6c4(card));
        return 0x7c;
    case 0x7c: {
        int id = card->id;
        int *chosen = Ov002_GetChosenListCard();
        switch (id) {
        case 0x1232:
            func_ov002_0227adb8(side, chosen, 1, (id << 16) | 1);
            break;
        case 0x14ba:
        case 0x14dd:
        case 0x152f:
        case 0x1585:
        case 0x15b6:
        case 0x17e5:
        case 0x17e6:
        case 0x1900:
        case 0x194f:
        case 0x1a13:
        case 0x1a8f:
        case 0x1b25:
            func_ov002_0227adb8(side, chosen, 1, id << 16);
            break;
        case 0x1612:
            func_ov002_0227ac64(side, (struct Record *)chosen, 0, 1, 0);
            break;
        default:
            func_ov002_0227ac64(side, (struct Record *)chosen, 1, 0, 0);
            break;
        }
        return 0x78;
    }
    case 0x7b:
        func_ov002_0226b054(1 - side);
        return 0x78;
    case 0x78:
        Ov002_QueueDeckShuffle(side);
        return 0x64;
    default:
        return 0;
    }
}
