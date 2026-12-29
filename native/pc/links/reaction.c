#include "reply.h"
#include "list_owner.h"
#include "commands/screen.h"
#include "reaction_step.h"
#include <string.h>
extern int gOv002_DuelInfo[], gOv002_PlayerTypes[];
extern u32 gOv002_LinkState;
extern unsigned char gOv002_ActionMenu[];
extern int gOv002_Battle;
void Ov002_OpenCardList(int, int, int, int);
void Ov002_ActivateSelectedHandMonster(int);
void Ov002_PlaceSelectedSpellOrTrap(int, int, void *);
void Ov002_ChooseAreaAction(int, int, int);
void Ov002_ActivateSelectedFieldCard(int);
static int choose(int player, void *context) { return Ov002_AiChooseEventReply(player, context); }
static void show(const char *text, int options) { pc_show_prompt_text(2, text, options); }
int Ov002_RunEventReplies(void) {
    static const PcReactionActions actions = {.ai_choice = choose,
                                              .open_message = show,
                                              .open_list = Ov002_OpenCardList,
                                              .use_monster = Ov002_ActivateSelectedHandMonster,
                                              .use_spell = Ov002_PlaceSelectedSpellOrTrap,
                                              .use_pile = Ov002_ChooseAreaAction,
                                              .use_slot = Ov002_ActivateSelectedFieldCard};
    int preference;
    memcpy(&preference, gOv002_ActionMenu + 0x38, sizeof preference);
    return pc_reaction_step(&gOv002_Chain.reactions, gOv002_DuelInfo[1], gOv002_Battle,
                            preference, gOv002_PlayerTypes, (unsigned char *)&gOv002_LinkState,
                            &actions);
}
