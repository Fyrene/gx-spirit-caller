#include <stdlib.h>
#include <stddef.h>
#include <stdio.h>
#include "game/ov002_duel.h"
#include "duel_trigger.h"

extern int pc_call_Ov002_StartCocoonOfEvolution(PcTrigger *);
extern int pc_call_Ov002_ChooseFieldTargetAfterThreeEffects(PcTrigger *, PcTrigger *);

_Static_assert(offsetof(Ov002Duel, selectedPlayer) == 0x1d70, "EUR selected player offset");
_Static_assert(offsetof(PcTrigger, copy_bits) == 4, "EUR trigger copy offset");
Ov002Duel gOv002_Duel;
#define CHECK(c) do { if (!(c)) { fprintf(stderr, "check failed at line %d: %s\n", __LINE__, #c); abort(); } } while (0)
static int expected_player, expected_copy, expected_count, flag_calls, count_calls, choice_calls;
static PcTrigger *expected_self, *expected_previous;

void Ov002_QueueSetPlayerFlag(int player, int flag, int value) {
    CHECK(player == expected_player && flag == 17 && value == 1);
    ++flag_calls;
}
int Ov002_CountCopyEffects(int copy, int id) {
    CHECK(copy == expected_copy && id == 0x1445);
    ++count_calls;
    return expected_count;
}
int Ov002_ChooseFieldTarget(PcTrigger *self, PcTrigger *previous) {
    CHECK(self == expected_self && previous == expected_previous);
    ++choice_calls;
    return -1;
}
int main(void) {
    PcTrigger self = {.id = 0x1445}, previous = {.id = 5019};
    expected_self = &self;
    for (int p = 0; p < 2; ++p) {
        gOv002_Duel.selectedPlayer = expected_player = p;
        CHECK(pc_call_Ov002_StartCocoonOfEvolution(&self) == 1);
    }
    CHECK(flag_calls == 2);
    for (unsigned raw = 0; raw < 65536; ++raw) {
        self.copy_bits = (u16)raw;
        expected_copy = (int)(((unsigned)self.copy_bits << 17) >> 23);
        for (int cnt = 2; cnt <= 3; ++cnt) {
            expected_count = cnt;
            expected_previous = raw & 1 ? &previous : NULL;
            CHECK(pc_call_Ov002_ChooseFieldTargetAfterThreeEffects(&self, expected_previous) == (cnt < 3 ? 1 : -1));
        }
    }
    CHECK(count_calls == 131072 && choice_calls == 65536);
    printf("2 player selections and %d callback cases passed\n", count_calls);
    return 0;
}
