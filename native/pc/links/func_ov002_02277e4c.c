#include "posture.h"
#include "game/ov002_selection.h"

extern int Card_GetFlipKind(int);
extern int Ov002_IsCardActiveAt(int, int, int);
extern int Ov002_IsSlotFaceUpWithoutFlags1Or2(int, int);
extern int Ov002_CountActiveCardsOf(int, int, int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_SlotHasAttribute(int, int, int);
extern void Ov002_QueueCommand(u16, u16, u16, u16);
extern int Ov002_DestroySlotByCardId(int, int, int, int);
extern void Ov002_QueueShowActiveCardEffects(int, int);
extern void Ov002_QueueSetSlotFlag(int, int, int, int);
extern int Ov002_TryTriggerEffect(int, int, int);
extern int Ov002_CheckPackedEffectActivation(u32, u16, int);
extern int Ov002_UpdateDisabledSlotEffects(void);
extern void Ov002_TriggerMysteriousPuppeteer(int, int);
extern int Ov002_RunSummonResponseEvent(int);
#define EVENT(p, s, id)                                                                                \
    ((((u32)(p) << 31) & 0x80000000) | 0xe200000 | (((u32)(s) << 16) & 0x1f0000) | (u16)(id))
int Ov002_RunFlipSummon(void) {
    Ov002Selection *c = &gOv002_Selection;
    SummonPacket m = {0};
    int i, j;
    u32 event;
    switch (c->phase) {
    case 0:
        Ov002_QueueCommand((c->player ? 0x8000 : 0) | 0x60, c->card, 0, 4);
        if (gOv002_Duel.players[c->player].slots[c->slot].value) {
            Ov002_QueueCommand((c->player ? 0x8000 : 0) | 0x34, (u16)c->slot, 1, 1);
            gOv002_Selection.part3 = 1;
        } else {
            Ov002_QueueCommand((c->player ? 0x8000 : 0) | 0x35, (u16)c->slot, 1, 2);
            gOv002_Selection.part3 = 0;
        }
        gOv002_Selection.phase++;
        return 0;
    case 1:
        Ov002_QueueCommand((c->player ? 0x8000 : 0) | 0x2c, c->card, c->slot, 1);
        gOv002_Selection.phase++;
        return 0;
    case 2:
        if (Ov002_GetSlotLevel(c->player, c->slot) < 3 && Ov002_CountActiveCards(0x1255) > 0) {
            Ov002_QueueShowActiveCardEffects(-1, 0x1255);
            Ov002_DestroySlotByCardId(c->player, c->slot,
                                      Ov002_CountActiveCardsOf(1 - c->player, 0x1255, -1) > 0, c->card);
            return 1;
        }
        gOv002_Selection.phase++;
        return 0;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return Ov002_RunSummonResponseEvent(0x20);
    case 8:
        if (gOv002_Duel.players[c->player].slots[c->slot].card.id == 0)
            return 1;
        Ov002_QueueCommand((c->player ? 0x8000 : 0) | 0x45, (u16)c->slot, gOv002_Selection.flags,
                           c->count);
        gOv002_Selection.phase++;
        return 0;
    case 9:
        if (Ov002_UpdateDisabledSlotEffects() != 0)
            return 0;
        Ov002_QueueSetSlotFlag(c->player, c->slot, 0x15, 1);
        Ov002_TriggerMysteriousPuppeteer(c->player, c->slot);
        for (i = 0; i < 5; i++) {
            if (i != c->slot && Ov002_IsCardActiveAt(c->player, i, 0x18b6)) {
                Ov002_TryTriggerEffect(
                    EVENT(c->player, i, 0x18b6),
                    (u16)(gOv002_Duel.players[c->player].slots[i].card.index * 2 +
                          gOv002_Duel.players[c->player].slots[i].card.player),
                    0);
            }
        }
        if (Ov002_SlotHasAttribute(c->player, c->slot, 5)) {
            for (j = 0; j < 2; j++) {
                int k = 0;
                int player = gOv002_Duel.turnPlayer ^ j;
                Ov002Slot *card = gOv002_Duel.players[player & 1].slots;
                for (; k < 5; k++, card++) {
                    if (player == c->player && k == c->slot)
                        continue;
                    if (Ov002_IsCardActiveAt(player, k, 0x19f0)) {
                        Ov002_TryTriggerEffect(EVENT(player, k, 0x19f0),
                                            (u16)(card->card.index * 2 + card->card.player), 0);
                    }
                }
            }
        }
        if (Ov002_IsSlotFaceUpWithoutFlags1Or2(c->player, c->slot)) {
            m.player = c->player;
            m.slot = c->slot;

            m.flag15 = 1;
            m.flag14 = c->mode & 1;
            m.id = gOv002_Duel.players[c->player].slots[c->slot].card.index * 2 +
                   gOv002_Duel.players[c->player].slots[c->slot].card.player;

            m.flag16 = 0;
            m.flag17 = (gOv002_Selection.flags & 1) > 0;
            m.type = 0;
            switch (c->card) {
            case 0x1005:
                if (gOv002_Selection.part3 == 0)
                    break;
                /* fall through */
            case 0x119a:
            case 0x120e:
            case 0x128a:
            case 0x1293:
            case 0x12b4:
            case 0x1334:
            case 0x1341:
            case 0x152a:
            case 0x152b:
            case 0x152e:
            case 0x1533:
            case 0x16bc:
            case 0x16fa:
            case 0x16fd:
            case 0x170c:
            case 0x186e:
            case 0x18ba:
            case 0x18bb:
            case 0x1900:
            case 0x19c6:
            case 0x19f1:
            case 0x1a9f:
                Ov002_TryTriggerEffect(EVENT(c->player, c->slot, c->card), (u16)m.id, summon_payload(m));
                break;
            }
            if (Card_GetFlipKind(c->card)) {
                event = EVENT(c->player, c->slot, c->card);
                if (Ov002_CheckPackedEffectActivation(event, (u16)m.id, summon_payload(m))) {
                    Ov002_QueueCommand((c->player ? 0x8000 : 0) | 0x61, c->card, 0, 0);
                    Ov002_TryTriggerEffect(event, (u16)m.id, summon_payload(m));
                }
            }
        }
        gOv002_Selection.phase++;
        return 0;
    }
    return 1;
}
