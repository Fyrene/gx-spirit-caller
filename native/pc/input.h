#ifndef GX_PC_INPUT_H
#define GX_PC_INPUT_H
#include <stdint.h>

/* Logical button state shared by the keyboard, gamepad and replay hosts. */
typedef struct {
    uint16_t previous, current, pressed, repeat, rapid;
    uint16_t repeat_count, rapid_count;
    uint8_t rapid_delay, rapid_rate;
} PcKeys;

void pc_keys_update(PcKeys *keys, uint16_t held);
#endif
