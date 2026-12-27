#pragma once
#include "duel_trigger.h"

void func_ov002_0223dc14(PcTrigger *, unsigned, unsigned, unsigned);
void func_ov002_0223de04(PcTrigger *, int, int, int);
void func_ov002_0223e21c(PcTrigger *, PcTrigger *);
int func_ov002_0223f5b4(PcTrigger *, PcTrigger *);
_Noreturn void pc_bad_target(const char *field, unsigned value);
void Ov002_AddTarget(PcTrigger *, int, int);
void func_ov002_0223dad0(PcTrigger *, u16);
void func_ov002_0223db04(PcTrigger *, unsigned, unsigned);
int Ov002_IsTargetStillThere(PcTrigger *, int, int *);
int Ov002_TryChangePosition(PcTrigger *, int, int, int, int);
int func_ov002_021f49d0(PcTrigger *);
int Ov002_ResolveCounterCleaner(void *);
int Ov002_ResolveEternalDread(void *);
int Ov002_ResolveFeatherShot(PcTrigger *);
int func_ov002_0221af10(PcTrigger *);
int func_ov002_02227ce8(void *);
u32 pc_move_trigger_slots(PcTrigger *, u32, int, int);
int func_ov002_021ded54(PcTrigger *, int, int, int, int);
int Ov002_SendSlotToGrave(PcTrigger *, int, int);
int Ov002_TributeSlot(PcTrigger *, int, int);
void func_ov002_021deb28(int, int);
u32 Ov002_DestroySlots(PcTrigger *, u32);
int func_ov002_0220e75c(PcTrigger *);
int func_ov002_022123fc(PcTrigger *);
int Ov002_ResolveGrandConvergence(PcTrigger *);
int Ov002_ResolveBlastHeldByATribute(PcTrigger *);
int Ov002_DealEffectDamage(PcTrigger *, int, int);
int func_ov002_022157e4(PcTrigger *);
int func_ov002_021d5a08(PcTrigger *, int, int, u16, u16, u16);
