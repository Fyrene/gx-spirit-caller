/* Full phase from 02267fd4, with the same slot iteration and queue order. */
#include "standby.h"
#include "duel_commands.h"
#include "../duel_card_tables.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void request_target(const StandbyActions *actions, TargetFilter filter)
{
    if (!actions->select_target) {
        fputs("Unbound standby target selection 022592ec\n", stderr);
        abort();
    }
    actions->select_target(filter);
}

/* Ov002_FormatText and 0229cf10 each expand only the first matching
 * token. A card name is data, never a printf format. */
static void expand(char out[256], const char *format, const char *token, const char *value)
{
    const char *pos = strstr(format, token);
    size_t prefix = pos ? (size_t)(pos - format) : strlen(format);
    size_t insert = pos ? strlen(value) : 0;
    size_t suffix = pos ? strlen(pos + 2) : 0;
    if (prefix + insert + suffix >= 256) {
        fputs("Standby message exceeds 255 bytes\n", stderr);
        abort();
    }
    memcpy(out, format, prefix);
    memcpy(out + prefix, value, insert);
    if (pos) memcpy(out + prefix + insert, pos + 2, suffix);
    out[prefix + insert + suffix] = 0;
}

static void ask(const StandbyActions *actions, int message, int id, int cost)
{
    char name[256], complete[256], number[16];
    expand(name, DialogText_Get(message), "%s", Card_GetName(id));
    if (!actions->ask) {
        fputs("Unbound standby question Ov002_AskYesNo\n", stderr);
        abort();
    }
    if (message == 0xe8) {
        snprintf(number, sizeof number, "%d", cost);
        expand(complete, name, "%d", number);
        actions->ask(complete);
    } else {
        actions->ask(name);
    }
}

extern int Card_IsMonster(int);
extern int func_ov002_021b31b8(int,int,int,int);
extern int func_ov002_021b4098(int,int,int);
extern int Ov002_GetSlotEffectValue(int,int,int);
extern u32 Ov002_FindCard(u32);
extern int Ov002_GetSlotCounterBelowLimit(int,int);
extern int Ov002_CanIncreaseSlotCounter(int,int);
extern int Ov002_CountActiveCards(int);
extern int Ov002_CountTributableMonstersExcept(int,int);
extern int Ov002_CountSpellCountersOf(int);
extern void func_ov002_021d9144(int,int,int);
extern void func_ov002_021d91e0(int,int,int);
extern int Ov002_DestroySlotByCardId(int,int,int,int);
extern void func_ov002_021deb28(int,int);
extern void Ov002_QueueCardActivation(int,int,int);
extern void Ov002_QueueLoseLifePointsAsCost(int,int);
extern int Ov002_QueueLoseLifePointsByEffect(int,int,int,int);
extern void Ov002_QueueHandShuffle(int);
extern void func_ov002_02253d2c(int,int,int);
extern void func_ov002_02253ea4(int,int);
extern void func_ov002_02255ac8(int,int,int);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02267df4(int);
extern int func_ov002_02267f40(int,int,int);
extern int func_ov002_02267f90(int,int,int);
extern int func_ov002_02280980(int);

int pc_standby_phase(const int controllers[2], int *pending, const StandbyActions *actions)
{
    int id, remove;
    int slot;
    Ov002Duel *duel = &data_ov002_022cf16c;
    int player = duel->turnPlayer;
    Ov002Player *self = &duel->players[player & 1];
    unsigned skip=1;
    int marked=(self->slots[11].flags >> 24)&1;
    u32 i;
    if (!marked && func_ov002_021b4098(player,11,0x137e)==0) skip=0;
    switch (duel->stepState) {
    case 0:
        if(skip) {
            if(!marked) func_ov002_021ae400(player,0x134);
            duel->stepState=200;
            return 0;
        }
        Ov002_QueueCommand((u16)((player?0x8000:0)|13),0,0,0);
        duel->stepState++;
        duel->unk1d24=0;
        duel->scanIndex=0;
        return 0;
    case 1:
        if (!pc_standby_scan()) return 0;
        duel->stepState++;
        return 0;
    case 2:
        func_ov002_02244fe4(2,0);
        *pending=0;
        duel->stepState++;
        return 0;
    case 3:
        if(*pending) {duel->stepState--;return 0;}
        for(i=0;i<4;i++) if(!pc_standby_checks[i](player)) return 0;
        duel->stepState=100;
        return 0;
    case 100:
        duel->unk1d24=0; duel->scanIndex=0; duel->stepState++;
        /* fall through */
    case 101: {
        while(duel->unk1d24<2) {
            for(;duel->scanIndex<10;duel->scanIndex++) {
                slot=duel->scanIndex;
                int row=duel->unk1d24;
                int who=player^row;
                Ov002Player *other = &duel->players[who & 1];
                if(other->slots[slot].card.id && other->slots[slot].active) {
                    id=Ov002_GetSlotCardId(who,slot);
                    remove=0;
                    if(Card_IsMonster(id)) { if(slot<5) { /* monster slot */ } else continue; }
                    else { if(slot<5) continue; }
                    {
                        switch(id) {
                        case 0x1358: case 0x144a:
                            if(who==player) {
                                Ov002_QueueCardActivation(player,slot,self->slots[slot].card.index*2+self->slots[slot].card.player);
                                if(Ov002_CountTributableMonstersExcept(player,(u16)((u8)player|((u8)slot<<8)))>0) {duel->stepState=120;return 0;}
                                remove=1;
                            }
                            break;
                        case 0x134a: case 0x1360: case 0x1381: case 0x13f4: case 0x13f9: case 0x151a: case 0x1639:
                            if(who==player) {
                                Ov002_QueueCardActivation(player,slot,self->slots[slot].card.index*2+self->slots[slot].card.player);
                                if(self->lifePoints<=func_ov002_02267df4(id)) remove=1;
                                else {duel->stepState=110;return 0;}
                            }
                            break;
                        case 0x161b:
                            Ov002_QueueCardActivation((player^row),slot,other->slots[slot].card.index*2+other->slots[slot].card.player);
                            if(!Ov002_CountSpellCountersOf((player^row))) remove=1;
                            else {duel->stepState=130;return 0;}
                            break;
                        }
                        if(remove) Ov002_DestroySlotByCardId((player^row),slot,0,0);
                    }
                }
            }
            duel->scanIndex=0;
            duel->unk1d24++;
        }
        duel->stepState++;
        return 0;
    }
    case 102: {
        for(;duel->scanIndex<10;duel->scanIndex++) {
            slot=duel->scanIndex;
            int id,remove;
            if(self->slots[slot].card.id && self->slots[slot].active) {
                id=Ov002_GetSlotCardId(player,slot);
                remove=0;
                if(Card_IsMonster(id)) { if(slot<5) { /* monster slot */ } else continue; }
                else { if(slot<5) continue; }
                {
                    switch(id) {
                    case 0x168c: case 0x168d: case 0x168e: case 0x168f: case 0x1690: case 0x1691: case 0x1692:
                        if(!Ov002_CountActiveCards(0x169f)) {
                            int cost;
                            Ov002_QueueCardActivation(player,slot,self->slots[slot].card.index*2+self->slots[slot].card.player);
                            if(self->lifePoints<func_ov002_02267df4(id)) remove=1;
                            else {
                                cost=func_ov002_02267df4(id);
                                Ov002_QueueLoseLifePointsAsCost(player,cost);
                                if(func_ov002_021b31b8(player,duel->scanIndex,0x16a2,player) && duel->players[1-player].lifePoints>=cost) Ov002_QueueLoseLifePointsAsCost((1-player),cost);
                                if(func_ov002_021b31b8(player,duel->scanIndex,0x16a2,(1-player)) && self->lifePoints>=cost*2) Ov002_QueueLoseLifePointsAsCost(player,cost);
                            }
                        }
                        break;
                    case 0x1afc:
                        Ov002_QueueCardActivation(player,slot,self->slots[slot].card.index*2+self->slots[slot].card.player);
                        if(self->lifePoints<func_ov002_02267df4(id)) remove=1;
                        else Ov002_QueueLoseLifePointsAsCost(player,func_ov002_02267df4(id));
                        break;
                    }
                    if(remove) {
                        Ov002_DestroySlotByCardId(player,slot,0,0);
                        duel->scanIndex++;return 0;
                    }
                }
            }
        }
        duel->stepState=150;return 0;
    }
    case 110: {
        int id=Ov002_GetSlotCardId(player,duel->scanIndex);
        if(controllers[player]==1) {
            duel->dialogResult=1;
            switch(id) {
            case 0x1381: duel->dialogResult=self->lifePoints>0x1770;break;
            case 0x1360: duel->dialogResult=func_ov002_02280980(player)<=0;break;
            case 0x1639: duel->dialogResult=func_ov002_02280980(player)<0;break;
            }
            {
                u32 flags=self->slots[duel->scanIndex].flags;
                int active=self->slots[duel->scanIndex].active;
                if(!(active & ~((flags>>6)&1) & ~(((flags>>1)|(flags>>2))&1))) duel->dialogResult=0;
            }
        } else {
            ask(actions, 0xe8, id, func_ov002_02267df4(id));
        }
        duel->stepState++;return 0;
    }
    case 111:
        if(duel->dialogResult) Ov002_QueueLoseLifePointsAsCost(player,func_ov002_02267df4(Ov002_GetSlotCardId(player,duel->scanIndex)));
        else Ov002_DestroySlotByCardId(player,duel->scanIndex,0,0);
        duel->scanIndex++;duel->stepState=101;return 0;
    case 120:
        if(controllers[player]==1) {duel->dialogResult=0;duel->stepState++;return 0;}
        ask(actions, 0xe9, Ov002_GetSlotCardId(player,duel->scanIndex), 0);
        duel->stepState++;return 0;
    case 121:
        if(duel->dialogResult) {duel->stepState++;request_target(actions, func_ov002_02267f40);return 0;}
        Ov002_DestroySlotByCardId(player,duel->scanIndex,0,0);
        duel->scanIndex++;duel->stepState=101;return 0;
    case 122:
        if(Ov002_IsTargetPicked()) {
            func_ov002_021deb28(duel->selectedPlayer,duel->selectedArea+duel->selectedIndex);
            duel->scanIndex++;duel->stepState=101;return 0;
        }
        duel->stepState=120;return 0;
    case 130: {
        int who=player^duel->unk1d24;
        if(controllers[who]==1) {duel->dialogResult=0;duel->stepState++;return 0;}
        ask(actions, 0xdb, Ov002_GetSlotCardId(who,duel->scanIndex), 0);
        duel->stepState++;return 0;
    }
    case 131:
        if(duel->dialogResult) {duel->stepState++;request_target(actions, func_ov002_02267f90);return 0;}
        Ov002_DestroySlotByCardId(player^duel->unk1d24,duel->scanIndex,0,0);
        duel->scanIndex++;duel->stepState=101;return 0;
    case 132:
        if(Ov002_IsTargetPicked()) {
            func_ov002_021d91e0(duel->selectedPlayer,duel->selectedArea+duel->selectedIndex,-1);
            duel->scanIndex++;duel->stepState=101;return 0;
        }
        duel->stepState=130;return 0;
    case 150: duel->stepState=200;return 0;
    case 200: {
        for(slot=0;slot<5;slot++) {
            int id=self->slots[slot].card.id;
            if(id && self->slots[slot].active) {
                switch(id) {
                case 0xff9:func_ov002_02253d2c(player,slot,skip);break;
                case 0x14ac:func_ov002_02255ac8(player,slot,skip);break;
                }
            }
        }
        func_ov002_02253ea4(player,skip);
        for(slot=5;slot<10;slot++) {
            if(self->slots[slot].card.id && self->slots[slot].active && Ov002_CanIncreaseSlotCounter(player,slot)) {
                switch(self->slots[slot].card.id) {
                case 0x130d:case 0x131a:case 0x180f:
                    func_ov002_021d9144(player,slot,1);break;
                case 0x159c:
                    func_ov002_021d9144(player,slot,1);
                    if(!skip && !((self->slots[slot].flags>>6)&1) && Ov002_GetSlotCounterBelowLimit(player,slot)+1==2) {
                        int pair=Ov002_GetSlotEffectValue(player,slot,0x159c);
                        Ov002_QueueCardActivation(player,slot,self->slots[slot].card.index*2+self->slots[slot].card.player);
                        Ov002_DestroySlotByCardId(player,slot,0,0);
                        Ov002_QueueCommand(0x3f,(u16)((pair&1)|0x1e|(((u32)pair&0x3ff)<<6)),(u16)((player&1)|0x16|((self->handCount&0x3ff)<<6)),0);
                    }
                    break;
                case 0x15a0:
                    func_ov002_021d9144(player,slot,1);
                    if(!skip && !((self->slots[slot].flags>>6)&1)) {
                        int n=Ov002_GetSlotCounterBelowLimit(player,slot);
                        Ov002_QueueCardActivation(player,slot,self->slots[slot].card.index*2+self->slots[slot].card.player);
                        func_ov002_021e2b3c();
                        n=200<<n;
                        Ov002_QueueLoseLifePointsByEffect(player,n,0,0x15a0);
                        Ov002_QueueLoseLifePointsByEffect(1-player,n,1,0x15a0);
                        func_ov002_021e2c5c();
                    }
                    break;
                case 0x15ee:func_ov002_021d9144(player,slot,1);break;
                case 0x17a1:case 0x187c:
                    func_ov002_021d9144(player,slot,1);
                    if(!skip && Ov002_GetSlotCounterBelowLimit(player,slot)+1==2) {
                        Ov002_QueueCardActivation(player,slot,self->slots[slot].card.index*2+self->slots[slot].card.player);
                        Ov002_DestroySlotByCardId(player,slot,0,0);
                    }
                    break;
                case 0x1aa9:
                    func_ov002_021d9144(player,slot,1);
                    if(!skip && Ov002_GetSlotCounterBelowLimit(player,slot)+1==3) {
                        Ov002_QueueCardActivation(player,slot,self->slots[slot].card.index*2+self->slots[slot].card.player);
                        Ov002_DestroySlotByCardId(player,slot,0,self->slots[slot].card.id);
                    }
                    break;
                case 0x1a7e:if(skip)func_ov002_021d9144(player,slot,1);break;
                }
            }
        }
        if(Ov002_SlotHasEffect(player,11,0x12c8)) {
            int next=self->slots[11].chain;
            if(next) {
                do {
                    Ov002Node *node = &duel->nodes[next];
                    next=node->next;
                    if(node->kind==1 && node->pair==0x12c8) {
                        int turns=4-node->unk2High;
                        Ov002_QueueCommand((u16)((player?0x8000:0)|0x3b),0x12c8,1,turns);
                        if(!skip && node->unk2==0) {
                            int value=node->value;
                            int pair=Ov002_FindCard(value);
                            if(((u8)((u16)pair>>8))==15) {
                                Ov002_QueueShowCardEffect(player,0x12c8);
                                Ov002_QueueCommand(0x3f,(u16)(((u8)pair&1)|0x1e|(((u32)value&0x3ff)<<6)),(u16)((player&1)|0x16|((self->handCount&0x3ff)<<6)),0);
                            }
                        }
                    }
                }while(next);
            }
        }
        if(Ov002_SlotHasEffect(player,11,0x1811)) {
            int next=self->slots[11].chain;
            if(next) {
                do {
                    Ov002Node *node = &duel->nodes[next];
                    next=node->next;
                    if(node->kind==1 && node->pair==0x1811) {
                        int turns=2-node->unk2High;
                        Ov002_QueueCommand((u16)((player?0x8000:0)|0x3b),0x1811,1,turns);
                        if(!skip && node->unk2==0) {
                            int value=node->value;
                            int pair=Ov002_FindCard(value);
                            if(((u8)((u16)pair>>8))==15) {
                                Ov002_QueueShowCardEffect(player,0x1811);
                                Ov002_QueueCommand(0x3f,(u16)(((u8)pair&1)|0x1e|(((u32)value&0x3ff)<<6)),(u16)((player&1)|0x16|((self->handCount&0x3ff)<<6)),0);
                                Ov002_QueueHandShuffle(player);
                            }
                        }
                    }
                }while(next);
            }
        }
        duel->stepState++;return 0;
    }
    default:return 1;
    }
}
