#include "summon.h"
#include "activate/checks.h"
#include "card_list.h"
#include "effects/effects.h"
#include "list_owner.h"

_Static_assert(offsetof(LegacyEvents, first_result) == 0x5b4 && offsetof(LegacyEvents, result) == 0x5a8,
               "EUR start and resolution cursors");
extern int gOv002_PlayerTypes[];
void Ov002_ShowPrompt(int, int);
int Ov002_AskYesNoAboutCard(int, int);
void Ov002_RequestCardPrompt(int, int);
void Ov002_QueueCardActivation(int, int, int);
void Ov002_OpenCardList(int, int, int, int);
int Ov002_CountFreeMonsterZones(int);
int Ov002_LacksPlayerEffect1A1B(int);
int Ov002_CanSpecialSummon(int);
void Ov002_QueueDeckShuffle(int);
#include "game/ov002_effect.h"
int Ov002_ListCards(int, int, int);
void Ov002_StartPlayerRequest(int, int, u16, u16);
struct Record;
void Ov002_StartSpecialSummon(int, struct Record *, int, int, u32);
void Ov002_StartSpecialSummonAskPosition(int, void *, int, int);

/* The DS cursor advanced one byte through the reaction kind array.
 * Traverse the two parallel arrays without misaligned struct accesses. */
int Ov002_IsTriggerEventMissing(PcTrigger *self) {
    PcReactions *r = &gOv002_Chain.reactions;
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

int Ov002_StartOptionalSpecialSummon(PcTrigger *self, PcTrigger *previous) {
    if (!check_Ov002_CanActivateSpecialSummonWithFreeZone(self, previous))
        return -1;
    return Ov002_StartOptionalActivation(self, previous);
}

int Ov002_StartOptionalActivation(PcTrigger *self, PcTrigger *arg) {
    int player = self->side ^ self->flag14;
    int *state = &gOv002_Chain.first_result;
    switch (*state) {
    case 0:
        if (Ov002_IsTriggerEventMissing(self)) {
            Ov002_ShowPrompt(player, 0x107);
            return -1;
        }
        if (!Ov002_CanActivateEffect(self, arg))
            return -1;
        if (gOv002_PlayerTypes[player] == 1) {
            gOv002_Duel.dialogResult = Ov002_AiAnswerEffectPrompt(self);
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
            Ov002_AskYesNoAboutCard(message, self->index);
        }
        ++*state;
        return 0;
    case 1:
        if (gOv002_Duel.dialogResult == 0) {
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
                Ov002_RequestCardPrompt(1 - player, 0x10d6);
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

void Ov002_RequestShowOtherDeck(int side) {
    if (gOv002_Duel.players[(1 - side) & 1].deckCount == 0)
        return;
    Ov002_StartPlayerRequest(side, 8, 0, 0);
}

int Ov002_ResolveSummonDeckChoiceByPosition(PcTrigger *card) {
    int side = card->side ^ card->flag14;
    /* The local 'blocked' in 02218068 occupies bit 2, not bit 0. */
    if (card->flag2)
        return 0;
    switch (gOv002_Chain.result) {
    case 0x80:
        if (!Ov002_CountFreeMonsterZones(side) || !Ov002_CanSpecialSummon(side))
            return 0;
        if (card->id == 0x1612 && !Ov002_LacksPlayerEffect1A1B(side))
            return 0;
        if (Ov002_ListCards(side, card->id, Ov002_GetCardListArgument((void *)card)))
            return 0x7f;
        Ov002_ShowPrompt(side, 0xd);
        return 0x7b;
    case 0x7f:
        switch (card->id) {
        case 0x1232:
        case 0x14ba:
        case 0x14dd:
        case 0x15b6:
        case 0x194f:
        case 0x1b25:
            gOv002_CardList.index = 0;
            return 0x7c;
        }
        Ov002_ShowPrompt(side, 0x30);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(side, 6, card->id, Ov002_GetCardListArgument((void *)card));
        return 0x7c;
    case 0x7c: {
        int id = card->id;
        void *chosen = Ov002_GetChosenListCard();
        switch (id) {
        case 0x1232:
            Ov002_StartSpecialSummonAskPosition(side, chosen, 1, (id << 16) | 1);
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
            Ov002_StartSpecialSummonAskPosition(side, chosen, 1, id << 16);
            break;
        case 0x1612:
            Ov002_StartSpecialSummon(side, (struct Record *)chosen, 0, 1, 0);
            break;
        default:
            Ov002_StartSpecialSummon(side, (struct Record *)chosen, 1, 0, 0);
            break;
        }
        return 0x78;
    }
    case 0x7b:
        Ov002_RequestShowOtherDeck(1 - side);
        return 0x78;
    case 0x78:
        Ov002_QueueDeckShuffle(side);
        return 0x64;
    default:
        return 0;
    }
}
