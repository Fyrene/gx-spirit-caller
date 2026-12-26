#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Phase {
    u32 phase : 8;
    u32 rest : 24;
};
extern struct Phase data_ov002_022cd318;
extern int data_ov002_022cd744[];

extern void func_ov002_021ae400(int a, int b);
extern void func_ov002_022592ec(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int func_ov002_022713a8(int player, int a, int b);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
int func_ov002_022737dc(void) {
    char text2[256], text[256];
    int a, b, c;
    Ov002Slot *entries;
    Ov002Slot *entry;
    switch (data_ov002_022cd300.phase) {
    case 0:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            Ov002_AiPickTarget(data_ov002_022cd300.player, data_ov002_022cd300.card,
                               func_ov002_022713a8);
        else {
            pc_expand_text(text, DialogText_Get(0xda), "%s", Card_GetName(0x13e5));
            pc_expand_text(text2, text, "%s", Card_GetName(0x13e7));
            pc_request_text(data_ov002_022cd300.player, text2);
            func_ov002_022592ec(pc_request_reference(func_ov002_022713a8));
        }
        data_ov002_022cd318.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() == 0)
            return -1;
        a = data_ov002_022cf16c.selectedPlayer;
        b = data_ov002_022cf16c.selectedArea;
        c = data_ov002_022cf16c.selectedIndex;
        entries = data_ov002_022cf16c.players[a & 1].slots;
        b = b + c;
        entry = &entries[b];
        func_ov002_0229ade0(0x28, a, b, entry->card.index * 2 + entry->card.player);
        data_ov002_022cd300.count = 1;
        data_ov002_022cd300.list[0] = (unsigned char)a | ((unsigned char)b << 8);
        data_ov002_022cd318.phase++;
        return 0;
    case 2:
        if (data_ov002_022cd744[data_ov002_022cd300.player] == 1)
            Ov002_AiPickTarget(data_ov002_022cd300.player, data_ov002_022cd300.card,
                               func_ov002_022713a8);
        else {
            func_ov002_021ae400(data_ov002_022cd300.player, 4);
            func_ov002_022592ec(pc_request_reference(func_ov002_022713a8));
        }
        data_ov002_022cd318.phase++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            a = data_ov002_022cf16c.selectedPlayer;
            b = data_ov002_022cf16c.selectedArea;
            c = data_ov002_022cf16c.selectedIndex;
            entries = data_ov002_022cf16c.players[a & 1].slots;
            b = b + c;
            entry = &entries[b];
            func_ov002_0229ade0(0x28, a, b, entry->card.index * 2 + entry->card.player);
            data_ov002_022cd300.count = 2;
            data_ov002_022cd300.list[1] = (unsigned char)a | ((unsigned char)b << 8);
            return 1;
        }
        data_ov002_022cd300.phase = 0;
        func_ov002_0229ade0(0x29, 0, 0, 0);
        return 0;
    }
    return 0;
}
