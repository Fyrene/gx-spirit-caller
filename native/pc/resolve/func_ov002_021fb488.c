typedef unsigned int u32;
typedef signed int s32;
struct Self {
    unsigned short f0;
    unsigned short bit : 1;
    unsigned short pad : 15;
    unsigned short pad4 : 6;
    unsigned short id : 9;
    unsigned short pad5 : 1;
};
struct State { char pad[0x5b4]; int step; };
#include "request/request.h"
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern s32 Ov002_FindInHand(u32 a, u32 b);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);

int Ov002_StartSendSelfAndChosenHandCard(struct Self *self) {
    int index;
    switch (gOv002_Chain.step) {
    case 0:
        index = Ov002_FindInHand(self->bit, self->id);
        if (index >= 0)
            Ov002_SendHandCardAsCost(self->bit, index);
        gOv002_Chain.step++;
        return 0;
    case 1:
        Ov002_ShowPrompt(self->bit, 0x3a);
        if (gOv002_PlayerTypes[self->bit] == 1)
            Ov002_AiPickTarget(self->bit, 2, Ov002_GetOwnListableHandAction);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
        gOv002_Chain.step++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_SendHandCardAsCost(gOv002_Duel.selectedPlayer, gOv002_Duel.selectedIndex);
            return 1;
        }
        gOv002_Chain.step--;
        return 0;
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartSendSelfAndChosenHandCard)
