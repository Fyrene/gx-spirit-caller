#include "game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_StartOptionalActivation(struct Obj *, void *);
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
#include "request/request.h"
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int arg0, int arg1);
extern void Ov002_QueueMoveCopyHandToDeck(int,int,int);
int Ov002_StartOptionalShowHandCardAndReturn(struct Obj *self, void *arg) {
    switch (gOv002_Chain.step) {
    default: {
        int result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) return result;
        gOv002_Chain.step = 10;
        return 0;
    }
    case 10:
        Ov002_ShowPrompt(self->side, 0x4c);
        if (gOv002_PlayerTypes[self->side] == 1)
            Ov002_AiPickTarget(self->side, 2, Ov002_GetOwnListableHandAction);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
        gOv002_Chain.step++;
        return 0;
    case 11:
        if (Ov002_IsTargetPicked() != 0) {
            int side = gOv002_Duel.selectedPlayer;
            int index = gOv002_Duel.selectedIndex;
            Ov002Player *player = &gOv002_Duel.players[side & 1];
            Ov002CardWord *card = &player->hand[index];
            Ov002_QueueShowHandCard(side, card->index * 2 + card->player);
            Ov002_QueueMoveCopyHandToDeck(side, index, 0);
            return 1;
        }
        gOv002_Chain.step--;
        return 0;
    }
}

#include "adapter.h"
GX_RECORDS(Ov002_StartOptionalShowHandCardAndReturn, 0)
