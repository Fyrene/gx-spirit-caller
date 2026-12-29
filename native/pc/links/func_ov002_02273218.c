#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_selection.h"

struct Phase {
    u32 phase : 8;
    u32 rest : 24;
};
extern struct Phase gOv002_Summon_Phase;
extern int gOv002_PlayerTypes[];
extern struct {
    char pad[0xd70];
    int a, b, c;
} data_ov002_022d016c;
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_RemoveOwnSlotFromPlay(int a, int b, int c);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterRequiredSummonMonster(int a, int b, int c);
int Ov002_PayVampireGenesisCost(void) {
    switch (gOv002_Selection.phase) {
    case 0:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1) {
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterRequiredSummonMonster);
        } else {
            Ov002_ShowPrompt(gOv002_Selection.player, 0x7e);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterRequiredSummonMonster));
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() == 0)
            return -1;
        Ov002_RemoveOwnSlotFromPlay(data_ov002_022d016c.a, data_ov002_022d016c.b + data_ov002_022d016c.c, 0);
        gOv002_Summon_Phase.phase++;
        return 0;
    case 2:
        return 1;
    }
    return 0;
}
