/* The ritual summons: which monster a ritual card may summon, which cards may
 * be offered for it, and the steps of the ritual itself. The table of ritual
 * monsters belongs to this file: only these functions use it, and four of
 * them walk it. */
typedef unsigned int u32;
typedef unsigned short u16;

typedef struct {
    u32 id : 13;       /* the monster */
    u32 ritual : 13;   /* the ritual card that summons it */
    u32 level : 6;
} Ritual;

typedef struct { u32 id : 13; u32 side : 1; u32 : 8; u32 index : 8; u32 : 2; } Card;
typedef struct { Card card; char pad4[4]; u16 faceUp; char pada[10]; } Entry;
typedef struct {
    char pad0[12];
    u32 count;
    char pad10[32];
    Entry entries[12];
    Card hand[80];
    char pad260[1544];
} Player;
typedef struct { u32 count; char pad4[2148]; } PlayerCount;
typedef struct {
    struct { u16 faceUp; char pad2[18]; } entries[12];
    char padf0[1912];
} PlayerFaceUp;   /* the .faceUp fields of the entries, under their own symbol */

typedef struct RitualRequest {
    u16 id;
    u16 side : 1; u16 : 15;
    u16 : 2; u16 blocked : 1; u16 : 13;
    u16 pad6;
    u16 index;         /* the chosen entry of the table */
    u16 count;         /* cards offered so far */
    u16 flags;
} Request;

typedef struct {
    char pad0[0x48c];
    u32 owner_handle; /* Packed field only. PC list owner is kept separately. */
    char pad490[4];
    u32 start;
    u16 ring[128];
    char pad598[0x10];
    int state, remaining, minimum;
} Game;
typedef struct { char pad[0xd70]; int side, kind, index; } Selection;
typedef struct { int pad, side; } Owner;

Ritual gOv002_Rituals[29] = {
    { 4362, 4679, 7 },
    { 4366, 4677, 8 },
    { 4370, 4676, 8 },
    { 4371, 4680, 6 },
    { 4707, 4682, 6 },
    { 4708, 4683, 6 },
    { 4710, 4685, 7 },
    { 4715, 4700, 7 },
    { 4716, 4698, 8 },
    { 4722, 4703, 7 },
    { 4723, 4702, 8 },
    { 4724, 4706, 7 },
    { 4725, 4705, 6 },
    { 4728, 4727, 8 },
    { 4737, 4802, 1 },
    { 5094, 5103, 8 },
    { 5175, 5176, 8 },
    { 5185, 5186, 6 },
    { 5600, 5601, 4 },
    { 5697, 5721, 8 },
    { 5781, 5783, 7 },
    { 5782, 5785, 8 },
    { 6342, 6351, 8 },
    { 6343, 6350, 3 },
    { 6612, 6617, 8 },
    { 6613, 6617, 8 },
    { 6991, 6997, 6 },
    { 6992, 6998, 6 },
    { 0, 0, 0 },
};

extern Game gOv002_Chain;
extern Selection data_ov002_022d016c;
extern Owner gOv002_DuelInfo;
extern int gOv002_PlayerTypes[];
extern Player gOv002_Duel[];
extern PlayerCount gOv002_HandCounts[];
extern PlayerFaceUp gOv002_Duel_SlotActive[];
extern u16 gOv002_ExtraTargets[];

extern int Card_IsMonster(int x);
extern int Card_IsToken(int unused0);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_ShowRitualTributePrompt(int x, int y);
extern void Ov002_AddToDuelRecord(int self, int arg1);
extern int Ov002_CardHasAttribute(int id, int kind);
extern u32 Ov002_FindCard(u32 key);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_GetHandCardLevel(int side, int index);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern void Ov002_TributeHandCard(int player, int index, int flag);
#include "links/ritual.h"
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_StartKind9CardSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
typedef int (*TargetFilter)(int, int, int);
extern void Ov002_AiPickTarget(int player, int kind, TargetFilter callback);
extern int pc_request_reference(TargetFilter);
extern struct PcTrigger *pc_list_owner(void);
#include <stddef.h>
_Static_assert(sizeof(Player) == 0x868 && sizeof(Entry) == 20, "duel player");
_Static_assert(offsetof(Request, index) == 8 && offsetof(Request, count) == 10 &&
               offsetof(Request, flags) == 12, "ritual trigger");
_Static_assert(offsetof(Game, start) == 0x494 && offsetof(Game, ring) == 0x498 &&
               offsetof(Game, state) == 0x5a8 && offsetof(Game, remaining) == 0x5ac &&
               offsetof(Game, minimum) == 0x5b0, "ritual state");
extern int Ov002_StartScreenCommand(int command, int a, int b, int c);

#define ROW(s) gOv002_Duel[(s) & 1]
#define ARR(s) ROW(s).hand
#define VALUE(p) ((p)->index * 2 + (p)->side)

int Ov002_CanCompleteRitualLevels(int *arr, int n, int target, int budget);
int Ov002_CanPerformRitualSummon(Request *req, int index);

/* May the ritual card arg0 summon table entry arg1? */
int Ov002_RitualSpellMatchesMonster(int arg0, int arg1) {
    Ritual *e = &gOv002_Rituals[arg1];
    if (arg0 == (int)e->ritual) {
        return 1;
    }
    switch (arg0) {
    case 0x1698:
        return Ov002_CardHasAttribute((int)e->id, 2);
    case 0x1716:
        return Ov002_CardHasAttribute((int)e->id, 5);
    default:
        return 0;
    }
}

int Ov002_HasAllowedRitualMonsterInHand(int arg0, int arg1) {
    unsigned int i = 0;

    if (i < gOv002_HandCounts[arg0 & 1].count) {
        do {
            if (gOv002_Rituals[arg1].id == gOv002_Duel[arg0 & 1].hand[i].id) {
                if (!Ov002_IsCardProhibited(gOv002_Duel[arg0 & 1].hand[i].id, -1)) {
                    return 1;
                }
            }
            i++;
        } while (i < gOv002_Duel[arg0 & 1].count);
    }
    return 0;
}

int Ov002_SumRitualHandLevels(int arg0, int arg1) {
    int sum = 0;
    unsigned int i = 0;
    int id;
    Card *p;
    Player *s;

    /* .count of this row; the member form swaps two registers. */
    if (i < *(u32 *)((char *)gOv002_HandCounts + (arg0 & 1) * 0x868)) {
        s = gOv002_Duel + (arg0 & 1);
        p = s->hand;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0) {
                if (id == arg1) {
                    arg1 = -1;
                } else {
                    sum += Ov002_GetHandCardLevel(arg0, p->index * 2 + p->side);
                }
            }
            i++;
            p++;
        } while (i < s->count);
    }
    return sum;
}

int Ov002_SumRitualFieldLevels(int arg0) {
    int i;
    int j;
    int sum = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov002_CanTribute(arg0, i, j) == 0) continue;
            if (Ov002_IsUnaffectedBySpell(i, j, 0) != 0) continue;
            if (arg0 != i && ROW(i).entries[j].faceUp == 0) continue;
            sum += Ov002_GetSlotLevel(i, j);
        }
    }
    return sum;
}

int Ov002_CanChooseRitualTribute(Request *arg, int side, int type, int slot) {
    int index;
    int id = gOv002_Rituals[arg->index].id;
    int target = gOv002_Chain.remaining;
    int total;
    int budget = gOv002_Chain.minimum;
    int value;
    int n;
    int i,j,k;
    int values[42];
    if (type == 11) {
        Card *p = gOv002_Duel[side & 1].hand;
        int cid = p[slot].id;
        index = p[slot].index*2 + p[slot].side;
        value = Ov002_GetHandCardLevel(side,index);
        if (side != arg->side) return 0;
        if (arg->count == 0) {
            if (Ov002_FindFreeMonsterZone(arg->side)<0) return 0;
        }
        if (Card_IsMonster(cid)==0) return 0;
        if (cid == id) {
            if (Ov002_CountInHand(side,(u16)cid)<2) return 0;
        }
    } else {
        if (type+slot <= 4) {
            Card *p = &gOv002_Duel[side & 1].entries[type + slot].card;
            index=p->index*2+p->side;
            value=Ov002_GetSlotLevel(side,type+slot);
            if (Ov002_CanTribute(arg->side,side,type+slot)==0) return 0;
            if (Ov002_IsUnaffectedBySpell(side,type+slot,0)!=0) return 0;
            if (side != arg->side) {
                if (gOv002_Duel_SlotActive[side & 1].entries[type + slot].faceUp==0) return 0;
            }
            if (arg->count == 0) {
                if (Ov002_FindFreeMonsterZone(arg->side)<0) {
                    if (side != arg->side || Ov002_IsZoneUsable(side,type+slot)==0) return 0;
                }
            }
        } else return 0;
    }
    if (value == 0) return 0;
    for (i=0;i<arg->count;i++) {
        if (index == gOv002_Chain.ring[(gOv002_Chain.start+i)&127]) return 0;
    }
    if (arg->id==0x1698 || arg->id==0x1716 || arg->id==0x19d9) budget=1;
    if (value>=target) {
        if (value<target+budget) return 1;
    }
    if (budget>=value) budget=value;
    target-=value;
    n=0;
    i=0;
    if ((u32)i < gOv002_HandCounts[arg->side & 1].count) do {
        int cid=gOv002_Duel[arg->side & 1].hand[i].id;
        int idx;
        if (type==11 && slot==i) continue;
        if (Card_IsMonster(cid)==0) continue;
        if (cid==id) { id=-1; continue; }
        idx=gOv002_Duel[arg->side & 1].hand[i].index*2+gOv002_Duel[arg->side & 1].hand[i].side;
        for (j=0;j<arg->count;j++) {
            if (idx==gOv002_Chain.ring[(gOv002_Chain.start+j)&127]) { idx=0; break; }
        }
        if (idx!=0 && n<42) values[n++]=Ov002_GetHandCardLevel(arg->side,idx);
    } while ((u32)++i<gOv002_Duel[arg->side & 1].count);
    total=type+slot;
    for (j=0;j<2;j++) {
        for (k=0;k<5;k++) {
            if (Ov002_CanTribute(arg->side,j,k)==0) continue;
            if (Ov002_IsUnaffectedBySpell(j,k,0)!=0) continue;
            if (side==j && k==total) continue;
            if (side!=j && gOv002_Duel[j & 1].entries[k].faceUp==0) continue;
            index=gOv002_Duel[j & 1].entries[k].card.index*2+gOv002_Duel[j & 1].entries[k].card.side;
            for (i=0;i<arg->count;i++) {
                if (index==gOv002_Chain.ring[(gOv002_Chain.start+i)&127]) { index=0; break; }
            }
            if (index!=0 && n<42) values[n++]=Ov002_GetSlotLevel(j,k);
        }
    }
    return Ov002_CanCompleteRitualLevels(values,n-1,target,budget);
}

int Ov002_CanCompleteRitualLevels(int *arr, int n, int target, int budget) {
    if (n >= 0) {
        int upper = target + budget;
        do {
            int v = arr[n];
            if (v < target) {
                if (n != 0) {
                    int newBudget = (budget < v) ? budget : v;
                    if (Ov002_CanCompleteRitualLevels(arr, n - 1, target - v, newBudget) != 0)
                        return 1;
                }
            } else {
                if (v < upper)
                    return 1;
            }
            n--;
        } while (n >= 0);
    }
    return 0;
}

int Ov002_GetRitualMonsterAction(int arg0, int arg1, int arg2) {
    int i;
    if (arg0 == ((Request *)pc_list_owner())->side && arg1 == 0xb) {
        for (i = 0; gOv002_Rituals[i].id; i++) {
            if (gOv002_Rituals[i].id == ROW(arg0).hand[arg2].id) {
                if (Ov002_CanPerformRitualSummon((Request *)pc_list_owner(), i) != 0) {
                    return 0x800;
                }
            }
        }
    }
    return 0;
}

int Ov002_GetRitualTributeAction(int arg0, int arg1, int arg2) {
    return Ov002_CanChooseRitualTribute((Request *)pc_list_owner(), arg0, arg1, arg2) != 0 ? 0x800 : 0;
}

int Ov002_GetRemainingRitualLevel(void) {
    return gOv002_Chain.remaining;
}

int Ov002_CanPerformRitualSummon(Request *req, int index) {
    int side, id, value, sum;
    int i, j;
    if (Ov002_RitualSpellMatchesMonster(req->id, index) == 0) return 0;
    if (Ov002_HasAllowedRitualMonsterInHand(req->side, index) == 0) return 0;
    if (Ov002_IsSummonTypeAndAttributeAllowed(req->side, gOv002_Rituals[index].id) == 0) return 0;
    req->index = index;
    gOv002_Chain.remaining = gOv002_Rituals[index].level;
    gOv002_Chain.minimum = 0xff;
    if (Ov002_FindFreeMonsterZone(req->side) < 0) {
        for (i = 0; i < 5; i++) {
            if (gOv002_Duel[req->side & 1].entries[i].card.id != 0) {
                if (Ov002_CanChooseRitualTribute(req, req->side, 0, i) != 0) {
                    if (Ov002_IsZoneUsable(req->side, i) != 0) return 1;
                }
            }
        }
        return 0;
    }
    if (req->id == 0x1698 || req->id == 0x1716 || req->id == 0x19d9) {
        id = gOv002_Rituals[index].id;
        for (side = 0; side < 2; side++) {
            for (j = 0; j < 5; j++) {
                if (gOv002_Duel[side & 1].entries[j].card.id != 0) {
                    if (Ov002_CanChooseRitualTribute(req, side, 0, j) != 0) return 1;
                }
            }
        }
        i = 0;
        if ((u32)i < gOv002_HandCounts[req->side & 1].count) {
            do {
                value = ROW(req->side).hand[i].id;
                if (Card_IsMonster(value) != 0) {
                    if (value == id) id = -1;
                    else if (Ov002_CanChooseRitualTribute(req, req->side, 0xb, i) != 0) return 1;
                }
                i++;
            } while ((u32)i < ROW(req->side).count);
        }
    } else {
        sum = Ov002_SumRitualHandLevels(req->side, gOv002_Rituals[index].id);
        sum += Ov002_SumRitualFieldLevels(req->side);
        return sum >= (int)gOv002_Rituals[index].level;
    }
    return 0;
}

/* Can this player perform any ritual at all? */
int Ov002_CanActivateRitualSummon(Request *arg0) {
    int i;
    if (Ov002_CanSpecialSummon(arg0->side) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x13f2) != 0) {
        return 0;
    }
    for (i = 0; gOv002_Rituals[i].id; i++) {
        if (Ov002_CanPerformRitualSummon(arg0, i) != 0) {
            return 1;
        }
    }
    return 0;
}

int Ov002_ResolveRitualSummon(struct PcTrigger *trigger) {
    Request *self = (void *)trigger;
    Card *slots;
    unsigned int n;
    int id;
    int player;
    int result;
    int i;
    int index;
    int kind;
    int amount;
    int j;
    int side;
    int bits;
    if (self->blocked) return 0;
    switch (gOv002_Chain.state) {
    case 0x80:
        gOv002_Chain.remaining = 0;
        self->flags = 0;
        if (Ov002_CanActivateRitualSummon(self) == 0) return 0;
        id = self->id;
        if (id == 0x1698 || id == 0x1716 || id == 0x19d9) {
            side = self->side;
            if (gOv002_PlayerTypes[side] == 1) {
                n = 0;
                if (n < gOv002_HandCounts[side & 1].count) do {
                    if (Ov002_GetRitualMonsterAction(side, 0xb, n) != 0) {
                        id = ARR(self->side)[n].id;
                        for (i = 0; gOv002_Rituals[i].id; i++) {
                            if (gOv002_Rituals[i].id == id) self->index = i;
                        }
                        return 0x7e;
                    }
                    n++;
                    side = self->side;
                } while (n < ROW(side).count);
            } else {
                Ov002_ShowPrompt(side, 0x11e);
                Ov002_StartKind9CardSelection(pc_request_reference(Ov002_GetRitualMonsterAction));
            }
            return 0x7f;
        }
        for (i = 0; gOv002_Rituals[i].ritual; i++) {
            if (gOv002_Rituals[i].ritual == id) { self->index = i; break; }
        }
        return 0x7e;
    case 0x7f:
        if (Ov002_IsTargetPicked() != 0) {
            side = self->side;
            id = ARR(side)[data_ov002_022d016c.index].id;
            for (i = 0; gOv002_Rituals[i].id; i++) {
                if (gOv002_Rituals[i].id == id) self->index = i;
            }
            return 0x7e;
        }
        return 0x80;
    case 0x7e:
        gOv002_Chain.remaining = gOv002_Rituals[self->index].level;
        gOv002_Chain.minimum = 0xff;
        self->count = 0;
        if (gOv002_PlayerTypes[self->side] == 0)
            Ov002_ShowRitualTributePrompt(0xcf, gOv002_Chain.remaining);
        return 0x7d;
    case 0x7d:
        side = self->side;
        if (gOv002_PlayerTypes[side] == 1)
            Ov002_AiPickTarget(side, self->id, Ov002_GetRitualTributeAction);
        else Ov002_StartKind9CardSelection(pc_request_reference(Ov002_GetRitualTributeAction));
        return 0x7c;
    case 0x7c:
        if (Ov002_IsTargetPicked() != 0) {
            kind = data_ov002_022d016c.kind;
            if (kind == 0xb) {
                side = data_ov002_022d016c.side;
                index = data_ov002_022d016c.index;
                amount = Ov002_GetHandCardLevel(self->side, VALUE(&ARR(self->side)[index]));

                slots = ARR(side);
                Ov002_StartScreenCommand(0x28, side, 0xb, VALUE(&slots[index]));
                gOv002_ExtraTargets[(gOv002_Chain.start + self->count) & 0x7f] = VALUE(&slots[index]);
                self->count++;
                self->flags |= 1 << slots[index].side;
            } else {
                player = data_ov002_022d016c.side;
                j = kind + data_ov002_022d016c.index;
                amount = Ov002_GetSlotLevel(player, j);

                Ov002_StartScreenCommand(0x28, player, j, VALUE(&ROW(player).entries[j].card));
                gOv002_ExtraTargets[(gOv002_Chain.start + self->count) & 0x7f] = VALUE(&ROW(player).entries[j].card);
                self->count++;
                if (Card_IsToken(ROW(player).entries[j].card.id) == 0)
                    self->flags |= 1 << ROW(player).entries[j].card.side;
            }
            result = gOv002_Chain.remaining - amount;
            if (result < 0) result = 0;
            gOv002_Chain.remaining = result;
            gOv002_Chain.minimum = amount < gOv002_Chain.minimum ? amount : gOv002_Chain.minimum;
            return gOv002_Chain.remaining == 0 ? 0x64 : 0x7d;
        }
        Ov002_StartScreenCommand(0x29, 0, 0, 0);
        gOv002_Chain.remaining = gOv002_Rituals[self->index].level;
        gOv002_Chain.minimum = 0xff;
        self->count = 0;
        return 0x7d;
    case 0x64:
        bits = 0;
        for (j = 0; j < self->count; j++) {
            result = Ov002_FindCard(gOv002_Chain.ring[(gOv002_Chain.start + j) & 0x7f]);
            i = (unsigned char)((u16)result >> 8);
            if ((u32)i <= 0xa) bits |= 1 << (i + ((unsigned char)result << 4));
            else Ov002_TributeHandCard((unsigned char)result, (u16)((u32)result >> 16), 1);
        }
        Ov002_TributeSlots(trigger, bits);
        return 0x63;
    case 0x63:
        i = Ov002_FindInHandById(self->side, gOv002_Rituals[self->index].id);
        side = self->side;
        Ov002_StartSpecialSummonAskPosition(side, &ARR(side)[i], 1, 1);
        if (self->side == gOv002_DuelInfo.side) Ov002_AddToDuelRecord(0x24, 1);
        return 0x62;
    case 0x62:
        if (Ov002_CountActiveCards(0x19da) != 0) {
            side = self->side;
            if (self->flags & (1 << side)) Ov002_QueueDeckShuffle(side);
            side = 1 - self->side;
            if (self->flags & (1 << side)) Ov002_QueueDeckShuffle(side);
        }
        return 0;
    default:
        return 0;
    }
}

#include "checks.h"

int check_Ov002_CanActivateRitualSummon(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateRitualSummon(card);
}
