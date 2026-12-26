#include "game/ov002_duel.h"

#include "duel_setup.h"
#include "commands/screen.h"
extern void func_ov002_021ae7b8(void);
extern void Ov002_ShuffleDeck(int side);
extern void func_ov002_021b085c(int a);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int func_ov002_021ae89c(void) {
    func_ov002_021ae7b8();
    data_ov002_022cf16c.players[0].lifePoints = 8000;
    data_ov002_022cf16c.players[1].lifePoints = 8000;
    const PcDuelSetup *setup = &data_ov002_022cd73c;
    func_ov002_021ba834(0, &setup->decks[0]);
    func_ov002_021ba834(1, &setup->decks[1]);
    data_ov002_022cf16c.randomSeed = setup->seed;
    Ov002_ShuffleDeck(setup->first);
    Ov002_ShuffleDeck(1 - setup->first);
    func_ov002_0229ade0(13, 0, data_ov002_022cf16c.players[0].lifePoints, 0);
    func_ov002_0229ade0(13, 1, data_ov002_022cf16c.players[1].lifePoints, 0);
    func_ov002_0229ade0(20, 0, 13, 0);
    func_ov002_0229ade0(20, 1, 13, 0);
    func_ov002_0229ade0(20, 0, 12, 0);
    func_ov002_0229ade0(20, 1, 12, 0);
    data_ov002_022cf16c.turnPlayer = setup->first;
    data_ov002_022cf16c.timeUpTurn = 0xffff;
    if (setup->controllers[0] == 3) {
        func_ov002_021b085c(0);
    } else if (data_ov002_022cf16c.linked == 0 || setup->controllers[setup->first] != 2) {
        Ov002_QueueCommand(1, 0, 0, 0);
        Ov002_QueueCommand((data_ov002_022cf16c.turnPlayer ? 0x8000 : 0) | 0x55, 0, 5, 0);
        Ov002_QueueCommand(((1 - data_ov002_022cf16c.turnPlayer) ? 0x8000 : 0) | 0x55, 0, 5, 0);
    }
    return 1;
}
