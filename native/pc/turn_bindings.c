#include "target_filter.h"
#include "chain.h"
#include "standby.h"
#include "commands/screen.h"
#include "main_phase.h"

extern int data_ov002_022cd744[];
extern LegacyEvents data_ov002_022ce288;

static void ask_choice(const char *text)
{
    pc_show_prompt_text(1,text,0);
}

static const StandbyActions actions={ask_choice,pc_request_target_filter};

int func_ov002_02267fd4(void)
{
    return pc_standby_phase(data_ov002_022cd744,&data_ov002_022ce288.pending,&actions);
}

int func_ov002_02262994(void)
{
    return pc_draw_phase(&data_ov002_022cf16c,data_ov002_022cd744,&data_ov002_022ce288.pending);
}

void pc_end_phase_question(int id)
{
    pc_ask_card(&actions,0xee,id,0);
}

extern int func_ov002_02299c9c(void);
extern int func_ov002_021ae5d4(int mask);
extern int Ov002_RunBattleStep(int player);

int func_ov002_02265d24(void)
{
    static const MainPhaseActions main_actions={
        func_ov002_02299c9c,func_ov002_021ae5d4,Ov002_RunBattleStep
    };
    return pc_main_phase(data_ov002_022cd744,&main_actions);
}
