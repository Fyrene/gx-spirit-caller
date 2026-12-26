#include "command_queue.h"

extern PcCommandQueue data_ov002_022ce950;
extern PcCommand data_ov002_022cdc6c;
extern u8 data_ov002_022cdc74[], data_ov002_022cd968[];
extern void Ov002_DispatchCommand(void);
extern void func_ov002_021b1458(int,int,int,int);

int Ov002_RunReceivedCommand(void)
{
    PcCommandQueue *queue=&data_ov002_022ce950;
    u8 *step=data_ov002_022cdc74;
    switch (*step) {
    case 0:
        queue->current=data_ov002_022cdc6c;
        queue->active=1;
        queue->next=0;
        ++*step;
        /* fall through */
    case 1:
        Ov002_DispatchCommand();
        if (queue->active) return 1;
        ++*step;
        /* fall through */
    case 2:
        func_ov002_021b1458(8,0,0,0);
        data_ov002_022cd968[0x300]&=~4u;
        break;
    }
    return 1;
}
