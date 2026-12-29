#include "trigger_actions.h"
extern int Ov002_EffectStillFitsSlot(void *arg0, int arg1, int arg2);
extern int Ov002_GetSlotSpellCounterCount(int arg0, int arg1);
extern int Ov002_GetUncappedSlotCounterCount(int arg0, int arg1);
extern int Ov002_CountMagicReflectorCounters(int a, int b);
extern int Ov002_CountCounters1A90(int a, int b);
extern int Ov002_CountCounters1439(int a, int b);
extern void Ov002_QueueChangeCappedCounters(int a, int b, int c);
extern void Ov002_QueueChangeUncappedCounters(int a, int b, int c);
extern void Ov002_QueueChangeCountersByEffect(int a, int b, int c, int d);
int Ov002_ResolveCounterCleaner(void *self) {
    int side, j, i, value;
    for (i = 0; i < 2; i++) {
        side = gOv002_Duel.turnPlayer ^ i;
        for (j = 0; j <= 10; j++) {
            if (Ov002_EffectStillFitsSlot(self, side, j)) {
                value = Ov002_GetSlotSpellCounterCount(side, j);
                if (value) Ov002_QueueChangeCappedCounters(side, j, -value);
                value = Ov002_GetUncappedSlotCounterCount(side, j);
                if (value) Ov002_QueueChangeUncappedCounters(side, j, -value);
                value = Ov002_CountMagicReflectorCounters(side, j);
                if (value) Ov002_QueueChangeCountersByEffect(side, j, -value, 0x1513);
                value = Ov002_CountCounters1A90(side, j);
                if (value) Ov002_QueueChangeCountersByEffect(side, j, -value, 0x1a90);
                value = Ov002_CountCounters1439(side, j);
                if (value) Ov002_QueueChangeCountersByEffect(side, j, -value, 0x1439);
            }
        }
    }
    return 0;
}
