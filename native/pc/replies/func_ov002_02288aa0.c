#include <stddef.h>
typedef unsigned short u16;
struct Self { u16 f0; u16 b0:1; u16 pad:5; u16 kind:6; u16 rest:4; };
struct Slot { unsigned id:13; unsigned rest:19; };
struct Entry { unsigned id:13; unsigned rest:19; u16 pad, defense, shown; char tail[10]; };
struct Player { int life; char pad[44]; struct Entry cards[12]; struct Slot hand[80]; char tail[1544]; };
/* EUR 022899c4 starts at the hand. The deck follows at 0x260. */
_Static_assert(offsetof(struct Player,hand)==0x120 && sizeof(struct Slot)==4 &&
               offsetof(struct Player,tail)==0x260 && sizeof(struct Player)==0x868,
               "AI hand view");
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 :10; } Card021c1e44;
struct F02291214_Self;
extern int gOv002_Battle[];
extern struct Player gOv002_Duel[];
struct Field { u16 value; char pad[18]; };
struct Rows { struct Field cards[12]; char pad[1912]; };
struct Count { unsigned value; char pad[2148]; };
extern struct Count gOv002_HandCounts[], gOv002_Duel_PlayerFlags[];
extern struct Rows gOv002_Duel_BattlePosition[], gOv002_Duel_SlotActive[];
extern unsigned int Card_GetLevel(int id);
extern int Card_GetAttack(int unused0), Card_IsFusion(int unused0), Card_IsElementalHero(int id), Card_GetFlipKind(int id), Card_IsSpecialSummonOnly(int a);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_GetSlotCardId(int a,int b);
extern int Ov002_CountActiveCardsOf(int player,int id,int except);
extern int Ov002_CountSlotMatches(int self,int arg2);
extern int Ov002_CountMonsters(int arg0);
extern int Ov002_CountFaceUpMonstersWhere(int player,int (*fn)(int));
extern int Ov002_CountMonstersWithFilters(int side,int x,int y);
extern int Ov002_CountSpellsAndTraps(int a);
extern int Ov002_IsSlotUnaffectedByEffect(Card021c1e44 *a0,int a1,int a2);
extern int Ov002_CountInHandAtOrAboveLevel(int arg0,int arg1);
extern int Ov002_GetSlotAttack(int a,int b),Ov002_GetSlotDefense(int a,int b);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_FindExtremeMonsterStat(unsigned short *p,unsigned short *out);
/* This dispatcher forwards the integer player to its handler. */
extern int Ov002_CountListableCards(int self,int arg1,int arg2);
extern int Ov002_EffectFitsSlot(void *a0,int a1,int a2);
extern int Ov002_CountFittingSlotsOf(void *a,int b);
extern int Ov002_AiGetHighestEligibleAttack(int player,int count,int mode);
extern int Ov002_AiRateLifeGain(int arg0);
extern int Ov002_AiChooseOneListCard(int a,int b,int c);
extern int Ov002_AiCompareBoards(int arg0);
extern int Ov002_AiGetHighestPositionStat(int player);
extern int Ov002_AiGetBestMonsterStat(int a,int player,int skip,int attack,int defense);
extern int Ov002_AiAtRiskOfLethalAttack(int player);
extern int Ov002_AiHasListableCards(struct F02291214_Self *self, struct Self *other);
#define LIFE(p) gOv002_Duel[(p)&1].life
#define ID(p,i) gOv002_Duel[(p)&1].cards[i].id
#define H(p,i,s) s[(p)&1].cards[i].value
int Ov002_AiTestAttackDeclarationReply(struct Self *self,struct Self *other) {
    int side, tpos, attack, player, defense, direct, pos, target;
    int i;
    u16 buf;
    u16 kind=(u16)(self->kind + 0xffee);
    if (kind <= 1) {
        side=self->b0;
        tpos=gOv002_Battle[8];
        player=gOv002_Battle[0];
        pos=gOv002_Battle[7];
        target=gOv002_Battle[1];
        direct=tpos>=5 ? 1:0;
        attack=Ov002_GetSlotAttack(player,pos);
        defense=direct ? 0 :
            H(target,tpos,gOv002_Duel_BattlePosition) ? Ov002_GetSlotDefense(target,tpos) :
            Ov002_GetSlotAttack(target,tpos);
        switch(self->f0) {
        case 0x1254:
            if(Ov002_FindExtremeMonsterStat((u16 *)self,&buf)<0) return 0;
            if(Ov002_IsSlotUnaffectedByEffect((Card021c1e44 *)self,buf&255,(buf>>8)&255)!=0) return 0;
            return player==1-self->b0;
        case 0x12e2: case 0x1402: case 0x143b: case 0x14f5: case 0x153f: case 0x1579: case 0x15f5: case 0x16e2: case 0x17fe: case 0x1a18: case 0x1b28:
            return player==1-self->b0;
        case 0x17b5:
            if(direct) { if(player==1-self->b0) return 1; }
            return 0;
        case 0x1575: {
            int n=Ov002_CountSpellsAndTraps(1-self->b0);
            return n>=Ov002_CountSpellsAndTraps(self->b0);
        }
        case 0x171a:
            if(player==1-self->b0) {
                int id=ID(player,pos);
                if((int)Card_GetLevel(id)>4 || Card_IsSpecialSummonOnly(id)!=0) return 1;
                if(direct) { if(attack>=LIFE(side)) return 1; }
            }
            return 0;
        case 0x140a: {
            if(player==1-side && !direct) {
                if(attack>=defense) {
                    for(i=0;i<5;i++) {
                        if(i!=tpos && ID(side,i)!=0 && gOv002_Duel[side&1].cards[i].defense==0) {
                            if(Ov002_GetSlotAttack(side,i)>attack) return 1;
                        }
                    }
                }
            }
            return 0;
        }
        case 0x1420:
            if(player==1-side && !direct) {
                if(attack>=defense) {
                    if(attack>=LIFE(side)) return 0;
                    if(H(target,tpos,gOv002_Duel_SlotActive)==0) return 0;
                    return Card_GetFlipKind(ID(target,tpos))!=0;
                }
            }
            return 0;
        case 0x146b: {
            side=1-side;
            if(player==side && !direct) {
                if(attack>=defense) {
                    for(i=0;i<5;i++) {
                        if(i!=pos && ID(side,i)!=0 && gOv002_Duel[side&1].cards[i].shown!=0) {
                            if(Ov002_GetSlotAttack(side,i)<defense) return 1;
                        }
                    }
                }
            }
            return 0;
        }
        case 0x1316: case 0x1317: case 0x1381: case 0x13f9: case 0x1805: case 0x1908: case 0x1aac: case 0x1b2c:
            if(player==1-side) {
                if(!direct) { if(attack>=defense) return 1; }
                else {
                    if(attack>=LIFE(side)) return 1;
                    if(attack>=0x5dc) return 1;
                    Ov002_CountMonstersWithFilters(1-side,1,1);
                    return 1;
                }
                if(Ov002_AiAtRiskOfLethalAttack(side)!=0) return 1;
            }
            return 0;
        case 0x19ec:
            if(Ov002_AiHasListableCards((struct F02291214_Self *)self,other)==0) return 0;
            if(player==1-side) {
                if(direct) {
                    if(attack>=LIFE(side)) return 1;
                    if(attack>=2000) return 1;
                }
            }
                /* fall through */
        case 0x1907:
            if(player==1-side) return Ov002_CountMonstersWithFilters(1-side,0,1)>1;
            return 0;
        case 0x13fe:
            if(player==1-side) { if(Card_IsFusion(ID(player,pos))!=0) return 1; }
            return 0;
        case 0x195f:
            if(Ov002_CountFaceUpMonstersWhere(side,Card_IsElementalHero)==0) return 0;
                /* fall through */
        case 0x12c4:
            if(player==1-side) {
                if(direct) return 1;
                if(attack>=defense) return 1;
                if(other!=0) { if(1-side==other->b0) return 1; }
            }
            return 0;
        case 0x1404:
            if(player==1-side) {
                if(attack>=LIFE(1-side)) return 1;
                if(direct) { if(attack>=LIFE(side)) return 1; }
                if(attack<Ov002_AiGetHighestEligibleAttack(1-side,pos,1)) return 0;
                if(attack>=1500) return 1;
                if(!direct) { if(attack>=defense) return 1; }
            }
            return 0;
        case 0x171e:
            if(player==1-side) {
                if(direct) return 1;
                if(attack>defense) { if(H(target,tpos,gOv002_Duel_BattlePosition)==0) return 1; }
            }
            return 0;
        case 0x1930: {
            int damage;
            if(player==1-side) {
                damage=attack-defense;
                if(!direct) { if(H(target,tpos,gOv002_Duel_BattlePosition)!=0) return 0; }
                if(damage>=LIFE(1-side)) return 1;
                if(damage>=LIFE(side)) return 1;
                if(damage>=1500) return 1;
            }
            return 0;
        }
        case 0x1380: case 0x176a:
            if(Ov002_AiRateLifeGain(side)==0) return 0;
                /* fall through */
        case 0x1103: case 0x1243: case 0x14b2: case 0x16a7:
            if(player==1-side) {
                if(direct) { if(attack>=LIFE(side)) return 1; }
                if(attack<Ov002_AiGetHighestEligibleAttack(1-side,pos,1)) return 0;
                return 1;
            }
            return 0;
        case 0x140e:
            if(player==1-side) return Ov002_GetSlotLevel(player,pos)>=4;
            return 0;
        case 0x1766:
            if(player==1-side) {
                if(LIFE(side)>3000) {
                    if(Ov002_AiGetHighestEligibleAttack(1-side,-1,0)<=3000) return 1;
                }
                return 0;
            }
            return 0;
        case 0x1538: case 0x1aa2:
            if(player==1-side) { if(direct) { if(attack>=LIFE(side)) return 1; } }
            return 0;
        case 0x137d:
            if(player==1-side) { if(direct) {
                if(Ov002_CountMonsters(self->b0)==0) {
                    if(LIFE(self->b0)<=attack) return 1;
                    Ov002_AiChooseOneListCard(side,self->f0,0);
                    if(Card_GetAttack(((struct Slot *)Ov002_GetChosenListCard())->id)>=attack) return 1;
                }
            } }
            return 0;
        case 0x12d2:
            if(Ov002_CountActiveCardsOf(1-side,0x1398,-1)!=0) return 0;
                /* fall through */
        case 0x1636: case 0x16a4: case 0x17b7:
            if(player==1-side) { if(direct) { if(Ov002_CountMonsters(self->b0)==0) return 1; } }
            return 0;
        case 0x1362:
            if(player==1-side && !direct) {
                int id=ID(target,tpos);
                if(Ov002_CountListableCards(side,self->f0,0)<2) return 0;
                if(Card_GetFlipKind(id)!=0) return H(target,tpos,gOv002_Duel_SlotActive);
                if(attack>=defense) {
                    if(defense>=1800) return 1;
                    if(Ov002_CountSlotMatches(side,0x12f3)!=0) {
                        for(unsigned i=0;i<gOv002_HandCounts[self->b0&1].value;i++) {
                            switch(gOv002_Duel[self->b0&1].hand[i].id) {
                            case 0x1386: case 0x1387: case 0x1388: case 0x13b5: case 0x154b: case 0x1905:
                                return 1;
                            }
                        }
                    }
                }
            }
            return 0;
        case 0x1231:
            if(player==1-side && !direct) { if(attack>=defense) { if(Ov002_CountMonstersWithFilters(side,1,0)!=0) return 1; } }
            return 0;
        case 0x1561: case 0x1852:
            if(player==1-side && !direct) {
                if(LIFE(self->b0)<=attack) return 0;
                if(attack<=defense) return 0;
                return Ov002_CountInHandAtOrAboveLevel(self->b0,5)!=0;
            }
            return 0;
        case 0x1669: {
            int max;
            int opponent=1-side;
            if(Ov002_CountMonstersWithFilters(opponent,1,1)<2) return 0;
            max=Ov002_AiGetBestMonsterStat(side,opponent,-1,1,0);
            return max<Ov002_AiGetHighestPositionStat(side);
        }
        case 0x1980:
            if(!direct && player==1-side) {
                if(Ov002_EffectFitsSlot(self,target,defense)==0) return 0;
                return attack>=1900;
            }
            break;
        case 0x17b3:
            if(player==1-side) {
                if(attack<defense) return 0;
                if(Ov002_CountMonstersWithFilters(1-side,1,1)>1) return 1;
            }
            break;
        case 0x19b5:
            if(!direct && player==1-side) {
                if(Ov002_GetSlotCardId(target,tpos)!=0x18f6) return 0;
                if(Ov002_CountListableCards(side,self->f0,0)!=0) {
                    if(attack<=2800) { if(attack>=defense) return 1; }
                    return 0;
                }
                return 0;
            }
            break;
        case 0x1a0e:
            if(player==1-side) {
                if((gOv002_Duel_PlayerFlags[(1-side)&1].value>>17&1)==0) return 0;
                if(Ov002_AiCompareBoards(side)<0) return 1;
            }
            break;
        case 0x14a6:
            if(player==1-side) { if(attack-500<=defense) return 1; }
            return 0;
        case 0x19b8:
            if(player==1-side && !direct) { if(attack>defense) return 1; }
            return 0;
        case 0x1b00:
            return Ov002_CountFittingSlotsOf(self,1-self->b0)>0;
        case 0x1b1e:
            if(player==1-side) {
                if(Ov002_GetSlotCardId(target,tpos)==0x194d && !direct) { if(attack>defense) return 1; }
            }
            return 0;
        }
    }
    return 0;
}


#include "tests.h"

int test_Ov002_AiTestAttackDeclarationReply(PcAiCard *card, PcAiCard *other)
{
    return Ov002_AiTestAttackDeclarationReply((void *)card, (void *)other);
}
