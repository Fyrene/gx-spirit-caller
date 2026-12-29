#include "command_queue.h"
#include "commands/screen.h"
#include <stdio.h>
#include <stdlib.h>

extern void Ov002_AdjustLinkMessageBalance(int code,int sending);
#ifdef GX_DIRECT
extern int Link_Send(int channel,void *data,int bytes);
#endif

/* 021b1570 packs a command, an optional recipient, then a byte payload.
 * Round the total to halfwords only at the transport boundary. */
void Ov002_SendLinkMessage(int code,int recipient,void *data,int bytes)
{
    u16 packet[128]={0};
    unsigned count=0;
    packet[count++]=(u16)code;
    if (recipient!=-1) packet[count++]=(u16)recipient;
    if (bytes>0) {
        if ((unsigned)bytes>sizeof packet-count*sizeof *packet) abort();
        Ov002_CopyDuelBytes(packet+count,data,bytes);
        count+=((unsigned)bytes+1)/2;
    }
    Ov002_AdjustLinkMessageBalance(code,1);
#ifdef GX_DIRECT
    /* Ov002_SendDuelLinkData forwards channel 5. */
    Link_Send(5,packet,(int)(count*2));
#else
    fputs("Unbound duel link send\n",stderr);
    abort();
#endif
}

void Ov002_SendShortLinkMessage(int code,int a,int b,int c)
{
    u16 words[]={(u16)a,(u16)b,(u16)c};
    Ov002_SendLinkMessage(code,-1,words,sizeof words);
}
