/* Port of src/main/Keys_Update.c. The host supplies active-high buttons. */
#include "input.h"

void pc_keys_update(PcKeys *keys, uint16_t held)
{
    keys->previous = keys->current;
    keys->current = held & 0x2fff;
    keys->pressed = keys->current & ~keys->previous;
    keys->repeat = keys->rapid = keys->pressed;
    if (keys->current != keys->previous) {
        keys->repeat_count = keys->rapid_count = 0;
        return;
    }
    if (++keys->repeat_count >= 20) {
        keys->repeat_count -= 6;
        keys->repeat |= keys->current;
    }
    if (++keys->rapid_count >= keys->rapid_delay) {
        keys->rapid_count -= keys->rapid_rate;
        keys->rapid |= keys->current;
    }
}
