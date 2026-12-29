#include "command_queue.h"
#include "screen.h"

extern PcCommandQueue gOv002_CommandQueue;
extern unsigned long long _u32_div_f(unsigned, unsigned);

void Ov002_CommandCycleHandHighlight(void)
{
    PcCommandQueue *queue = &gOv002_CommandQueue;
    int side = queue->current.number >> 15;
    unsigned count = gOv002_Duel.players[side].handCount;
    unsigned tick = queue->next;
    if (count < 2 || tick > 32) {
        queue->active = 0;
        return;
    }
    queue->next = tick + 1;
    unsigned long long result = _u32_div_f(tick >> 1, count);
    Ov002_StartScreenCommand(7, side, 11, (int)(result >> 32));
}
