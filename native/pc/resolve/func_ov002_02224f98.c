typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct { u16 value; u16 player:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; u16 pad[2]; u16 index; u16 count; } Self;
typedef struct { u16 w0; u16 bit0:1; u16 pad1:13; u16 bit14:1; u16 pad15:1; } S021ff3bc;
struct node { char pad[8]; u16 arr8[5]; u16 f18; };
struct Node;
extern char gOv002_Chain[];
extern char data_ov002_022d016c[];
extern int Card_IsMonster(int x);
extern int Card_IsToken(int unused0);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_OpenCardList(int player, int phase, int card, int arg);
extern u32 *Ov002_GetListCardByOrder(int id);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern void Ov002_QueueDeckShuffle(int arg0);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern int Ov002_CanActivateSpecialSummonWithFreeZone(S021ff3bc *p, int unused1);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_ListCards(int ctx, int card_id, int arg2);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern void Ov002_RequestShowOtherDeck(int arg0);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);
#define MIN(a,b) ((a)<(b)?(a):(b))
#define MIN2(a,b) ((a)>(b)?(b):(a))
int Ov002_ResolveSummonMatchingDeckCopies(Self *p, int unused) {
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        if (Ov002_CanActivateSpecialSummonWithFreeZone((S021ff3bc *)p, unused) == 0) return 0;
        if (Ov002_IsTargetStillThere((struct Node *)p, 0, 0) != 0) {
            int a, b;
            int card;
            int n;
            int packed = Ov002_GetTargetSlot((struct node *)p, 0);
            a = (u8)packed;
            b = (u8)((u16)packed >> 8);
            if (Ov002_EffectStillFitsSlot(p, a, b) != 0) {
                card = Ov002_GetSlotCardId(a,b);
                *(int *)(gOv002_Chain + 0x5ac) = card;
                if (Card_IsToken(card) != 0) return 0;
                if (Card_IsMonster(card) == 0) return 0;
                p->count = Ov002_ListCards(p->player,p->value,card);
                n = p->count;
                if (n == 0) {
                    Ov002_ShowPrompt(p->player,13);
                    return 0x6e;
                }
                if (n >= Ov002_CountFreeMonsterZones(p->player)) n = Ov002_CountFreeMonsterZones(p->player);
                p->count = n;
                Ov002_ShowPrompt(p->player,0x11d);
                return 0x7e;
            }
        }
        return 0;
    case 0x7e:
        switch (p->value) {
        case 0x157a:
            Ov002_OpenCardList(p->player,MIN(MIN2(p->count,2),32)+0x27,p->value,*(int *)(gOv002_Chain+0x5ac));
            break;
        case 0x1978:
            Ov002_OpenCardList(p->player,MIN(p->count,32)+6,p->value,*(int *)(gOv002_Chain+0x5ac));
            break;
        }
        return 0x7d;
    case 0x7d: {
        int n;
        p->index = 0;
        n = *(int *)(data_ov002_022d016c+0xd44);
        p->count = n;
        Ov002_BeginEventGroup();
        return 0x7c;
    }
    case 0x7c:
        if (p->index < p->count) {
            u32 *entry = Ov002_GetListCardByOrder(p->index+1);
            Ov002_StartSpecialSummonAskPosition(p->player,entry,1,p->value << 16);
            p->index++;
            return 0x7c;
        }
        Ov002_EndEventGroup();
        return 0x64;
    case 0x6e:
        Ov002_RequestShowOtherDeck(1-p->player);
        return 0x64;
    case 0x64:
        Ov002_QueueDeckShuffle(p->player);
        return 0;
    }
    return 0;
}




#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveSummonMatchingDeckCopies)
