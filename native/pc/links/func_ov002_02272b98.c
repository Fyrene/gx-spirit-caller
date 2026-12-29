#include "request/request.h"
#include "commands/screen.h"
#include "duel_card_tables.h"
#include "prompt_text.h"
#include "game/ov002_duel.h"
#include "game/ov002_selection.h"

struct Phase {
    unsigned int phase : 8;
    unsigned int rest : 24;
};
extern struct Phase gOv002_Summon_Phase;
extern int gOv002_PlayerTypes[];

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartKind7LocalSelection(int arg0);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FilterPetitMothTribute(int player, int a, int b);
extern int Ov002_StartScreenCommand(int a, int b, int c, int d);
int Ov002_ChoosePetitMothTribute(void) {
    char message[256];
    char buffer[256];
    switch (gOv002_Selection.phase) {
    case 0:
        if (gOv002_PlayerTypes[gOv002_Selection.player] == 1)
            Ov002_AiPickTarget(gOv002_Selection.player, gOv002_Selection.card,
                               Ov002_FilterPetitMothTribute);
        else {
            pc_expand_text(buffer, DialogText_Get(0xd1), "%s", Card_GetName(gOv002_Selection.card));
            pc_expand_text(message, buffer, "%s", Card_GetName(0x10bc));
            pc_request_text(gOv002_Selection.player, message);
            Ov002_StartKind7LocalSelection(pc_request_reference(Ov002_FilterPetitMothTribute));
        }
        gOv002_Summon_Phase.phase++;
        return 0;
    case 1: {
        int player;
        int sum;
        Ov002Slot *slot;
        if (!Ov002_IsTargetPicked())
            return -1;
        player = gOv002_Duel.selectedPlayer;
        sum = gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex;
        slot = gOv002_Duel.players[player & 1].slots;
        Ov002_StartScreenCommand(0x28, player, sum, slot[sum].card.index * 2 + slot[sum].card.player);
        gOv002_Selection.count = 1;
        gOv002_Selection.list[0] = (unsigned char)player | ((unsigned char)sum << 8);
        return 1;
    }
    }
    return 0;
}
