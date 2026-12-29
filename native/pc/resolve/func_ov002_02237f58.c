#include "game/ov002_duel.h"

struct node; struct Node; struct S021ff3bc; struct Ov002Self;
struct Self { u16 id; u16 side:1; u16 rest:15; u16 pad[4]; u16 choice; };
struct State { char pad[0x5a8]; int phase; int saved; };
struct Row { unsigned id:13; unsigned side:1; unsigned rest:18; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern int Ov002_EffectStillFitsSlot(void *, int, int);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int Ov002_CanDestroyOtherFaceUpSpellTrap(void *, int, int);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(struct S021ff3bc *,int);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int,int);
extern int Ov002_GetEffectOptionMessage(int,int);
extern int Ov002_AskFromFourOptions(int,int,int,int,int,int);
extern void Ov002_RequestShowSelection(int,int,int);
extern int Ov002_TryAddSlotEffect(struct Ov002Self *,int,int,u16,u16,u16);
extern void Ov002_ShowPrompt(int,int);
#include "links/slot_selection.h"
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlot(void *, int, int);
extern int Ov002_FindFreeMonsterZone(int);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
int Ov002_ResolveMarkTargetDestroyOrSummon(struct Self *p, int q) {
    int pair;
    int x,y;
    int flags;
    int a,b,c;

    pair=Ov002_GetTargetSlot((struct node *)p,0);
    x=(u8)pair;
    y=(u8)((u16)pair>>8);
    switch (gOv002_Chain.phase) {
    case 0x80:
        if (Ov002_IsTargetStillThere((struct Node *)p,0,0)==0) return 0;
        if (Ov002_EffectStillFitsSlot(p,x,y)==0) return 0;
        flags=1;
        if(Ov002_CountSlotsWhere(p,Ov002_CanDestroyOtherFaceUpSpellTrap)!=0) flags|=2;
        if(Ov002_CanActivateSpecialSummonWithFreeZone((struct S021ff3bc *)p,q)!=0) {
            if(Ov002_IsSummonTypeAndAttributeAllowed(p->side,0x19ed)!=0) flags|=4;
        }
        if(gOv002_PlayerTypes[p->side]==1) {
            if(flags&4) gOv002_Duel.dialogResult=2;
            else if(flags&2) gOv002_Duel.dialogResult=1;
            else gOv002_Duel.dialogResult=0;
        } else {
            a=Ov002_GetEffectOptionMessage(p->id,0);
            b=Ov002_GetEffectOptionMessage(p->id,1);
            c=Ov002_GetEffectOptionMessage(p->id,2);
            Ov002_AskFromFourOptions(0x103,a,b,c,0,flags);
        }
        return 0x7f;
    case 0x7f:
        p->choice=gOv002_Duel.dialogResult+1;
        Ov002_RequestShowSelection(1-p->side,p->id,gOv002_Duel.dialogResult);
        return 0x7e;
    }
    switch(p->choice) {
    case 1:
        Ov002_TryAddSlotEffect((struct Ov002Self *)p,x,y,p->id,3,0);
        return 0;
    case 2:
        switch(gOv002_Chain.phase) {
        case 0x7e:
            Ov002_ShowPrompt(p->side,0x8e);
            Ov002_StartSlotSelection(p->side,p->id,Ov002_CanDestroyOtherFaceUpSpellTrap);
            return 0x7d;
        case 0x7d:
            if(Ov002_IsTargetPicked()==0) return 0x7e;
            Ov002_DestroySlot(p,gOv002_Duel.selectedPlayer,
                              gOv002_Duel.selectedArea+gOv002_Duel.selectedIndex);
            return 0;
        }
        return 0;
    case 3:
        switch(gOv002_Chain.phase) {
        case 0x7e: { struct Row row = {0};
            row.id=0x19ed;
            row.side=p->side;
            gOv002_Chain.saved=Ov002_FindFreeMonsterZone(p->side);
            Ov002_StartSpecialSummonAskPosition(p->side,&row,1,(p->id<<16)|1);
            return 0x7d;
        } case 0x7d: Ov002_QueueAddSlotEffect(x,y,(u16)((u8)p->side|((u8)gOv002_Chain.saved<<8)),6,0);
        }
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveMarkTargetDestroyOrSummon)
