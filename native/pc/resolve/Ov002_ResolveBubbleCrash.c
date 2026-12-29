#include "list_owner.h"
#include "effects/effects.h"
#include "links/trigger_actions.h"
#include "request/request.h"
#include "duel_commands.h"

extern int Ov002_CountFieldCardsIncludingBattle(int player);
extern int Ov002_FindInHand(unsigned player, unsigned copy);

int Ov002_ResolveBubbleCrash(PcTrigger *self) {
    int state = gOv002_Chain.result;
    int player = gOv002_Chain.target;

    switch (state) {
    case 0x80:
        gOv002_Chain.target = gOv002_Duel.turnPlayer;
        Ov002_BeginEventGroup();
        return 0x7f;

    case 0x7f: {
        unsigned int row = gOv002_Duel.players[player & 1].handCount;
        unsigned int total = row + Ov002_CountFieldCardsIncludingBattle(player);
        if (total <= 5) return 0x78;
        if (row == 0) {
            if (Ov002_CountSlotsWhere(self, fit_func_ov002_021f2ca8) == 0) return 0x78;
        }
        Ov002_RequestCardPrompt(player, self->id);
        return 0x7e;
    }

    case 0x7e: {
        unsigned int row = gOv002_Duel.players[player & 1].handCount;
        unsigned int total = row + Ov002_CountFieldCardsIncludingBattle(player);
        if (total <= 5) return 0x78;
        if (row == 0) {
            if (Ov002_CountSlotsWhere(self, fit_func_ov002_021f2ca8) == 0) return 0x78;
        }
        Ov002_RequestChooseEffectTarget(player, self->id, self->side | (self->slot << 8));
        return 0x7d;
    }

    case 0x7d: {
        int val = Ov002_FindInHand(player, gOv002_Duel.replyValues[1]);
        if (val >= 0) {
            Ov002CardWord *row = gOv002_Duel.players[player & 1].hand;
            Ov002_SendHandCardToGrave(player, row + val, 0);
        } else {
            int byte = (gOv002_Duel.replyValues[0] >> 8) & 0xff;
            Ov002_SendSlotToGrave(self, player, byte);
        }
        return 0x7e;
    }

    case 0x78:
        if (player == gOv002_Duel.turnPlayer) {
            gOv002_Chain.target = player ^ 1;
            return 0x7f;
        }
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveBubbleCrash)
