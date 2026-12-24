// Windows and the trace driver already provide coordinates on the lower LCD.
// Include the complete sampler here so its private Touch and State types
// remain the only definitions at the TP boundary.
#include "../src/main/func_02005f2c.c"
#include <stdlib.h>

State data_02103d74;
_Static_assert(sizeof(State)==0x2c,"touch state ABI");
static Touch current, requested;
static int pending;

void TP_RequestSamplingAsync(void) {
    if (pending) abort();
    requested=current;
    pending=1;
}
int TP_WaitRawResult(Touch *raw) {
    if (!pending) abort();
    *raw=requested;
    pending=0;
    return 0;
}
void TP_GetCalibratedPoint(Touch *dst,const Touch *src) {
    *dst=*src;
}
void host_touch(int touch,int x,int y) {
    current=(Touch){x,y,touch!=0,0};
    func_02005f2c();
}
// The reconstructed accessor reads a pointer from this adjacent pair of
// 32-bit words. The actual sampler and scene2d.h both specify an int.
int func_020061ac(void) { return data_02103d74.touch; }

void func_02005ee0(void) {
    data_02103d74=(State){0};
    current=(Touch){0};
    pending=0;
}
