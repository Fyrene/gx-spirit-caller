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
extern int func_ov002_0225a0e0(int x);
extern int func_ov002_0225a098(int player);
int pc_main_phase(const int controllers[2], const MainPhaseActions *actions) {
    int i;
    int player = data_ov002_022cf16c.turnPlayer;
    int flag = (data_ov002_022cf16c.players[player & 1].slots[11].flags >> 24) & 1;
    int check = Ov002_SlotHasEffect(player, 11, 0x13b1);
    switch (data_ov002_022cf16c.stepState) {
    case 0:
        data_ov002_022cf16c.endAfterBattle = 0;
        if (flag != 0) return 1;
        if (check) { data_ov002_022cf16c.stepState = 10; return 0; }
        Ov002_QueueCommand((player ? 0x8000 : 0) | 14, 0, 0, 0);
        data_ov002_022cf16c.selectionDone = 0;
        data_ov002_022cf16c.stepState++;
        return 0;
    case 1:
        data_ov002_022cf16c.stepState++;
        /* fall through */
    case 2:
        if (controllers[player] == 1) {
            if (!actions->computer_turn) missing("02299c9c");
            if (actions->computer_turn()) data_ov002_022cf16c.stepState = 30;
            return 0;
        }
        func_ov002_022592b8(2);
        data_ov002_022cf16c.stepState++;
        return 0;
    case 3:
        if (data_ov002_022cf16c.selectionDone) {
            data_ov002_022cf16c.actionRunning = 1;
            data_ov002_022cf16c.stepState--;
            return 0;
        }
        switch (data_ov002_022cf16c.selectedAction - 13) {
        case 3:
            if (Ov002_CanStillEnterBattlePhase(player)) {
                data_ov002_022cf16c.endAfterBattle = 0;
                data_ov002_022cf16c.battleStep = 0;
                data_ov002_022cf16c.stepState = 21;
                return 0;
            }
            break;
        case 5:
            if (func_ov002_0225a0e0(player)) {
                data_ov002_022cf16c.stepState = 30;
                return 0;
            }
            break;
        }
        {
            int a = func_ov002_0225a0e0(player) ? 32 : 0;
            int b = Ov002_CanStillEnterBattlePhase(player) ? 8 : 0;
            b |= 1 << data_ov002_022cf16c.phase;
            b |= a;
            if (!actions->phase_menu) missing("021ae5d4");
            actions->phase_menu(b);
        }
        data_ov002_022cf16c.stepState = 20;
        return 0;
    case 10:
        if (controllers[player] == 1) {
            if (Ov002_CanStillEnterBattlePhase(player)) data_ov002_022cf16c.dialogResult = 3;
            else data_ov002_022cf16c.dialogResult = 5;
            data_ov002_022cf16c.stepState = 20;
        } else {
            func_ov002_021ae400(player, 0x135);
            data_ov002_022cf16c.stepState++;
        }
        return 0;
    case 11:
        {
            int a;
            if (!func_ov002_0225a098(player) && Ov002_CanStillEnterBattlePhase(player)) a = 8;
            else a = 0;
            { int b = func_ov002_0225a0e0(player) ? 32 : 0;
              b |= a;
              if (!actions->phase_menu) missing("021ae5d4");
            actions->phase_menu(b); }
        }
        data_ov002_022cf16c.stepState = 20;
        return 0;
    case 20:
        switch (data_ov002_022cf16c.dialogResult) {
        case 3:
            if (Ov002_CanStillEnterBattlePhase(player)) {
                data_ov002_022cf16c.endAfterBattle = 0;
                data_ov002_022cf16c.battleStep = 0;
                data_ov002_022cf16c.stepState++;
                return 0;
            }
            break;
        case 5:
            data_ov002_022cf16c.stepState = 30;
            return 0;
        }
        data_ov002_022cf16c.stepState = 2;
        return 0;
    case 21:
        if (data_ov002_022cf16c.phase == 2 || data_ov002_022cf16c.phase == 4) func_ov002_02244fe4(3, 0);
        data_ov002_022cf16c.stepState++;
        return 0;
    case 22:
        if (!actions->battle_step) missing("Ov002_RunBattleStep");
        if (actions->battle_step(player)) {
            if (data_ov002_022cf16c.endAfterBattle) return 1;
            Ov002_QueueCommand((player ? 0x8000 : 0) | 16, 0, 0, 0);
            data_ov002_022cf16c.stepState = 2;
        }
        return 0;
    case 30:
        if (data_ov002_022cf16c.phase == 2 || data_ov002_022cf16c.phase == 4) {
            Ov002Player *bank = &data_ov002_022cf16c.players[player & 1];

            for (i = 0; i <= 4; i++) {
                int id = Ov002_GetSlotCardId(player, i);
                if (id == 0x1954 && bank->slots[i].active) {
                    Ov002CardWord *f = &bank->slots[i].card;
                    u32 packed = (((u32)player << 31) & 0x80000000) | 0x600000 | (((u32)i << 16) & 0x1f0000) | (u16)id;
                    if (func_ov002_021e30b4(packed, (u16)(f->index * 2 + f->player), 0)) return 0;
                }
            }
            func_ov002_02244fe4(4, 0);
        }
        return 1;
    }
    return 0;
}
