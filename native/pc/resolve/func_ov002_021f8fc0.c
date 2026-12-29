typedef unsigned short u16;
typedef unsigned int u32;
struct F021f4a4c_F2 { u16 bit0:1; u16 fld5:5; u16 rest:10; };
struct F021f4a4c_Self { u16 pad0; struct F021f4a4c_F2 f2; };
struct Obj { u16 id; u16 side:1; u16 pad:5; u16 tag:6; u16 top:4; u16 other[4]; u16 result; };
struct State { char pad[0x5b4]; int step; };
#include "request/request.h"
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_GetHandCardLevel(int, int);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_StartMarkOncePerTurn(struct F021f4a4c_Self *self, int unused1);
int Ov002_StartChooseAndDiscardHandCard(struct Obj *self, int arg) {
    switch (gOv002_Chain.step) {
    case 0:
        if (self->tag == 0x23) {
            gOv002_Chain.step = 2;
            return 0;
        }
        Ov002_ShowPrompt(self->side, 0x29);
        if (gOv002_PlayerTypes[self->side] == 1)
            Ov002_AiPickTarget(self->side, 2, Ov002_GetOwnListableHandAction);
        else
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_GetOwnListableHandAction));
        gOv002_Chain.step++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            int side = gOv002_Duel.selectedPlayer;
            int index = gOv002_Duel.selectedIndex;
            Ov002_DiscardHandCardAsCost(side, index);
            if (self->id != 0x1895) {
                if (self->id == 0x18cb) {
                    Ov002CardWord *card = &gOv002_Duel.players[side & 1].hand[index];
                    self->result = Ov002_GetHandCardLevel(side, card->index * 2 + card->player);
                }
            } else {
                self->result = Card_GetLevel(gOv002_Duel.players[side & 1].hand[index].id);
            }
            gOv002_Chain.step++;
            return 0;
        }
        gOv002_Chain.step--;
        return 0;
    case 2:
        if (self->id == 0x1727 || self->id == 0x1895)
            Ov002_StartMarkOncePerTurn((struct F021f4a4c_Self *)self, arg);
        return 1;
    default:
        return 0;
    }
}





#include "adapter.h"
GX_CONTEXT_FLAG(Ov002_StartChooseAndDiscardHandCard)
