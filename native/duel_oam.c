#include <stdint.h>
#include <stdatomic.h>
#include <stdlib.h>
#include <string.h>
extern unsigned char host_oam[2048];
void *data_02103d6c[2];
static void upload(int engine,void *source,int offset,unsigned size) {
    if (!source || (unsigned)offset>1024 || size>1024u-offset || ((offset|size)&3)) abort();
    memcpy(host_oam+engine*1024+offset,source,size);
}
void GX_LoadOAM(void *source,int offset,unsigned size) { upload(0,source,offset,size); }
void GXS_LoadOAM(void *source,int offset,unsigned size) { upload(1,source,offset,size); }
void DC_FlushRange(const void *start,unsigned size) {
    if (size && !start) abort();
    /* CPU and display consume the same coherent storage. */
    atomic_thread_fence(memory_order_release);
}
