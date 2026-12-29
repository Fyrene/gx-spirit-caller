typedef unsigned short u16;
typedef unsigned char u8;
struct node;
struct Node;
struct Obj { u16 id; u16 side:1; u16 rest:15; u16 a:2; u16 skip:1; u16 b:13; };
extern char gOv002_Chain[];
extern char data_ov002_022d016c[];
extern char gOv002_DuelRequestAndReply[];
extern int gOv002_Battle[];
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_CanActivateOnOpposingAttack(void *arg0, int arg1);
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern void Ov002_QueueAddSlotEffect(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void Ov002_RequestChangeControl(int unused0, int unused1);
extern int Ov002_CanAttack(int a0, int a1, int a2);
extern void Ov002_QueueCommand(u16 a0, u16 a1, u16 a2, u16 a3);
extern void Ov002_RequestDamageStep(unsigned int arg);
int Ov002_ResolveMagicalArmShield(struct Obj *p, int arg1) {
    int x, y;
    int pair = Ov002_GetTargetSlot((struct node *)p, 0);
    x = (u8)pair;
    y = (u8)((u16)pair >> 8);
    if (p->skip) return 0;
    switch (*(int *)(gOv002_Chain + 0x5a8)) {
    case 0x80:
        if (Ov002_CanActivateOnOpposingAttack(p, arg1) == 0) return 0;
        if (*(unsigned int *)(data_ov002_022d016c + 0xd0) & 1) return 0;
        if (!((*(unsigned int *)(data_ov002_022d016c + 0xd0) >> 1) & 1)) return 0;
        if (Ov002_IsTargetStillThere((struct Node *)p, 0, 0) == 0) return 0;
        if (Ov002_EffectStillFitsSlot(p, x, y) == 0) return 0;
        Ov002_QueueAddSlotEffect(x, y, p->id, 1, p->side);
        Ov002_RequestChangeControl(x, y);
        return 0x7f;
    case 0x7f:
        if (*(u16 *)(gOv002_DuelRequestAndReply + 0xb0) == 0xffff) return 0;
        if (Ov002_CanAttack(gOv002_Battle[0], gOv002_Battle[7], 0) == 0) return 0;
        Ov002_QueueCommand((u16)((1 - p->side ? 0x8000 : 0) | 0x19), (u16)gOv002_Battle[7], *(u16 *)(gOv002_DuelRequestAndReply + 0xb0), p->side);
        return 0x7e;
    case 0x7e:
        Ov002_RequestDamageStep(1);
        return 0;
    }
    return 0;
}



#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveMagicalArmShield)
