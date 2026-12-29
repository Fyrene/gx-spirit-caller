#include "game/ov002_duel.h"

struct Arg { u16 value; u16 side:1; u16 pad:13; u16 flip:1; u16 last:1; };
struct Ov002Self;
struct State { char pad[0x494]; u32 head; u16 entries[128]; char gap[0x10]; int phase; char gap2[0xf0]; int key, param; u32 max; int total; u32 used; int flag; int slots[5]; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern Ov002CardWord gOv002_CardListCards[];

extern int Card_GetAttack(int);
extern int Card_AllowsFusionSubstitute(int);
extern void Ov002_ShowPrompt(int,int);
extern void Ov002_OpenCardList(int,int,int,int);
extern int *Ov002_GetChosenListCard(void);
extern u32 Ov002_FindCard(int);
extern int Ov002_FindSlotByCopy(int);
extern int Ov002_FindInExtraDeck(int,int);
extern int Ov002_FindInHand(u32,u32);
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_GetSlotBaseAttack(int,int);
extern void *Ov002_GetCardWord(int,int,int);
extern int Ov002_GetRawCardIdAt(int,int,int);
extern int Ov002_GoesToGrave(int);
extern void Ov002_QueueCommand(u16,u16,u16,u16);
extern void Ov002_QueueRemoveFromPlayByHandCopy(int,Ov002CardWord *,int);
/* The wrapper's own definition types all three as void *; r0 and r2 carry the integer side and flags. */
extern void Ov002_SendHandCardToGrave(int,void *,int);
extern void Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(int,void *,int);
extern u32 Ov002_MoveSlotsByEffect(struct Arg *,u32,int,int);
extern int Ov002_RemoveSlotsFromPlay(void *, unsigned, int);
extern int Ov002_GetFusionMaterialCount(int);
extern void Ov002_LoadFusionRequirements(void);
extern int Ov002_MatchFusionMaterialCard(int,int);
extern int Ov002_MatchFusionMaterialSlot(int,int,int);
extern int Ov002_GetOwnFusionMaterialAction(int,int,int);
extern void *Ov002_FindHandOrFieldFusionMaterial(int);
extern int Ov002_CanFuseFromHandOrField(int,int);
/* The original keeps the second incoming argument live in r1 for this call; the callee ignores it. */
extern int Ov002_CanActivateFusionFromList(struct Ov002Self *);
extern void Ov002_PayChainEnergyCost(int);
extern void Ov002_StartKind7LocalSelection(int);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_StartSpecialSummonAskPosition(int,void *,int,int);
extern int Ov002_StartScreenCommand(int,int,int,int);
extern int pc_request_reference(int (*)(int, int, int));
#include "dialog_text.h"
extern void pc_request_text(int, const char *);
extern void pc_request_number(char out[256], const char *, int);

static inline int pack(u16 hi, u16 lo) { return lo | ((u32)hi << 16); }

/* Location of a ring entry, or 0 when its position is already held by a slot. */
static inline u32 locate(int packed)
{
    int i;
    u32 loc = Ov002_FindCard(packed);
    for (i = 0; i < 5; i++) loc = gOv002_Chain.used == (u32)gOv002_Chain.slots[i] ? 0 : loc;
    return loc;
}

int Ov002_ResolveFusionSummon(struct Arg *arg)
{
    char buf[256];
    int side = arg->side ^ arg->flip;
    int i, index, flags;
    u32 loc, packed;
    unsigned char kind;
    Ov002CardWord *p;

    switch (gOv002_Chain.phase) {
    case 0x80:
        if (!Ov002_CanActivateFusionFromList((struct Ov002Self *)arg)) return 0;
        Ov002_ShowPrompt(arg->side, 0x5b);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(side, 6, arg->value, 0);
        return 0x7e;
    case 0x7e: {
        Ov002CardWord *p;
        gOv002_Chain.key = ((Ov002CardWord *)Ov002_GetChosenListCard())->id;
        p = (Ov002CardWord *)Ov002_GetChosenListCard();
        gOv002_Chain.param = ((Ov002CardWord *)Ov002_GetChosenListCard())->index * 2 + p->player;
        if (!Ov002_CanFuseFromHandOrField(side, gOv002_Chain.key)) return 0;
        gOv002_Chain.max = Ov002_GetFusionMaterialCount(gOv002_Chain.key);
        gOv002_Chain.flag = Card_AllowsFusionSubstitute(gOv002_Chain.key) == 0;
        gOv002_Chain.used = 0;
        if (gOv002_PlayerTypes[side] == 1) return 0x64;
        Ov002_LoadFusionRequirements();
        if (gOv002_Chain.key == 0x1a4e) Ov002_ShowPrompt(side, 0x5c);
        else {
            pc_request_number(buf, DialogText_Get(12), gOv002_Chain.max);
            pc_request_text(side, buf);
        }
        return 0x7d;
    }
    case 0x7d:
        Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnFusionMaterialAction));
        return 0x7c;
    case 0x7c:
        if (Ov002_IsTargetPicked()) {
            int card;
            int packed;
            Ov002CardWord *p;
            u32 n;
            if (gOv002_Duel.selectedArea <= 4) card = Ov002_GetSlotCardId(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            else card = Ov002_GetRawCardIdAt(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea, gOv002_Duel.selectedIndex);
            p = Ov002_GetCardWord(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea, gOv002_Duel.selectedIndex);
            packed = ((Ov002CardWord *)Ov002_GetCardWord(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea, gOv002_Duel.selectedIndex))->index * 2 + p->player;
            if (Ov002_FindInHand(side, packed) >= 0) Ov002_MatchFusionMaterialCard(card, 1);
            else Ov002_MatchFusionMaterialSlot(side, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex, 1);
            /* The store is into the same struct, so the count is read again after it. */
            gOv002_Chain.entries[(gOv002_Chain.head + gOv002_Chain.used) & 127] = packed;
            n = gOv002_Chain.used;
            gOv002_CardListCards[n] = *(Ov002CardWord *)Ov002_GetCardWordByCopy(packed);
            Ov002_StartScreenCommand(0x2b, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea, pack(n, packed));
            gOv002_Chain.used++;
            if (gOv002_Chain.used < gOv002_Chain.max) return 0x7d;
            if (gOv002_Chain.key == 0x1a4e) {
                gOv002_Chain.slots[1] = 7;
                if (Ov002_FindHandOrFieldFusionMaterial(side)) return 0x7d;
                gOv002_Chain.max = gOv002_Chain.used;
            }
            gOv002_Chain.used = 0;
            return 0x64;
        }
        if (gOv002_Chain.key == 0x1a4e && gOv002_Chain.used >= 2) {
            gOv002_Chain.max = gOv002_Chain.used;
            gOv002_Chain.used = 0;
            return 0x64;
        }
        Ov002_StartScreenCommand(0x2c, 0, 0, 0);
        return 0x80;
    case 0x64:
        if (gOv002_Chain.used == 0) {
            u32 mask = 0;
            for (i = 0; i < (int)gOv002_Chain.max; i++) {
                int loc = Ov002_FindCard(gOv002_Chain.entries[(gOv002_Chain.head + i) & 127]);
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4b, (unsigned char)((u16)loc >> 8), i, gOv002_Chain.entries[(gOv002_Chain.head + i) & 127]);
            }
            gOv002_Chain.total = 0;
            for (i = 0; i < 5; i++) gOv002_Chain.slots[i] = 0xffff;
            for (i = 0; i < (int)gOv002_Chain.max; i++) {
                int loc = Ov002_FindSlotByCopy(gOv002_Chain.entries[(gOv002_Chain.head + i) & 127]);
                if (loc >= 0) {
                    int slot = (unsigned char)((u16)loc >> 8);
                    gOv002_Chain.slots[slot] = i;
                    mask |= 1 << (slot + side * 16);
                    if (gOv002_Chain.key == 0x18fb) gOv002_Chain.total += Ov002_GetSlotBaseAttack(side, slot);
                }
            }
            switch (arg->value) {
            case 0x149c: case 0x1920: case 0x1921: case 0x1a7f:
                Ov002_RemoveSlotsFromPlay(arg, mask, 0x20);
                break;
            default:
                Ov002_MoveSlotsByEffect(arg, mask, 14, 0x20);
                break;
            }
        }
        while (gOv002_Chain.used < gOv002_Chain.max) {
            packed = gOv002_Chain.entries[(gOv002_Chain.head + gOv002_Chain.used) & 127];
            loc = locate(packed);
            kind = (u16)loc >> 8;
            if (kind == 11) {
                index = (u16)(loc >> 16);
                flags = Ov002_GoesToGrave(packed) ? 0x20 : 0x10;
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4c, 11, gOv002_Chain.used, packed);
                Ov002_PayChainEnergyCost(side);
                if (arg->value == 0x149c) {
                    p = &gOv002_Duel.players[side & 1].hand[index];
                    Ov002_QueueRemoveFromPlayByHandCopy(side, p, flags);
                } else {
                    p = &gOv002_Duel.players[side & 1].hand[index];
                    Ov002_SendHandCardToGrave(side, p, flags);
                }
                if (gOv002_Chain.key == 0x18fb) gOv002_Chain.total += Card_GetAttack(p->id);
                gOv002_Chain.used++;
                return 0x64;
            } else if (kind == 14) {
                index = (u16)(loc >> 16);
                Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4c, 14, gOv002_Chain.used, packed);
                p = &gOv002_Duel.players[side & 1].grave[index];
                Ov002_QueueRemoveFromPlayByGraveCopyWithFlags(side, p, 0x10);
                if (gOv002_Chain.key == 0x18fb) gOv002_Chain.total += Card_GetAttack(p->id);
                gOv002_Chain.used++;
                return 0x64;
            } else {
                gOv002_Chain.used++;
            }
        }
        return 0x63;
    case 0x63:
        Ov002_QueueCommand((side ? 0x8000 : 0) | 0x4d, gOv002_Chain.key, gOv002_Chain.param, gOv002_Chain.max);
        index = Ov002_FindInExtraDeck(side, gOv002_Chain.param);
        Ov002_StartSpecialSummonAskPosition(side, &gOv002_Duel.players[side & 1].extra[index], 1, (arg->value << 16) | 1);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveFusionSummon)
