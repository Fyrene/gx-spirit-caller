#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_selection.h"

struct Phase {
    u32 phase : 8;
    u32 rest : 24;
};
extern struct Phase data_ov002_022cd318;
extern int data_ov002_022cd744[];
extern void func_ov002_021ae400(int a, int b);
extern int Ov002_FindInHandById(int player, int arg1);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, unsigned short v);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02270ca8(int player, int a, int b);
int func_ov002_0227309c(void) {
    switch (data_ov002_022cd300.phase) {
    case 0:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            Ov002_AiPickTarget(data_ov002_022cd300.player, data_ov002_022cd300.card,
                               func_ov002_02270ca8);
        else {
            func_ov002_021ae400(data_ov002_022cd300.player, 0x3a);
            func_ov002_022592ec(pc_request_reference(func_ov002_02270ca8));
        }
        data_ov002_022cd318.phase++;
        return 0;
    case 1: {
        int c, b, a, index;
        if (Ov002_IsTargetPicked() == 0)
            return -1;
        a = data_ov002_022cf16c.selectedPlayer;
        b = data_ov002_022cf16c.selectedArea;
        c = data_ov002_022cf16c.selectedIndex;
        index = Ov002_FindInHandById(data_ov002_022cd300.player, 0x15a3);
        func_ov002_021e2b3c();
        Ov002_SendSlotToGraveByCardId(a, b + c, 0, 0);
        Ov002_SendHandCardToGrave(
            data_ov002_022cd300.player,
            &data_ov002_022cf16c.players[data_ov002_022cd300.player & 1].hand[index], 0);
        func_ov002_021e2c5c();
        data_ov002_022cd318.phase++;
        return 0;
    }
    case 2:
        return 1;
    }
    return 0;
}
