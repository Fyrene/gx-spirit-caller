#pragma once
#include "duel_trigger.h"

void Ov002_StoreListTargetCopy(PcTrigger *, unsigned, unsigned, unsigned);
void Ov002_AddListTarget(PcTrigger *, int, int, int);
void Ov002_ShowFieldTargetPrompt(PcTrigger *, PcTrigger *);
int Ov002_ChoosePlayerFieldTarget(PcTrigger *, PcTrigger *);
_Noreturn void pc_bad_target(const char *field, unsigned value);
void Ov002_AddTarget(PcTrigger *, int, int);
void Ov002_AppendEffectChoice(PcTrigger *, u16);
void Ov002_StoreFieldTargetCopy(PcTrigger *, unsigned, unsigned);
int Ov002_IsTargetStillThere(PcTrigger *, int, int *);
int Ov002_TryChangePosition(PcTrigger *, int, int, int, int);
int Ov002_StartPayLifePoints(PcTrigger *);
int Ov002_ResolveCounterCleaner(void *);
int Ov002_ResolveEternalDread(void *);
int Ov002_ResolveFeatherShot(PcTrigger *);
int Ov002_ResolveSwitchFittingPositions(PcTrigger *);
int Ov002_ResolveAddCountersToFittingSlots(void *);
u32 pc_move_trigger_slots(PcTrigger *, u32, int, int);
int Ov002_MoveSlotByEffect(PcTrigger *, int, int, int, int);
int Ov002_SendSlotToGrave(PcTrigger *, int, int);
int Ov002_TributeSlot(PcTrigger *, int, int);
void Ov002_TributeOwnSlot(int, int);
u32 Ov002_DestroySlots(PcTrigger *, u32);
int Ov002_ResolveDestroyFittingSlots(PcTrigger *);
int Ov002_ResolveDestroyUpToTwoTargets(PcTrigger *);
int Ov002_ResolveGrandConvergence(PcTrigger *);
int Ov002_ResolveBlastHeldByATribute(PcTrigger *);
int Ov002_DealEffectDamage(PcTrigger *, int, int);
int Ov002_ResolveRollForMonsterStatChange(PcTrigger *);
int Ov002_TryAddSlotEffect(PcTrigger *, int, int, u16, u16, u16);
