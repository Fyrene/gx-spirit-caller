#include "controls.h"
#include <string.h>

/* The original key readers access the shared state at this boundary. */
extern unsigned char gKeys[];
static uint16_t buttons;

void Keys_Update(void)
{
    PcKeys keys;
    memcpy(&keys,gKeys+0x50,sizeof keys);
    pc_keys_update(&keys,buttons);
    memcpy(gKeys+0x50,&keys,sizeof keys);
}

void duel_keys_update(unsigned short held)
{
    buttons = held;
    Keys_Update();
}

PcKeys pc_read_keys(void)
{
    PcKeys keys;
    memcpy(&keys,gKeys+0x50,sizeof keys);
    return keys;
}
