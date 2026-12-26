#include "reply.h"
#include "list_owner.h"
#include "commands/screen.h"
#include "reaction_step.h"
#include <string.h>
extern int data_ov002_022cd73c[], data_ov002_022cd744[];
extern u32 data_ov002_022cdc68;
extern unsigned char data_ov002_022d1a9c[];
extern int gOv002_Battle;
void Ov002_OpenCardList(int, int, int, int);
void func_ov002_022582b4(int);
void func_ov002_022583b4(int, int, void *);
void func_ov002_02258500(int, int, int);
void func_ov002_02258168(int);
static int choose(int player, void *context) { return func_ov002_0228c1d0(player, context); }
static void show(const char *text, int options) { pc_show_prompt_text(2, text, options); }
int func_ov002_022465d4(void) {
    static const PcReactionActions actions = {.ai_choice = choose,
                                              .open_message = show,
                                              .open_list = Ov002_OpenCardList,
                                              .use_monster = func_ov002_022582b4,
                                              .use_spell = func_ov002_022583b4,
                                              .use_pile = func_ov002_02258500,
                                              .use_slot = func_ov002_02258168};
    int preference;
    memcpy(&preference, data_ov002_022d1a9c + 0x38, sizeof preference);
    return pc_reaction_step(&data_ov002_022ce288.reactions, data_ov002_022cd73c[1], gOv002_Battle,
                            preference, data_ov002_022cd744, (unsigned char *)&data_ov002_022cdc68,
                            &actions);
}
