#include "game/ov002_duel.h"

typedef struct Card {
    u16 id;
    u16 side:1; u16 unused2:13; u16 flipped:1; u16 unused3:1;
    u16 unused4:5; u16 active:1; u16 unused5:10;
    u16 pad[9]; u16 effect; u16 owner:1; u16 unused6:15;
} Card;
struct Self { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 choice; };
struct State { char pad[0x5a8]; int state; int slot; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];

extern unsigned int Card_GetType(int id);
extern int Card_IsMonster(int x);
extern int Ov002_AskFromFourOptions(int,int,int,int,int,int);
extern int Ov002_DealEffectDamage(Card *card,int side,int amount);
extern void Ov002_QueueShowHandCard(int arg0,int arg1);
extern int Ov002_RunCanActivateTest(void *, void *);
extern void Ov002_RequestRandomHandChoice(int arg0,int arg1);
extern void Ov002_RequestShowSelection(int arg0,int arg1,int arg2);
extern int Ov002_AiGuessHandCardKind(int player,int slot);
int Ov002_ResolveOminousFortunetelling(struct Self *self, void *arg1) {
    int result;
    int id;
    Ov002CardWord *entry;
    switch(gOv002_Chain.state) {
    case 0x80:
        if(Ov002_RunCanActivateTest(self,arg1)==0) return 0;
        Ov002_RequestRandomHandChoice(1-self->side,0);
        return 0x7f;
    case 0x7f:
        gOv002_Chain.slot=gOv002_Duel.replyValues[0];
        if(gOv002_PlayerTypes[self->side]==1) {
            gOv002_Duel.dialogResult=Ov002_AiGuessHandCardKind(1-self->side,gOv002_Duel.replyValues[0]);
        } else {
            Ov002_AskFromFourOptions(0x104,0x1b8,0x1b9,0x1ba,0,15);
        }
        return 0x7e;
    case 0x7e:
        self->choice=gOv002_Duel.dialogResult;
        Ov002_RequestShowSelection(1-self->side,self->id,gOv002_Duel.dialogResult);
        return 0x7d;
    case 0x7d:
        entry=&gOv002_Duel.players[(1-self->side)&1].hand[gOv002_Chain.slot];
        Ov002_QueueShowHandCard(1-self->side,entry->index*2+entry->player);
        id=gOv002_Duel.players[(1-self->side)&1].hand[gOv002_Chain.slot].id;
        result=0;
        switch(self->choice) {
        case 0: result=Card_IsMonster(id); break;
        case 1: result=Card_GetType(id)==0x16; break;
        case 2: result=Card_GetType(id)==0x17; break;
        }
        if(result) Ov002_DealEffectDamage((Card *)self,1-self->side,0x2bc);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveOminousFortunetelling, 0)
