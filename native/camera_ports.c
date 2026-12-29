#include "camera_ports.h"
#include <stdlib.h>
#include <string.h>

/* Matrix loads emitted by the three SDK functions. 4x4 projection and
 * 4x3 view have separate storage. No polygon drawing happens here. */
extern unsigned char host_io[8192];
static _Thread_local int texture[16];
static _Thread_local int projection[16],view[12],vectors[9],active_mode;
/* Arithmetic, command loads and batch snapshots must agree on the mode. */
void camera_select(int mode) {
    if ((unsigned)mode>3) abort();
    memcpy(host_io+0x440,&mode,sizeof mode);
    active_mode=mode;
}
void camera_load(int mode,const int *values,ptrdiff_t count) {
    if (mode==0 && count==16) memcpy(projection,values,sizeof projection);
    else if (mode==3 && count==16) memcpy(texture,values,sizeof texture);
    else if (mode==3 && count==12) {
        for(int i=0;i<4;i++) {
            memcpy(texture+i*4,values+i*3,3*sizeof(int));
            texture[i*4+3]=i==3?4096:0;
        }
    }
    else if ((mode==1 || mode==2) && count==12) {
        memcpy(view,values,sizeof view);
        if (mode==2) memcpy(vectors,values,sizeof vectors);
    }
    else abort();
    camera_select(mode);
}
const int *camera_projection(void) { return projection; }
const int *camera_view(void) { return view; }


const int *camera_texture(void) { return texture; }
void camera_identity(int mode) {
    int *m=mode==0 ? projection : mode==3 ? texture : NULL;
    if (!m) abort();
    camera_select(mode);
    memset(host_io+0x454,0,4);
    for (int i=0;i<16;i++) m[i]=i%5==0 ? 4096 : 0;
}

/* 0208b300 reads all nine source words before the first store. */
void Matrix_TransposeBasis(int *src,int *dst) {
    int m[9];
    memcpy(m,src,sizeof m);
    for (int i=0;i<9;i++) dst[i]=m[3*(i%3)+i/3];
    dst[9]=dst[10]=dst[11]=0;
}

/* Synchronous matrix commands. Support position/vector mode only. The
 * affine fourth row is implicit for a 3x3 operand. The geometry unit
 * truncates the accumulated product, unlike the SDK CPU rounding macro. */
#include <stdint.h>
static _Thread_local int command;
static _Thread_local unsigned status;
int *camera_command_port(void) { return &command; }
unsigned *camera_status_port(void) { return &status; }
const int *camera_vectors(void) { return vectors; }

static void premultiply(int *current,const int *left,int rows) {
    int old[12];
    memcpy(old,current,rows*3*sizeof(int));
    for (int i=0;i<rows;i++) for (int j=0;j<3;j++) {
        uint64_t sum=i==3 ? (uint64_t)old[9+j]<<12 : 0;
        for (int k=0;k<3;k++) sum+=(uint64_t)((int64_t)left[3*i+k]*old[3*k+j]);
        current[3*i+j]=(int)(uint32_t)(sum>>12);
    }
}
static void multiply(const void *src,int opcode,int rows) {
    if (active_mode!=2 || command!=opcode) abort();
    int input[12];
    memcpy(input,src,rows*3*sizeof(int));
    premultiply(view,input,rows);
    premultiply(vectors,input,3);
    command=0;
}
void GX_SendFifo48B(const void *src,void *port) {
    if (port!=camera_command_port()) abort();
    multiply(src,0x19,4);
}
void MI_Copy36B(const void *src,void *dst) {
    if (dst==camera_command_port()) { multiply(src,0x1a,3); return; }
    /* The ARM routine loads then stores three words at a time. */
    for (int i=0;i<36;i+=12) memmove((char *)dst+i,(const char *)src+i,12);
}

/* Position and direction matrices share stack indices. A mode-1 load
 * changes only position. The projection stack has one saved matrix. */
static _Thread_local ViewSlot slots[32];
void camera_snapshot_slots(ViewSlot out[32]) { memcpy(out, slots, sizeof slots); }
static _Thread_local int saved_projection[16];
static _Thread_local unsigned projection_depth, view_depth;

void camera_push_projection(void) {
    if (projection_depth) abort();
    memcpy(saved_projection,projection,sizeof projection);
    projection_depth=1;
}
void camera_restore_projection(void) {
    if (!projection_depth) abort();
    memcpy(projection,saved_projection,sizeof projection);
    projection_depth=0;
}
static void save_view(unsigned slot) {
    if (slot>=32) abort();
    memcpy(slots[slot].position,view,sizeof view);
    memcpy(slots[slot].direction,vectors,sizeof vectors);
}
void camera_store_view(unsigned slot) {
    save_view(slot);
    memcpy(host_io+0x44c,&slot,sizeof slot);
}
void camera_restore_view(unsigned slot) {
    if (slot>=32) abort();
    memcpy(view,slots[slot].position,sizeof view);
    memcpy(vectors,slots[slot].direction,sizeof vectors);
}
void camera_push_view(void) {
    if (view_depth>=31) abort();
    save_view(view_depth++);
}
void camera_reset_stacks(int reset_projection) {
    static const int identity[12]={4096,0,0,0,4096,0,0,0,4096};
    camera_identity(3);
    if (projection_depth) camera_restore_projection();
    if (reset_projection) camera_identity(0);
    if (view_depth) camera_restore_view(0);
    view_depth=0;
    camera_load(2,identity,12);
    /* Clear stack levels and the sticky stack error. */
    host_io[0x601]&=~0xbfu;
    status&=~0xbf00u;
}
