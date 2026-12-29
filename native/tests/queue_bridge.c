/* Offline probe only. The standalone PC archive compiles the complete
 * original Ov002_DispatchCommand, including every other command. */
#include "../pc/command_queue.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

extern PcCommandQueue gOv002_CommandQueue;
extern void Ov002_CommandStartDuel(void);
extern void Ov002_CommandWaitForTurnDisplay(void);
extern void Ov002_CommandEnterDrawPhase(void);
extern void Ov002_CommandEnterStandbyPhase(void);
extern void Ov002_CommandEnterMainPhaseOne(void);
extern void Ov002_CommandEnterBattlePhase(void);
extern void Ov002_CommandEnterMainPhaseTwo(void);
extern void Ov002_CommandEnterEndPhase(void);
extern void Ov002_CommandGainLifePoints(void);
extern void Ov002_CommandLoseLifePoints(void);
extern void Ov002_CommandSetSlotFlag(void);
extern void Ov002_CommandClearSlotFlagOne(void);
extern void Ov002_CommandMoveCardFromSlot(void);
extern void Ov002_CommandHighlightCard(void);
extern void Ov002_CommandCardActivation(void);
extern void Ov002_CommandSetPlayerFlag(void);
extern void Ov002_CommandPlaceSpellOrTrap(void);
extern void Ov002_CommandDrawCards(void);

void Ov002_DispatchCommand(void)
{
    gOv002_Duel.recheckField = 1;
    unsigned number = gOv002_CommandQueue.current.number & 0xfff;
    switch (number) {
    case 1: Ov002_CommandStartDuel(); return;
    case 2: Ov002_CommandWaitForTurnDisplay(); return;
    case 12: Ov002_CommandEnterDrawPhase(); return;
    case 13: Ov002_CommandEnterStandbyPhase(); return;
    case 14: Ov002_CommandEnterMainPhaseOne(); return;
    case 15: Ov002_CommandEnterBattlePhase(); return;
    case 16: Ov002_CommandEnterMainPhaseTwo(); return;
    case 17: Ov002_CommandEnterEndPhase(); return;
    case 34: Ov002_CommandSetPlayerFlag(); return;
    case 40: Ov002_CommandHighlightCard(); return;
    case 46: Ov002_CommandCardActivation(); return;
    case 36: Ov002_CommandGainLifePoints(); return;
    case 37: Ov002_CommandLoseLifePoints(); return;
    case 42: Ov002_CommandSetSlotFlag(); return;
    case 57: Ov002_CommandClearSlotFlagOne(); return;
    case 64: Ov002_CommandMoveCardFromSlot(); return;
    case 80: Ov002_CommandPlaceSpellOrTrap(); return;
    case 85: Ov002_CommandDrawCards(); return;
    default: fprintf(stderr, "Unbound command %u\n", number); abort();
    }
}
