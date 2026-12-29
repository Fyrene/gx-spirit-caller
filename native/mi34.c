#include "sdk34/nitro/mi.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "video_transfer.h"

void MI_CpuFill8(void *dst,int value,unsigned n) {
    if (n) transfer_MI_CpuFill8(dst,value,n);
}
void MIi_CpuClearFast(int value,void *dst,unsigned n) {
    transfer_MIi_CpuClearFast((uint32_t)value,dst,n);
}
void MIi_CpuClear16(int value,void *dst,unsigned n) {
    transfer_MIi_CpuClear16((uint16_t)value,dst,n);
}
void MIi_CpuCopyFast(const void *src,void *dst,unsigned n) {
    if (n%4) abort();
    if (n) transfer_MIi_CpuCopyFast(src,dst,n);
}
void Fill32(int value,void *dst,unsigned n) { MIi_CpuClearFast(value,dst,n); }
void Copy32(const void *src,void *dst,unsigned n) { MIi_CpuCopyFast(src,dst,n); }
void MIi_CpuCopy16(const void *src,void *dst,unsigned n) {
    if (n%2) abort();
    if (n) transfer_MIi_CpuCopyFast(src,dst,n);
}

/* ARM9's halfword implementation preserves the bytes outside the range,
 * including the adjacent bytes at odd addresses. */
void MI_CpuCopyBytes(const void *src,void *dst,unsigned n) {
    if (n) transfer_MIi_CpuCopyFast(src,dst,n);
}
