#include "game/ov002_duel.h"

struct Hdr {
    u16 w0;
    u16 b0 : 1;
    u16 mid : 15;
    u16 p0 : 2;
    u16 b2 : 1;
    u16 rest : 13;
};

extern s32 gOv002_PlayerTypes[];
extern s32 gOv002_Chain[];

extern int Ov002_AskYesNo(s32 a);
extern void Ov002_QueueMoveCopyHandToDeck(s32 a, s32 b, s32 c);
extern int pc_request_reference(int (*)(int, int, int));
extern int Ov002_GetOwnHandAction(int, int, int);
extern void Ov002_StartKind7LocalSelection(int);
extern s32 Ov002_IsTargetPicked(void);

s32 Ov002_ResolveReturnHandChoicesToDeck(struct Hdr *arg)
{
    if (arg->b2) {
        return 0;
    }
    if (gOv002_PlayerTypes[arg->b0] == 1) {
        return 0;
    }
    switch (gOv002_Chain[0x5a8 / 4]) {
    case 0x80:
        if (gOv002_Duel.players[arg->b0 & 1].handCount == 0) {
            return 0;
        }
        Ov002_AskYesNo(0x1e);
        return 0x7f;
    case 0x7f:
        if (gOv002_Duel.dialogResult == 0) {
            return 0;
        }
        Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnHandAction));
        return 0x7e;
    case 0x7e:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_QueueMoveCopyHandToDeck(arg->b0, gOv002_Duel.selectedIndex, 0);
        }
        return 0x80;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveReturnHandChoicesToDeck)
