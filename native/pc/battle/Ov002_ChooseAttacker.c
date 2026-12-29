#include "ai.h"
extern int Ov002_AskYesNo(int);
extern int Ov002_AskForPhase(int);
extern int Ov002_SlotHasEffect(int,int,int);
extern int Ov002_GetSlotCardId(int,int);
extern int Ov002_CountActiveCardsOf(int,int,int);
extern int Ov002_HasAttackOption(int,int,int);
extern int Ov002_CanAttack(int,int,int);
extern int Ov002_CanAttackMonster(int,int,int,int,int);
extern void Ov002_QueueCommand(unsigned short,unsigned short,unsigned short,unsigned short);
extern void Ov002_QueueRemoveSlotEffect(int,int,int,int);
extern void Ov002_QueueSetSlotCounter(int,int,int);
extern void Ov002_StartLocalSelection(int);
extern int Ov002_CanFinishAttacking(int);
extern int Ov002_CanLeaveBattleForEndPhase(int);
extern int Ov002_FindLastTurnAttacker(int);
extern int Ov002_FindLastTurnDefender(int);
extern int Ov002_IsLastTurnBattle(void);
extern int Ov002_StartScreenCommand(int,int,int,int);
extern char gOv002_Battle[];
typedef struct { char pad[0xd2c]; int f_d2c,f_d30,f_d34,f_d38,f_d3c,f_d40,f_d44,f_d48,f_d4c,f_d50,f_d54,f_d58,f_d5c,f_d60,f_d64,f_d68,f_d6c,f_d70,f_d74,f_d78; } Control;
extern Control data_ov002_022d016c;
extern int gOv002_PlayerTypes[];
extern char gOv002_AiState[];
#define D(o) (*(int *)(gOv002_Battle+(o)))
#define S(o) (*(int *)(data_ov002_022d016c+(o)))
int Ov002_ChooseAttacker(int player) {
    int i,j,ok,a,b,other,flags;
    D(0)=player;
    switch(data_ov002_022d016c.f_d30) {
    case 0:
        D(8)=0; D(0x14)=0;
        Ov002_QueueCommand((unsigned short)((player ? 0x8000:0)|0x15),0,0,0);
        data_ov002_022d016c.f_d30++; return 0;
    case 1:
        if(Ov002_IsLastTurnBattle()) {
            a=Ov002_FindLastTurnAttacker(player);
            other=1-player;
            b=Ov002_FindLastTurnDefender(other);
            if(a>=0 && b>=0 && Ov002_CanAttack(player,a,1) && Ov002_CanAttackMonster(player,a,other,b,1)) {
                D(0x1c)=Ov002_FindLastTurnAttacker(player); D(0x10)=0; D(0xc)=0; return 1;
            }
            data_ov002_022d016c.f_d2c=12; data_ov002_022d016c.f_d30=0; data_ov002_022d016c.f_d34=0; return 0;
        }
        if(Ov002_CountActiveCardsOf(player,0x1a79,-1)) {
            for(i=0;i<=4;i++) {
                if(Ov002_GetSlotCardId(player,i)==0x1a79 && gOv002_Duel.players[player&1].slots[i].counter!=0) {
                    ok=0;
                    if(Ov002_CanAttack(player,i,1)) {
                        for(j=0;j<=4;j++) {
                            if(Ov002_CanAttackMonster(player,i,1-player,j,1)) {ok=1;break;}
                        }
                    }
                    if(ok==0) {Ov002_QueueSetSlotCounter(player,i,0);return 0;}
                }
            }
        }
        if(gOv002_PlayerTypes[player]==1) {
            a=Ov002_AiChooseAttacker(player,Ov002_CanFinishAttacking(player)==0);
            if(Ov002_AiTryBattleCards(player,a)) {data_ov002_022d016c.f_d54=1;return 0;}
            if(a) {D(0x1c)=*(int *)(gOv002_AiState+0x200); D(0x10)=0;D(0xc)=0;D(0x18)=0;return 1;}
            data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=0;return 0;
        }
        for(i=0;i<=4;i++) {
            if(Ov002_HasAttackOption(player,i,1)) {Ov002_StartScreenCommand(7,player,i,0);break;}
        }
        Ov002_StartLocalSelection(3);data_ov002_022d016c.f_d30++;return 0;
    case 2:
        if(data_ov002_022d016c.f_d50) {
            if(data_ov002_022d016c.f_d64==0) {
                D(0x1c)=data_ov002_022d016c.f_d74+data_ov002_022d016c.f_d78;D(0x10)=0;D(0xc)=0;D(0x18)=0;
                Ov002_StartScreenCommand(11,D(0x1c),1-player,-1);return 1;
            }
            data_ov002_022d016c.f_d54=1;data_ov002_022d016c.f_d30--;
        } else {
            if(Ov002_CanFinishAttacking(player)) {
                if(Ov002_SlotHasEffect(player,11,0x11ed)) {Ov002_AskYesNo(0xdd);data_ov002_022d016c.f_d30++;return 0;}
                switch(data_ov002_022d016c.f_d64-13) {
                case 4:data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=0;return 0;
                case 5:
                    if(Ov002_CanLeaveBattleForEndPhase(player)) {data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=1;return 0;}
                    break;
                }
            }
            data_ov002_022d016c.f_d30++;data_ov002_022d016c.f_d44=0;return 0;
        }
        return 0;
    case 3:
        if(data_ov002_022d016c.f_d44) {data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=0;return 0;}
        flags=8;
        if(Ov002_CanFinishAttacking(player)) {flags|=16;if(Ov002_CanLeaveBattleForEndPhase(player)) flags|=32;}
        Ov002_AskForPhase(flags);data_ov002_022d016c.f_d30++;return 0;
    case 4:
        switch(data_ov002_022d016c.f_d44) {
        case 4:data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=0;Ov002_QueueRemoveSlotEffect(player,11,0x11ed,1);return 0;
        case 5:data_ov002_022d016c.f_d2c=12;data_ov002_022d016c.f_d30=0;data_ov002_022d016c.f_d34=1;return 0;
        default:data_ov002_022d016c.f_d30=1;return 0;
        }
    }
    return 0;
}
