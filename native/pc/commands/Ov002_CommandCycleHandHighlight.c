#include "command_queue.h"
#include "screen.h"

extern PcCommandQueue data_ov002_022ce950;
extern unsigned long long _u32_div_f(unsigned, unsigned);

void Ov002_CommandCycleHandHighlight(void)
{
    PcCommandQueue *queue = &data_ov002_022ce950;
    int side = queue->current.number >> 15;
    unsigned count = data_ov002_022cf16c.players[side].handCount;
    unsigned tick = queue->next;
    if (count < 2 || tick > 32) {
        queue->active = 0;
        return;
    }
    queue->next = tick + 1;
    unsigned long long result = _u32_div_f(tick >> 1, count);
    func_ov002_0229ade0(7, side, 11, (int)(result >> 32));
}
