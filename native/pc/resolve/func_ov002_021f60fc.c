#include "game/ov002_duel.h"

struct Bits { u16 side:1; u16 pad:11; u16 mode:2; u16 other:1; u16 top:1; };
struct Self { u16 id; struct Bits bits; u16 pad[4]; u16 result; };
struct Func021f4a00Self;
struct F021f4a4c_Self;
extern int Ov002_StartDiscardCost(struct Func021f4a00Self *self, int unused1);
extern int Ov002_StartMarkOncePerTurn(struct F021f4a4c_Self *self, int unused1);
extern int Ov002_RunCanActivateTest(void *arg0, void *arg1);
extern int Ov002_AiAnswerEffectPrompt(struct Self *self);
extern int Ov002_AskYesNo(int x);
extern void Ov002_QueueLoseLifePointsAsCost(int arg0, int arg1);
struct State { char pad[0x5b4]; int phase; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
int Ov002_StartOfferEffectAndApplyCost(struct Self *self, void *arg) {
    switch (gOv002_Chain.phase) {
    case 0:
        if (self->bits.mode == 0) {
            if (Ov002_RunCanActivateTest(self, arg) == 2) {
                if (self->id == 0x1517 && arg == 0) {
                    gOv002_Duel.dialogResult = 1;
                } else if (gOv002_PlayerTypes[self->bits.side] == 1) {
                    gOv002_Duel.dialogResult = Ov002_AiAnswerEffectPrompt(self);
                } else if (self->id == 0x1a1a) {
                    Ov002_AskYesNo(0x2f);
                } else {
                    Ov002_AskYesNo(0x10e);
                }
                gOv002_Chain.phase++;
                return 0;
            } else {
                gOv002_Duel.dialogResult = 0;
            }
        } else {
            gOv002_Duel.dialogResult = 1;
        }
        gOv002_Chain.phase++;
        return 0;
    case 1:
        self->result = gOv002_Duel.dialogResult;
        if (gOv002_Duel.dialogResult == 0) return 1;
        switch (self->id) {
        case 0x12f3:
        case 0x14c2:
            Ov002_QueueLoseLifePointsAsCost(self->bits.side ^ self->bits.other, 500);
            break;
        case 0x1517:
            Ov002_QueueLoseLifePointsAsCost(self->bits.side ^ self->bits.other, 800);
            break;
        case 0x14de:
            return Ov002_StartDiscardCost((struct Func021f4a00Self *)self, arg != 0);
        case 0x1624:
            return Ov002_StartMarkOncePerTurn((struct F021f4a4c_Self *)self, arg != 0);
        }
        return 1;
    }
    return 1;
}

#include "adapter.h"
GX_RECORDS(Ov002_StartOfferEffectAndApplyCost, 0)
