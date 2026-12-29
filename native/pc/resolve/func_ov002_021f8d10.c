typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 pad0;
    u16 bit : 1;
} Arg;

extern struct { char pad[0x5b4]; int state; } gOv002_Chain;
extern int gOv002_PlayerTypes[];
#include "request/request.h"

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_SendHandCardAsCost(int a, int b);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_StartKind7LocalSelection(int reference);
extern int Ov002_IsTargetPicked(void);

int Ov002_StartChooseAndSendHandCard(Arg *arg)
{
    switch (gOv002_Chain.state) {
    case 0: {
        Ov002_ShowPrompt(arg->bit, 0x3a);
        if (gOv002_PlayerTypes[arg->bit] == 1) {
            Ov002_AiPickTarget(arg->bit, 2, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
        }
        gOv002_Chain.state++;
        return 0;
    }
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_SendHandCardAsCost(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedIndex);
            return 1;
        }
        gOv002_Chain.state--;
        return 0;
    default:
        return 0;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartChooseAndSendHandCard)
