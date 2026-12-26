#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int data_ov002_022cd744[];

extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02270de8(int player, int a, int b);
extern int func_ov002_0229ade0(int a, int b, int c, int d);

int func_ov002_0227332c(void) {
    char message[256];
    switch (data_ov002_022cd300.phase) {
    case 0:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            Ov002_AiPickTarget(data_ov002_022cd300.player, data_ov002_022cd300.card,
                               func_ov002_02270de8);
        else {
            pc_expand_text(message, DialogText_Get(0xd2), "%s",
                           Card_GetName(data_ov002_022cd300.count + 0x1119));
            pc_request_text(data_ov002_022cd300.player, message);
            func_ov002_022592ec(pc_request_reference(func_ov002_02270de8));
        }
        data_ov002_022cd300.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            int player = data_ov002_022cf16c.selectedPlayer;
            int sum = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
            func_ov002_0229ade0(0x28, player, sum,
                                data_ov002_022cf16c.players[player & 1].slots[sum].card.index * 2 +
                                    data_ov002_022cf16c.players[player & 1].slots[sum].card.player);
            data_ov002_022cd300.list[data_ov002_022cd300.count] =
                (unsigned char)player | ((unsigned char)sum << 8);
            if (++data_ov002_022cd300.count >= 3)
                return 1;
            data_ov002_022cd300.phase--;
            return 0;
        }
        return -1;
    }
    return 0;
}
