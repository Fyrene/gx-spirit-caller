#include "duel_commands.h"

/* The EUR caller builds a six-byte card prefix in a zeroed 24-byte entry.
 * 021c2924 calls 021fca38. Neither the stack adjustment nor the return
 * changes r0, which 021c820c tests immediately. */
typedef struct {
    u16 id;
    u16 side : 1, zone : 5, tag : 6, mode : 2, flip : 1, rest : 1;
    u16 unused : 6, key : 9, spare : 1;
} Card;
int Ov002_IsActivationProhibited(Card *);
int Ov002_CheckSlotActivationProhibition(int player, int zone, int index) {
    if (zone <= 4)
        return 0;
    const Ov002CardWord *word = Ov002_GetCardWord(player, zone, index);
    Card candidate = {
        .side = player, .zone = zone, .id = word->id, .key = word->player + 2 * word->index};
    return Ov002_IsActivationProhibited(&candidate);
}
