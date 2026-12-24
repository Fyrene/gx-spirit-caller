/* Original 022461d8 and the no-action message of 022465d4. IDs are
 * distinct from native strings, including the separator at 022cacbc. */
#include "reaction.h"
#include "../duel_card_tables.h"
#include <string.h>

static int prompt_id(const PcReactions *queue, int local, int turn, int battle)
{
    if (!queue->count)
        return 0;
    const u32 value = queue->value[0];
    const int other = local ^ 1;
    const int side = (value >> 9) & 1;
    const int target = (value >> 16) & 1;
    const int reverse = other == (side ^ target);
    switch (queue->kind[0]) {
    case 1: return 0x3e;
    case 2: return 0x3f;
    case 3: case 4: return 0x40;
    case 5: return turn != local ? 0xfb : 0x43;
    case 6: return 0xfc + reverse;
    case 7: return 0xfe + reverse;
    case 8: return 0x100 + reverse;
    case 9: return 0xaf + reverse;
    case 10: return 0x9f + reverse;
    case 11: return 0xb2;
    case 12: return 0xb3;
    case 13: return 0x10a;
    case 14: return 0x105;
    case 15: return 0xb9 + (other == (int)((value >> 21) & 1));
    case 16: return 0xbd + (other == target);
    case 18: return value ? 0xb6 + (other == battle) : 0x9a;
    case 19: return 0xb5;
    case 20: return 0xb1;
    case 22: return 0xb8;
    case 23: return turn != local ? 0x110 : 0;
    case 24: return 0xc4;
    case 25: return 0xc5 + (other == side);
    case 27:
        if (value & (1u << 15)) return 0x10b;
        switch ((value >> 19) & 15) {
        case 11: return 0xc7;
        case 14: return 0x10c;
        default: return 0;
        }
    case 28: return 0xc8;
    case 29: return 0xc9 + (other == side);
    case 30: return 0xcb;
    case 31: return 0xa9 + reverse;
    case 32: return 0xab + reverse;
    case 33: return 0xad + reverse;
    default: return 0;
    }
}

int pc_reaction_prompt(char text[REACTION_TEXT_SIZE], const PcReactions *queue,
                       int local, int turn, int battle, int available)
{
    int id = available ? prompt_id(queue, local, turn, battle) : 0xcc;
    const char *prefix = id ? DialogText_Get(id) : "";
    const char *suffix = DialogText_Get(available ? 0x10d : 0xce);
    size_t first = strlen(prefix), last = strlen(suffix);
    int separate = first != 0 || !available;
    if (first + separate + last >= REACTION_TEXT_SIZE)
        return 0;
    memcpy(text, prefix, first);
    if (separate)
        text[first++] = '\n';
    memcpy(text + first, suffix, last + 1);
    return 1;
}
