#include <string.h>
/* Context.timer from the top of each 0229a98c logical update. */
extern unsigned char gOv002_DuelScene[];
void duel_tick_timer(void)
{
    int timer;
    memcpy(&timer,gOv002_DuelScene+0xd4,sizeof timer);
    if (timer) {
        --timer;
        memcpy(gOv002_DuelScene+0xd4,&timer,sizeof timer);
    }
}

int pc_turn_frames(void)
{
    int frames;
    memcpy(&frames,gOv002_DuelScene+0xdc,sizeof frames);
    return frames;
}
