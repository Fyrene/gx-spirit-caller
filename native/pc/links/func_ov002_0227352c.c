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
extern int gOv002_ValkyrionTributeCards[];
extern unsigned short gOv002_Selection_TributeCopies[];
extern struct {
    char pad[0xd60];
    int result;
    char pad2[12];
    int a, b;
} data_ov002_022d016c;
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_FindCard(int id);
extern void Ov002_TributeHandCard(int a, int b, int c);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterValkyrionTheMagnaWarriorTribute(int player, int a, int b);
extern int Ov002_StartScreenCommand(int command, int a, int b, int c);
int Ov002_TributeForValkyrionTheMagnaWarrior(void) {
    char text[256];
    switch (gOv002_Selection.phase) {
    case 0:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterValkyrionTheMagnaWarriorTribute);
        else {
            pc_expand_text(text, DialogText_Get(0xd3), "%s",
                           Card_GetName(gOv002_ValkyrionTributeCards[gOv002_Selection.count]));
            pc_request_text(gOv002_Selection.player, text);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterValkyrionTheMagnaWarriorTribute));
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            gOv002_Selection_TributeCopies[gOv002_Selection.count] = data_ov002_022d016c.result;
            Ov002_StartScreenCommand(0x28, data_ov002_022d016c.a, data_ov002_022d016c.b,
                                data_ov002_022d016c.result);
            if (++gOv002_Selection.count < 3) {
                gOv002_Summon_Phase.phase--;
                return 0;
            }
            gOv002_Summon_Phase.phase++;
            return 0;
        }
        gOv002_Summon_Phase.phase--;
        return 0;
    case 2: {
        int i;
        int mask = 0;
        for (i = 0; i < gOv002_Selection.count; i++) {
            int pair = Ov002_FindCard(gOv002_Selection.refs[i]);
            unsigned char slot = (unsigned short)pair >> 8;
            if (slot <= 10)
                mask |= 1 << (slot + ((unsigned char)pair << 4));
            else
                Ov002_TributeHandCard((unsigned char)pair, (unsigned short)((unsigned int)pair >> 16),
                                      0);
        }
        Ov002_TributeOwnSlots(gOv002_Selection.player, mask);
        gOv002_Summon_Phase.phase++;
        return 0;
    }
    case 3:
        gOv002_Selection.count = 0;
        return 1;
    }
    return 0;
}
