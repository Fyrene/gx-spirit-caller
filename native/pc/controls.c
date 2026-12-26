/* Additional logical ticks in the rendered frame reuse this sample. */
#include "controls.h"
extern void pc_touch_sample(int touched,int x,int y);

void pc_sample_controls(uint16_t held,int touched,int x,int y)
{
    pc_touch_sample(touched,x,y);
    duel_keys_update(held);
    Touch_Update();
}
