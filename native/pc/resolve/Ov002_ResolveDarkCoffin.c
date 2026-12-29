typedef unsigned short u16;
typedef unsigned int u32;
typedef struct {
    u16 value;
    u16 player : 1;
    u16 rest : 15;
} Arg;
extern u32 gOv002_Chain[];
extern char gOv002_HandCounts[];
extern u16 gOv002_DuelRequestAndReply[];
extern int Ov002_CountMonsters(int arg0);
extern void Ov002_RequestCardPrompt(int arg0, int arg1);
extern int Ov002_GetEffectOptionMessage(int, int);
#include "dialog_text.h"
extern void pc_request_name(int, const char *);
extern void Ov002_RequestRandomDiscard(int arg0, int arg1, int arg2);
extern void Ov002_RequestChooseEffectTarget(int arg0, int arg1, int arg2);
extern int Ov002_DestroySlot(void *, int, int);

int Ov002_ResolveDarkCoffin(Arg *p) {
    switch (*(u32 *)((char *)gOv002_Chain + 0x5a8)) {
    case 0x80:
        if (*(int *)(gOv002_HandCounts + ((1 - p->player) & 1) * 0x868) != 0 || Ov002_CountMonsters(1 - p->player) != 0) {
            Ov002_RequestCardPrompt(1 - p->player, p->value);
            return 0x7f;
        }
        return 0;
    case 0x7f:
        pc_request_name(p->player, DialogText_Get(Ov002_GetEffectOptionMessage(p->value, *(u16 *)((char *)gOv002_DuelRequestAndReply + 0xb0))));
        return 0x7e;
    case 0x7e:
        switch (*(u16 *)((char *)gOv002_DuelRequestAndReply + 0xb0)) {
        case 0:
            Ov002_RequestRandomDiscard(1 - p->player, 1, 1);
            return 0;
        case 1:
            Ov002_RequestChooseEffectTarget(1 - p->player, p->value, 0);
            break;
        }
        return 0x7d;
    case 0x7d: {
        int n = *(u16 *)((char *)gOv002_DuelRequestAndReply + 0xb0);
        Ov002_DestroySlot(p, n & 0xff, (n >> 8) & 0xff);
        return 0;
    }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDarkCoffin)
