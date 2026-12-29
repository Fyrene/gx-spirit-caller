#pragma once
#include "game/ov002_duel.h"
#include "game/ov002_core.h"
void Ov002_AiSaveMonsterRows(void *backup, int player);
void Ov002_AiRestoreMonsterRows(void *backup, int player);
int Ov002_AiPickSummonForBattle(int player, int flag);
void Ov002_AiPredictSummonedStats(int player, int id, int count, u16 *entries, Ov002CardStats *out);
int Ov002_AiPickMonsterToSummonOrSet(int player, int *out);
int Ov002_IsReaperTargetingNode(Ov002Node *, void *);
int Ov002_RecheckReaperDestruction(void);
int Ov002_AiFindFallbackTribute(unsigned player, int flag);
int Ov002_AiHasDiscardCandidate(int player);
int Ov002_AiFindWeakestMonster(int, int, int, int, int);
void Ov002_QueueSendDeckTop(int, int, int, int);
