#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdatomic.h>
#include "card.h"
#include "duel_card_tables.h"

extern unsigned char gSharedState[],gSave[];
extern int Duel_RunScene(void),scene_request_matches(int,int,int,unsigned);
extern void *duel_alloc(int,int,int);
extern int duel_live_bytes(unsigned);
DuelCardTables *gCardData;
extern int data_0219b2b8;

void duel_flush(const void *p,unsigned n) {
    if (!p || !n) abort();
    atomic_thread_fence(memory_order_seq_cst);
}
extern void MIi_CpuCopyFast(const void *,void *,size_t);
void func_02094688(const void *src,void *dst,unsigned size) {
    if (size) MIi_CpuCopyFast(src,dst,size);
}
void *duel_file_load(const char *path,int align,int flags) {
    void *data=func_02006c0c(path,align,flags);
    size_t n=data?card_length(data):0;
    if (!n || n>0x7fffffff) {
        fprintf(stderr,"Unavailable duel resource %s\n",path);
        abort();
    }
    void *copy=duel_alloc((int)n,align,flags);
    return memcpy(copy,data,n);
}

extern unsigned char gKeys[];
int duel_entry(void *scene,void *save,void *keys) {
    unsigned stage;
    if (gSharedState!=scene || gSave!=save || gKeys!=keys || gKeys!=gSharedState+0xb00)
        return -1;
    memcpy(&stage,gSharedState+0xba0,4);
    if (stage || data_0219b2b8 || gCardData) return -1;
    int result=Duel_RunScene();
    gCardData=NULL;
    if (result || duel_live_bytes(0)) return -1;
    if (scene_request_matches(3,1,3,0x021ca1fc)) return 3;
    if (scene_request_matches(2,-1,2,0x0229ad88)) return 2;
    return -1;
}
extern int FS_OpenFile(void *,const void *);
int LocalizedFile_Open(void *file,const char *path) { return FS_OpenFile(file,path); }

/* Test-only observation through byte copies. The visible prefixes consist
 * exclusively of EUR scalar words before the widened native pointers. */
static unsigned inspect_word(const unsigned char *p,unsigned offset) {
    unsigned r;
    memcpy(&r,p+offset,4);
    return r;
}
void trace_duel_boot(int tick) {
    extern unsigned char data_ov002_022d0f2c[],gObject3dState[],data_02194340[],gScriptShared[];
    extern unsigned duel_texture_word(unsigned);
    extern char data_02102aa0[4];
    fprintf(stderr,"boot %d %u %u %u %u %u %u %u",tick,inspect_word(gSharedState,0x38),
        inspect_word((const unsigned char *)data_02102aa0,0),inspect_word(data_ov002_022d0f2c,0),
        inspect_word(gObject3dState,12),inspect_word(data_02194340,20),inspect_word(data_02194340,36),
        inspect_word(gScriptShared,0x10b0));
    for(unsigned i=0;i<9;i++)
        fprintf(stderr," %u",duel_texture_word(i));
    fputc('\n',stderr);
}
