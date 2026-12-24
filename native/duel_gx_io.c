#include <stdlib.h>
#include <nitro/mi.h>
extern unsigned char host_io[8192];
/* The SDK writes 32 groups of four NOPs to a synchronous command port. */
void GXi_NopClearFifo128_(void *port) {
    volatile unsigned *words=port;
    if (port!=host_io+0x400) abort();
    for (int i=0;i<128;i++) words[i%4]=0;
}
/* G3X_InitTable joins its first transfer with a blocking fill. There is
 * no callback or intervening reader. Complete both before returning. */
void MI_DmaFill32(int channel,void *dest,unsigned value,unsigned bytes) {
    if ((unsigned)channel>3 || (bytes&3)) abort();
    Fill32(value,dest,bytes);
}
void MI_DmaFill32Async(int channel,void *dest,unsigned value,unsigned bytes,
                       unsigned callback,unsigned arg) {
    if (callback || arg) abort();
    MI_DmaFill32(channel,dest,value,bytes);
}
