/* Activation and tribute eligibility, EUR 02246e5c through 02247ad8.
 * Resolution 02247b6c is a separate operation. */
#include "../list_owner.h"

_Static_assert(sizeof(PcTrigger)==24 && offsetof(PcTrigger,ritual_count)==10,"ritual fields");
_Static_assert(offsetof(LegacyEvents,list_start)==0x494 &&
               offsetof(LegacyEvents,list_ring)==0x498 &&
               offsetof(LegacyEvents,ritual_remaining)==0x5ac &&
               offsetof(LegacyEvents,ritual_minimum)==0x5b0,"shared ritual state");

typedef struct {
    u32 id : 13;       /* the monster */
    u32 ritual : 13;   /* the ritual card that summons it */
    u32 level : 6;
} Ritual;

Ritual data_ov002_022cacc0[29] = {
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

extern int Card_IsMonster(int x);
extern int Ov002_CardHasAttribute(int id, int kind);
extern int Ov002_CountActiveCards(int id);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_FindFreeMonsterZone(int arg0);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_IsCardProhibited(int a, int b);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int func_ov002_021c38c4(int side, int index);
extern int Ov002_CountInHand(int arg0, int arg1);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CanSpecialSummon(int a);
extern int func_ov002_021ca3f0(int arg0, int arg1);

#define ROW(s) data_ov002_022cf16c.players[(s) & 1]

int func_ov002_02247670(int *arr, int n, int target, int budget);
int func_ov002_022477e8(PcTrigger *req, int index);

/* May the ritual card arg0 summon table entry arg1? */
int func_ov002_02246e5c(int arg0, int arg1) {
    Ritual *e = &data_ov002_022cacc0[arg1];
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

int func_ov002_02246ecc(int arg0, int arg1) {
    unsigned int i = 0;

    if ((unsigned)i < ROW(arg0).handCount) {
        do {
            if (data_ov002_022cacc0[arg1].id == ROW(arg0).hand[i].id) {
                if (!Ov002_IsCardProhibited(ROW(arg0).hand[i].id, -1)) {
                    return 1;
                }
            }
            i++;
        } while ((unsigned)i < ROW(arg0).handCount);
    }
    return 0;
}

int func_ov002_02246f68(int arg0, int arg1) {
    int sum = 0;
    unsigned int i = 0;
    int id;
    Ov002CardWord *p;
    Ov002Player *s;

    if (i < ROW(arg0).handCount) {
        s = &ROW(arg0);
        p = s->hand;
        do {
            id = p->id;
            if (Card_IsMonster(id) != 0) {
                if (id == arg1) {
                    arg1 = -1;
                } else {
                    sum += func_ov002_021c38c4(arg0, p->index * 2 + p->player);
                }
            }
            i++;
            p++;
        } while (i < s->handCount);
    }
    return sum;
}

int func_ov002_0224701c(int arg0) {
    int i;
    int j;
    int sum = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            if (Ov002_CanTribute(arg0, i, j) == 0) continue;
            if (Ov002_IsUnaffectedBySpell(i, j, 0) != 0) continue;
            if (arg0 != i && ROW(i).slots[j].active == 0) continue;
            sum += Ov002_GetSlotLevel(i, j);
        }
    }
    return sum;
}

int func_ov002_022470c4(PcTrigger *arg, int side, int type, int slot) {
    int index;
    int id = data_ov002_022cacc0[arg->ritual_index].id;
    int target = data_ov002_022ce288.ritual_remaining;
    int total;
    int budget = data_ov002_022ce288.ritual_minimum;
    int value;
    int n;
    int i,j,k;
    int values[42];
    if (type == 11) {
        Ov002CardWord *p = ROW(side).hand;
        int cid = p[slot].id;
        index = p[slot].index*2 + p[slot].player;
        value = func_ov002_021c38c4(side,index);
        if (side != arg->side) return 0;
        if (arg->ritual_count == 0) {
            if (Ov002_FindFreeMonsterZone(arg->side)<0) return 0;
        }
        if (Card_IsMonster(cid)==0) return 0;
        if (cid == id) {
            if (Ov002_CountInHand(side,(u16)cid)<2) return 0;
        }
    } else {
        if (type+slot <= 4) {
            Ov002CardWord *p = &ROW(side).slots[type + slot].card;
            index=p->index*2+p->player;
            value=Ov002_GetSlotLevel(side,type+slot);
            if (Ov002_CanTribute(arg->side,side,type+slot)==0) return 0;
            if (Ov002_IsUnaffectedBySpell(side,type+slot,0)!=0) return 0;
            if (side != arg->side) {
                if (ROW(side).slots[type + slot].active==0) return 0;
            }
            if (arg->ritual_count == 0) {
                if (Ov002_FindFreeMonsterZone(arg->side)<0) {
                    if (side != arg->side || Ov002_IsZoneUsable(side,type+slot)==0) return 0;
                }
            }
        } else return 0;
    }
    if (value == 0) return 0;
    for (i=0;i<arg->ritual_count;i++) {
        if (index == data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start+i)&127]) return 0;
    }
    if (arg->id==0x1698 || arg->id==0x1716 || arg->id==0x19d9) budget=1;
    if (value>=target) {
        if (value<target+budget) return 1;
    }
    if (budget>=value) budget=value;
    target-=value;
    n=0;
    i=0;
    if ((unsigned)i < ROW(arg->side).handCount) do {
        int cid=ROW(arg->side).hand[i].id;
        int idx;
        if (type==11 && slot==i) continue;
        if (Card_IsMonster(cid)==0) continue;
        if (cid==id) { id=-1; continue; }
        idx=ROW(arg->side).hand[i].index*2+ROW(arg->side).hand[i].player;
        for (j=0;j<arg->ritual_count;j++) {
            if (idx==data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start+j)&127]) { idx=0; break; }
        }
        if (idx!=0 && n<42) values[n++]=func_ov002_021c38c4(arg->side,idx);
    } while ((unsigned)++i<ROW(arg->side).handCount);
    total=type+slot;
    for (j=0;j<2;j++) {
        for (k=0;k<5;k++) {
            if (Ov002_CanTribute(arg->side,j,k)==0) continue;
            if (Ov002_IsUnaffectedBySpell(j,k,0)!=0) continue;
            if (side==j && k==total) continue;
            if (side!=j && ROW(j).slots[k].active==0) continue;
            index=ROW(j).slots[k].card.index*2+ROW(j).slots[k].card.player;
            for (i=0;i<arg->ritual_count;i++) {
                if (index==data_ov002_022ce288.list_ring[(data_ov002_022ce288.list_start+i)&127]) { index=0; break; }
            }
            if (index!=0 && n<42) values[n++]=Ov002_GetSlotLevel(j,k);
        }
    }
    return func_ov002_02247670(values,n-1,target,budget);
}

int func_ov002_02247670(int *arr, int n, int target, int budget) {
    if (n >= 0) {
        int upper = target + budget;
        do {
            int v = arr[n];
            if (v < target) {
                if (n != 0) {
                    int newBudget = (budget < v) ? budget : v;
                    if (func_ov002_02247670(arr, n - 1, target - v, newBudget) != 0)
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

int func_ov002_022476e8(int arg0, int arg1, int arg2) {
    int i;
    if (arg0 == pc_list_owner()->side && arg1 == 0xb) {
        for (i = 0; data_ov002_022cacc0[i].id; i++) {
            if (data_ov002_022cacc0[i].id == ROW(arg0).hand[arg2].id) {
                if (func_ov002_022477e8(pc_list_owner(), i) != 0) {
                    return 0x800;
                }
            }
        }
    }
    return 0;
}

int func_ov002_022477a0(int arg0, int arg1, int arg2) {
    return func_ov002_022470c4(pc_list_owner(), arg0, arg1, arg2) != 0 ? 0x800 : 0;
}

int func_ov002_022477d8(void) {
    return data_ov002_022ce288.ritual_remaining;
}

int func_ov002_022477e8(PcTrigger *req, int index) {
    int side, id, value, sum;
    int i, j;
    if (func_ov002_02246e5c(req->id, index) == 0) return 0;
    if (func_ov002_02246ecc(req->side, index) == 0) return 0;
    if (func_ov002_021ca3f0(req->side, data_ov002_022cacc0[index].id) == 0) return 0;
    req->ritual_index = index;
    data_ov002_022ce288.ritual_remaining = data_ov002_022cacc0[index].level;
    data_ov002_022ce288.ritual_minimum = 0xff;
    if (Ov002_FindFreeMonsterZone(req->side) < 0) {
        for (i = 0; i < 5; i++) {
            if (ROW(req->side).slots[i].card.id != 0) {
                if (func_ov002_022470c4(req, req->side, 0, i) != 0) {
                    if (Ov002_IsZoneUsable(req->side, i) != 0) return 1;
                }
            }
        }
        return 0;
    }
    if (req->id == 0x1698 || req->id == 0x1716 || req->id == 0x19d9) {
        id = data_ov002_022cacc0[index].id;
        for (side = 0; side < 2; side++) {
            for (j = 0; j < 5; j++) {
                if (ROW(side).slots[j].card.id != 0) {
                    if (func_ov002_022470c4(req, side, 0, j) != 0) return 1;
                }
            }
        }
        i = 0;
        if ((unsigned)i < ROW(req->side).handCount) {
            do {
                value = ROW(req->side).hand[i].id;
                if (Card_IsMonster(value) != 0) {
                    if (value == id) id = -1;
                    else if (func_ov002_022470c4(req, req->side, 0xb, i) != 0) return 1;
                }
                i++;
            } while ((unsigned)i < ROW(req->side).handCount);
        }
    } else {
        sum = func_ov002_02246f68(req->side, data_ov002_022cacc0[index].id);
        sum += func_ov002_0224701c(req->side);
        return sum >= (int)data_ov002_022cacc0[index].level;
    }
    return 0;
}

/* Can this player perform any ritual at all? */
int func_ov002_02247ad8(PcTrigger *arg0) {
    int i;
    if (Ov002_CanSpecialSummon(arg0->side) == 0) {
        return 0;
    }
    if (Ov002_CountActiveCards(0x13f2) != 0) {
        return 0;
    }
    for (i = 0; data_ov002_022cacc0[i].id; i++) {
        if (func_ov002_022477e8(arg0, i) != 0) {
            return 1;
        }
    }
    return 0;
}

#include "checks.h"

int check_func_ov002_02247ad8(void *card, void *context)
{
    (void)context;
    return func_ov002_02247ad8(card);
}
