#include "command_queue.h"

extern PcCommandQueue gOv002_CommandQueue;
extern PcCommand gOv002_ReceivedCommand;
extern u8 gOv002_LinkHandlerStep[], gOv002_LinkBuffer[];
extern void Ov002_DispatchCommand(void);
extern void Ov002_SendShortLinkMessage(int,int,int,int);

int Ov002_RunReceivedCommand(void)
{
    PcCommandQueue *queue=&gOv002_CommandQueue;
    u8 *step=gOv002_LinkHandlerStep;
    switch (*step) {
    case 0:
        queue->current=gOv002_ReceivedCommand;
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
        Ov002_SendShortLinkMessage(8,0,0,0);
        gOv002_LinkBuffer[0x300]&=~4u;
        break;
    }
    return 1;
}
