typedef unsigned short u16;
typedef unsigned char u8;
typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 value; u16 count; } Self;
typedef struct { unsigned int id:13; unsigned int flag:1; unsigned int rest:8; unsigned int count:8; unsigned int top:2; } Entry;
extern struct { char pad[0x5a8]; int state; } gOv002_Chain;
extern struct { char pad[0xd70]; int a; int b; int c; } data_ov002_022d016c;
extern char *Card_GetName(int);
#include "prompt_text.h"
#include "dialog_text.h"
extern void pc_request_text(int, const char *);
#include "links/slot_selection.h"
extern void Ov002_ShowPrompt(int, int);
extern void Ov002_OpenCardList(int,int,int,int);
extern int *Ov002_GetChosenListCard(void);
extern int Ov002_FindFreeSpellZone(int self);
extern void Ov002_QueueEquipLink(int a, int b, int c);
extern void Ov002_QueueMoveCopyToSlot(int,int,int,int,int,int,int);
extern void Ov002_QueueShowTargetCopy(int,int,int);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_EffectStillFitsSlot(void *, int, int);
extern int Ov002_CanActivateEffect(void *p,void *q);
extern int Ov002_IsTargetPicked(void);
int Ov002_ResolveEquipListChoiceToSelectedSlot(Self *self, void *q) {
    char text[256];
    Entry *entry;
    int a, total, slot, result;
    switch(gOv002_Chain.state) {
    case 0x80:
        result = Ov002_CanActivateEffect(self,q);
        if (result == 0) return 0;
        Ov002_BeginEventGroup();
        return 0x7f;
    case 0x7f:
        if (Ov002_CanActivateEffect(self,q) == 0) return 0x64;
        Ov002_ShowPrompt(self->side,0x139);
        return 0x7e;
    case 0x7e:
        Ov002_OpenCardList(self->side,6,self->id,0);
        return 0x7d;
    case 0x7d:
        self->value = ((Entry *)Ov002_GetChosenListCard())->id;
        entry = (Entry *)Ov002_GetChosenListCard();
        self->count = ((Entry *)Ov002_GetChosenListCard())->count * 2 + entry->flag;
        Ov002_QueueShowTargetCopy(self->side,14,self->count);
        return 0x7c;
    case 0x7c:
        pc_expand_text(text, DialogText_Get(0x45), "%s", Card_GetName(self->value));
        pc_request_text(self->side, text);
        Ov002_StartSlotSelection(self->side, self->id, Ov002_EffectStillFitsSlot);
        return 0x7b;
    case 0x7b:
        if (Ov002_IsTargetPicked() == 0) return 0x7c;
        total = data_ov002_022d016c.b + data_ov002_022d016c.c;
        a = data_ov002_022d016c.a;
        slot = Ov002_FindFreeSpellZone(self->side);
        Ov002_QueueMoveCopyToSlot(self->side,14,self->count,self->side,slot,1,0);
        result = (u8)self->side | ((u8)slot << 8);
        Ov002_QueueEquipLink(self->side, (u16)result, (u16)((u8)a | ((u8)total << 8)));
        return 0x7f;
    case 0x64:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}



#include "adapter.h"

GX_RECORDS(Ov002_ResolveEquipListChoiceToSelectedSlot, 0)
