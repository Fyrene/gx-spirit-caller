#include "camera_ports.h"
#include <stdlib.h>
#include <string.h>

/* Matrix loads emitted by the three SDK functions. 4x4 projection and
 * 4x3 view have separate storage. No polygon drawing happens here. */
static _Thread_local int projection[16],view[12];
void camera_load(int mode,const int *values,ptrdiff_t count) {
    if (mode==0 && count==16) memcpy(projection,values,sizeof projection);
    else if (mode==2 && count==12) memcpy(view,values,sizeof view);
    else abort();
}
const int *camera_projection(void) { return projection; }
const int *camera_view(void) { return view; }

static _Thread_local int texture[16];
const int *camera_texture(void) { return texture; }
void camera_identity(int mode) {
    int *m=mode==0 ? projection : mode==3 ? texture : NULL;
    if (!m) abort();
    for (int i=0;i<16;i++) m[i]=i%5==0 ? 4096 : 0;
}

/* 0208b300 reads all nine source words before the first store. */
void func_0208b300(int *src,int *dst) {
    int m[9];
    memcpy(m,src,sizeof m);
    for (int i=0;i<9;i++) dst[i]=m[3*(i%3)+i/3];
    dst[9]=dst[10]=dst[11]=0;
}
