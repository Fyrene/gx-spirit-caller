#include "../menu/reply_value.h"
#include "target.h"
extern int Ov002_CanAttack(int,int,int);
extern void Ov002_QueueCommand(unsigned short,unsigned short,unsigned short,unsigned short);
extern void Ov002_SaveAttackChoices(void *);
extern int Ov002_GetSlotCardId(int,int);
extern void Ov002_QueueLoseLifePointsAsCost(int,int);
extern void Ov002_QueueLoseLifePointsKindThree(int,int);
extern void Ov002_ShowPrompt(int,int);
extern int Ov002_AskForCoinChoice(int);
extern void Ov002_TributeOwnSlot(int,int);
extern void Ov002_StartKind7LocalSelection(int);
#include "../pick/target.h"
extern int Ov002_FilterAttackTribute(int,int,int);
extern int Ov002_RecheckAttackChoices(void);
extern void Ov002_RequestCoinToss(int,int,int,int);
typedef struct { char pad[0xd2c]; int fd2c; unsigned int fd30; char rest[0x48]; } Control; extern Control data_ov002_022d016c; extern unsigned char gOv002_Battle[], gOv002_AttackSnapshot[];
extern unsigned char gOv002_Duel_SlotFlags[],gOv002_Duel_SlotActive[];
extern int gOv002_PlayerTypes[];
#define S(o) (*(int *)((unsigned char *)&data_ov002_022d016c+(o)))
#define D(o) (*(int *)(gOv002_Battle+(o)))
int Ov002_PayMonsterAttackCost(int a) {
    switch ((unsigned int)data_ov002_022d016c.fd30) {
    case 0:
        if (D(0xc) != 0) return 1;
        if (Ov002_CanAttack(a,D(0x1c),1) == 0) {
            Ov002_QueueCommand((unsigned short)((a != 0 ? 0x8000 : 0) | 0x1b),(unsigned short)D(0x1c),1,0);
            S(0xd2c)=1;
            return 0;
        }
        Ov002_SaveAttackChoices(gOv002_AttackSnapshot);
        D(0xc)=1;
        {
            unsigned int v, hp;
            int row,idx;
            row=(a&1)*0x868;
            idx=D(0x1c)*20;
            v=*(unsigned int *)(gOv002_Duel_SlotFlags+row+idx);
            hp=*(unsigned short *)(gOv002_Duel_SlotActive+row+idx); if ((hp & ~((v>>6)&1) & ~(((v>>1)|(v>>2))&1)) != 0) {
                switch (Ov002_GetSlotCardId(a,D(0x1c))) {
                case 0x127d: case 0x127e: case 0x127f: case 0x12a5:
                    Ov002_QueueLoseLifePointsAsCost(a,500); return 1;
                case 0x11cd: case 0x18a4:
                    Ov002_QueueLoseLifePointsAsCost(a,1000); return 1;
                case 0x128f: case 0x12a0:
                    data_ov002_022d016c.fd30=100; return 0;
                case 0x1115:
                    if(gOv002_PlayerTypes[a]==1) S(0xd44)=0;
                    else Ov002_AskForCoinChoice(0x38);
                    data_ov002_022d016c.fd30=200; return 0;
                }
            }
        }
        return 1;
    case 100:
        Ov002_ShowPrompt(a,0xe0);
        if(gOv002_PlayerTypes[a]==1) Ov002_AiPickTarget(a,1,Ov002_FilterAttackTribute);
        else Ov002_StartKind7LocalSelection(PC_ATTACK_TRIBUTE);
        data_ov002_022d016c.fd30++; return 0;
    case 101:
        if(S(0xd50)!=0 && S(0xd64)==11) {
            Ov002_TributeOwnSlot(S(0xd70),S(0xd74)+S(0xd78));
            data_ov002_022d016c.fd30++; return 0;
        }
        data_ov002_022d016c.fd30--; return 0;
    case 102:
        return Ov002_RecheckAttackChoices()==0;
    case 200:
        Ov002_RequestCoinToss(a,D(0x1c),1,S(0xd44));
        data_ov002_022d016c.fd30++; return 0;
    case 201:
        if(Ov002_GetSecondReplyValue()==0)
            Ov002_QueueLoseLifePointsKindThree(a,gOv002_Duel.players[a&1].lifePoints>>1);
        return 1;
    }
    return 1;
}
