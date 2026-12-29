#include "target_filter.h"
#include "chain.h"
#include "standby.h"
#include "commands/screen.h"
#include "main_phase.h"

extern int gOv002_PlayerTypes[];
extern LegacyEvents gOv002_Chain;

static void ask_choice(const char *text)
{
    pc_show_prompt_text(1,text,0);
}

static const StandbyActions actions={ask_choice,pc_request_target_filter};

int Ov002_RunStandbyPhase(void)
{
    return pc_standby_phase(gOv002_PlayerTypes,&gOv002_Chain.pending,&actions);
}

int Ov002_RunDrawPhase(void)
{
    return pc_draw_phase(&gOv002_Duel,gOv002_PlayerTypes,&gOv002_Chain.pending);
}

void pc_end_phase_question(int id)
{
    pc_ask_card(&actions,0xee,id,0);
}

extern int Ov002_AiRunMainAndBattleStep(void);
extern int Ov002_AskForPhase(int mask);
extern int Ov002_RunBattleStep(int player);

int Ov002_RunMainAndBattlePhases(void)
{
    static const MainPhaseActions main_actions={
        Ov002_AiRunMainAndBattleStep,Ov002_AskForPhase,Ov002_RunBattleStep
    };
    return pc_main_phase(gOv002_PlayerTypes,&main_actions);
}
