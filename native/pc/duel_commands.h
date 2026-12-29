#ifndef GX_PC_DUEL_COMMANDS_H
#define GX_PC_DUEL_COMMANDS_H
#include "duel.h"

/* Public contracts of the original overlay providers used in the draw phase. */
int Ov002_SlotHasEffect(int player, int slot, int id);
int Ov002_IsCardActiveAt(int player, int slot, int id);
int Ov002_CountActiveCardsOf(int player, int id, int except);
void Ov002_QueueCommand(u16 number, u16 kind, u16 id, u16 flags);
void Ov002_QueueUpdateEffectNodeToClear(int player, int slot, int id, int index);
void Ov002_QueueShowCardEffect(int player, int id);
int Ov002_QueueDrawCards(int player, int count, int reason);
void Ov002_AddPlayerEffect(int player, int id, int value, int mode);
void Ov002_QueueSetPlayerFlag(int player, int bit, int value);
void Ov002_DiscardHandCard(int player, int index, int show);
void *Ov002_GetCardWord(int player, int area, int index);
int Ov002_GetSlotCardId(int player, int slot);
void Ov002_QueueHandCardDeparture(int player, Ov002CardWord *card, int flags,
                             int kind, int active, int mode);

void Ov002_ShowPrompt(int player, int message);
int Ov002_SlotHasCurrentTurnEffectValue(int,int,int,int);
int Ov002_GetCurrentTurnEffectValue(int,int,int);
void Ov002_BeginEventGroup(void);
void Ov002_EndEventGroup(void);
int Ov002_TryTriggerEffect(int packed, int value, int extra);
void Ov002_RecordEvent(int,u32);
void Ov002_StartLocalSelection(int kind);
int Ov002_IsLockedByYataGarasu(int player);
#endif
