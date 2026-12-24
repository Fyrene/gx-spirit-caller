// Native replacement for MI_UncompressLZ8.s. Both ends are bounded so a bad
// private pack cannot turn a back reference into a read before the buffer.
#include <stdint.h>
#include <stddef.h>
int host_lz8(const uint8_t *src,size_t length,uint8_t *dst,size_t size) {
    if (length<4 || src[0]!=16 || size!=(src[1]|src[2]<<8|(unsigned)src[3]<<16) || !size) return 0;
    size_t in=4,out=0;
    while (out<size) {
        if (in>=length) return 0;
        unsigned flags=src[in++];
        for (unsigned bit=128;bit && out<size;bit>>=1) {
            if (in>=length) return 0;
            if (!(flags&bit)) {
                dst[out++]=src[in++];
                continue;
            }
            if (length-in<2) return 0;
            unsigned pair=src[in]*256u+src[in+1];
            in+=2;
            size_t distance=1+(pair&4095),count=3+(pair>>12);
            if (distance>out || count>size-out) return 0;
            while (count--) { dst[out]=dst[out-distance]; out++; }
        }
    }
    return 1;
}
