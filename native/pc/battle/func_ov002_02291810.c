#include "ai.h"
/* Ov002_AiOpponentHasDefenseMonster: helper(1-bit0, 1); bool tail.
 *
 * Variant V9a, size 0x2c. Bool-from-helper
 * recipe + arg variant.
 */



extern int Ov002_CountMonstersByPosition(unsigned int v, unsigned int k);

int Ov002_AiOpponentHasDefenseMonster(PcAiCard *self, PcAiCard *other) {
    (void)other;
    return Ov002_CountMonstersByPosition(1 - self->side, 1) != 0;
}
