/* Inspection backend. Rendering stays unbound until a host rasterizer
 * consumes the actual material state and command lists. */
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stdint.h>
extern unsigned char host_io[];
typedef struct {
    unsigned channel,offset,bytes,polygon,texture,palette,ambient,emission;
    int matrix[16];
} Submission;
static Submission calls[256];
static unsigned char fifo[0x100000];
static unsigned used,count,observing;
static int matrix[16];
void duel_observe_gx(void) {
    if(observing) abort();
    used=count=0;
    observing=1;
    memset(matrix,0,sizeof matrix);
    matrix[0]=matrix[5]=matrix[10]=matrix[15]=4096;
}
static unsigned reg(unsigned i) {
    unsigned v;
    memcpy(&v,host_io+i,4);
    return v;
}
void G3_LoadMtx43(const void *p) {
    if(!observing) abort();
    for(int i=0;i<4;i++) memcpy(matrix+4*i,(const char *)p+12*i,12);
}
void G3d_LoadTextureMatrix(const void *p) {
    if(!observing) abort();
    const unsigned *v=p;
    for(unsigned i=0;i<16;i++) matrix[i]=i<12?v[i]<<4:v[i];
}
void MI_SendGXCommand(unsigned dma,const void *data,unsigned bytes) {
    if(!observing) { fputs("Unbound GX scene submission",stderr); abort(); }
    if(!data || (bytes&3) || bytes>sizeof fifo-used || count>=256) abort();
    Submission *c=&calls[count++];
    *c=(Submission){dma,used,bytes,reg(0x4a4),reg(0x4a8),reg(0x4ac),reg(0x4c0),reg(0x4c4),{0}};
    memcpy(c->matrix,matrix,sizeof matrix);
    memcpy(fifo+used,data,bytes);
    used+=bytes;
}
int duel_finish_gx(const void *first,unsigned size) {
    if(!observing) abort();
    observing=0;
    if(!count || !size || size!=calls[0].bytes || memcmp(first,fifo,size)) return 0;
    printf("Original GX callback %u lists %u bytes texture %08x palette %04x polygon %08x\n",
        count,used,calls[0].texture,calls[0].palette,calls[0].polygon);
    return count;
}

unsigned duel_finish_scene(unsigned *bytes) {
    if(!observing || !bytes) abort();
    observing=0;
    *bytes=used;
    return count;
}
