#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

extern int data_ov002_022cd744[];

extern int Ov002_AskYesNo(int x);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_02271524(int player, int a, int b);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
int func_ov002_022745f0(void) {
    char buf[256];
    int side, index;
    switch (data_ov002_022cd300.phase) {
    case 0:
        data_ov002_022cd300.phase++;
        /* fall through */
    case 1:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            data_ov002_022cf16c.dialogResult = 1;
        else {
            pc_request_number(buf, DialogText_Get(2), 2);
            pc_show_prompt_text(1, buf, 0);
        }
        data_ov002_022cd300.count = 0;
        data_ov002_022cd300.phase++;
        return 0;
    case 2:
        if (data_ov002_022cf16c.dialogResult == 0)
            return -1;
        /* fall through */
    case 4:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            Ov002_AiPickTarget(data_ov002_022cd300.player, data_ov002_022cd300.card,
                               func_ov002_02271524);
        else
            func_ov002_022592ec(pc_request_reference(func_ov002_02271524));
        data_ov002_022cd300.phase++;
        return 0;
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            side = data_ov002_022cf16c.selectedPlayer;
            index = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
            func_ov002_0229ade0(0x28, side, index,
                                data_ov002_022cf16c.players[side & 1].slots[index].card.index * 2 +
                                    data_ov002_022cf16c.players[side & 1].slots[index].card.player);
            data_ov002_022cd300.list[data_ov002_022cd300.count++] = (u8)side | ((u8)index << 8);
            data_ov002_022cd300.phase++;
            return 0;
        }
        func_ov002_0229ade0(0x29, 0, 0, 0);
        data_ov002_022cd300.phase = 1;
        return 0;
    case 6:
        data_ov002_022cd300.savedCard = data_ov002_022cd300.card;
        return 1;
    }
    return 0;
}
