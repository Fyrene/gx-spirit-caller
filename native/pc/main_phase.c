/* 02265d24. Preserve the main phase state machine and the input requests
 * shared by the two main phases. */
#include "main_phase.h"
#include "duel_commands.h"
#include <stdio.h>
#include <stdlib.h>

static _Noreturn void missing(const char *name)
{
    fprintf(stderr, "Unbound main phase %s\n", name);
    abort();
}
extern int Ov002_CanStillEnterBattlePhase(int x);
extern int Ov002_CanFinishAttacking(int x);
extern int Ov002_IsBattlePhaseSkipped(int player);
int pc_main_phase(const int controllers[2], const MainPhaseActions *actions) {
    int i;
    int player = gOv002_Duel.turnPlayer;
    int flag = (gOv002_Duel.players[player & 1].slots[11].flags >> 24) & 1;
    int check = Ov002_SlotHasEffect(player, 11, 0x13b1);
    switch (gOv002_Duel.stepState) {
    case 0:
        gOv002_Duel.endAfterBattle = 0;
        if (flag != 0) return 1;
        if (check) { gOv002_Duel.stepState = 10; return 0; }
        Ov002_QueueCommand((player ? 0x8000 : 0) | 14, 0, 0, 0);
        gOv002_Duel.selectionDone = 0;
        gOv002_Duel.stepState++;
        return 0;
    case 1:
        gOv002_Duel.stepState++;
        /* fall through */
    case 2:
        if (controllers[player] == 1) {
            if (!actions->computer_turn) missing("02299c9c");
            if (actions->computer_turn()) gOv002_Duel.stepState = 30;
            return 0;
        }
        Ov002_StartLocalSelection(2);
        gOv002_Duel.stepState++;
        return 0;
    case 3:
        if (gOv002_Duel.selectionDone) {
            gOv002_Duel.actionRunning = 1;
            gOv002_Duel.stepState--;
            return 0;
        }
        switch (gOv002_Duel.selectedAction - 13) {
        case 3:
            if (Ov002_CanStillEnterBattlePhase(player)) {
                gOv002_Duel.endAfterBattle = 0;
                gOv002_Duel.battleStep = 0;
                gOv002_Duel.stepState = 21;
                return 0;
            }
            break;
        case 5:
            if (Ov002_CanFinishAttacking(player)) {
                gOv002_Duel.stepState = 30;
                return 0;
            }
            break;
        }
        {
            int a = Ov002_CanFinishAttacking(player) ? 32 : 0;
            int b = Ov002_CanStillEnterBattlePhase(player) ? 8 : 0;
            b |= 1 << gOv002_Duel.phase;
            b |= a;
            if (!actions->phase_menu) missing("021ae5d4");
            actions->phase_menu(b);
        }
        gOv002_Duel.stepState = 20;
        return 0;
    case 10:
        if (controllers[player] == 1) {
            if (Ov002_CanStillEnterBattlePhase(player)) gOv002_Duel.dialogResult = 3;
            else gOv002_Duel.dialogResult = 5;
            gOv002_Duel.stepState = 20;
        } else {
            Ov002_ShowPrompt(player, 0x135);
            gOv002_Duel.stepState++;
        }
        return 0;
    case 11:
        {
            int a;
            if (!Ov002_IsBattlePhaseSkipped(player) && Ov002_CanStillEnterBattlePhase(player)) a = 8;
            else a = 0;
            { int b = Ov002_CanFinishAttacking(player) ? 32 : 0;
              b |= a;
              if (!actions->phase_menu) missing("021ae5d4");
            actions->phase_menu(b); }
        }
        gOv002_Duel.stepState = 20;
        return 0;
    case 20:
        switch (gOv002_Duel.dialogResult) {
        case 3:
            if (Ov002_CanStillEnterBattlePhase(player)) {
                gOv002_Duel.endAfterBattle = 0;
                gOv002_Duel.battleStep = 0;
                gOv002_Duel.stepState++;
                return 0;
            }
            break;
        case 5:
            gOv002_Duel.stepState = 30;
            return 0;
        }
        gOv002_Duel.stepState = 2;
        return 0;
    case 21:
        if (gOv002_Duel.phase == 2 || gOv002_Duel.phase == 4) Ov002_RecordEvent(3, 0);
        gOv002_Duel.stepState++;
        return 0;
    case 22:
        if (!actions->battle_step) missing("Ov002_RunBattleStep");
        if (actions->battle_step(player)) {
            if (gOv002_Duel.endAfterBattle) return 1;
            Ov002_QueueCommand((player ? 0x8000 : 0) | 16, 0, 0, 0);
            gOv002_Duel.stepState = 2;
        }
        return 0;
    case 30:
        if (gOv002_Duel.phase == 2 || gOv002_Duel.phase == 4) {
            Ov002Player *bank = &gOv002_Duel.players[player & 1];

            for (i = 0; i <= 4; i++) {
                int id = Ov002_GetSlotCardId(player, i);
                if (id == 0x1954 && bank->slots[i].active) {
                    Ov002CardWord *f = &bank->slots[i].card;
                    u32 packed = (((u32)player << 31) & 0x80000000) | 0x600000 | (((u32)i << 16) & 0x1f0000) | (u16)id;
                    if (Ov002_TryTriggerEffect(packed, (u16)(f->index * 2 + f->player), 0)) return 0;
                }
            }
            Ov002_RecordEvent(4, 0);
        }
        return 1;
    }
    return 0;
}
