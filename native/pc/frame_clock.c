#include <string.h>
/* Context.timer from the top of each 0229a98c logical update. */
extern unsigned char data_ov002_022d0f2c[];
void duel_tick_timer(void)
{
    int timer;
    memcpy(&timer,data_ov002_022d0f2c+0xd4,sizeof timer);
    if (timer) {
        --timer;
        memcpy(data_ov002_022d0f2c+0xd4,&timer,sizeof timer);
    }
}

int pc_turn_frames(void)
{
    int frames;
    memcpy(&frames,data_ov002_022d0f2c+0xdc,sizeof frames);
    return frames;
}
