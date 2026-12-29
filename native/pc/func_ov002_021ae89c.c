#include "game/ov002_duel.h"

#include "duel_setup.h"
#include "commands/screen.h"
extern void Ov002_ResetDuelState(void);
extern void Ov002_ShuffleDeck(int side);
extern void Ov002_QueueStoredCommands(int a);
extern void Ov002_QueueCommand(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int Ov002_InitDuel(void) {
    Ov002_ResetDuelState();
    gOv002_Duel.players[0].lifePoints = 8000;
    gOv002_Duel.players[1].lifePoints = 8000;
    const PcDuelSetup *setup = &gOv002_DuelInfo;
    Ov002_InitPlayerDecks(0, &setup->decks[0]);
    Ov002_InitPlayerDecks(1, &setup->decks[1]);
    gOv002_Duel.randomSeed = setup->seed;
    Ov002_ShuffleDeck(setup->first);
    Ov002_ShuffleDeck(1 - setup->first);
    Ov002_StartScreenCommand(13, 0, gOv002_Duel.players[0].lifePoints, 0);
    Ov002_StartScreenCommand(13, 1, gOv002_Duel.players[1].lifePoints, 0);
    Ov002_StartScreenCommand(20, 0, 13, 0);
    Ov002_StartScreenCommand(20, 1, 13, 0);
    Ov002_StartScreenCommand(20, 0, 12, 0);
    Ov002_StartScreenCommand(20, 1, 12, 0);
    gOv002_Duel.turnPlayer = setup->first;
    gOv002_Duel.timeUpTurn = 0xffff;
    if (setup->controllers[0] == 3) {
        Ov002_QueueStoredCommands(0);
    } else if (gOv002_Duel.linked == 0 || setup->controllers[setup->first] != 2) {
        Ov002_QueueCommand(1, 0, 0, 0);
        Ov002_QueueCommand((gOv002_Duel.turnPlayer ? 0x8000 : 0) | 0x55, 0, 5, 0);
        Ov002_QueueCommand(((1 - gOv002_Duel.turnPlayer) ? 0x8000 : 0) | 0x55, 0, 5, 0);
    }
    return 1;
}
