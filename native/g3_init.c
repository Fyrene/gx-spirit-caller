#include <string.h>
#include "camera_ports.h"
extern unsigned char host_io[];
static void identity(int *m,int count,int stride) {
    for (int i=0;i<count;i++) m[i]=i<stride*stride && i%(stride+1)==0 ? 4096 : 0;
}
void MTX_Identity33_(int *m) { identity(m,9,3); }
void MTX_Identity43_(int *m) { identity(m,12,3); }
void MTX_Identity44_(int *m) { identity(m,16,4); }
void G3X_InitMtxStack(void) {
    int m[12];
    MTX_Identity43_(m);
    camera_identity(3);
    camera_identity(0);
    camera_load(2,m,12);
}
void G3X_SetClearColor(int rgb,int alpha,short depth,int id,int fog) {
    unsigned value=(unsigned)rgb|((unsigned)alpha<<16)|((unsigned)id<<24)|(fog?0x8000:0);
    memcpy(host_io+0x350,&value,4);
    memcpy(host_io+0x354,&depth,2);
}
