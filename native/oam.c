#ifdef GX_DIRECT
#include "game/scene2d.h"
#include <string.h>
extern unsigned char host_oam[2048];
#else
#include "host2d.h"
#endif
#include <limits.h>

_Static_assert(sizeof(SpriteManager)==28 && sizeof(Sprite)==8,"OAM ABI");
int host_obj_shown[2],host_obj_queued[2];
static Sprite pending[2][128];
void NNS_G2dInitOamManagerModule(void) {
    /* EUR initializes every halfword before either transfer mode runs. */
    for (unsigned s=0;s<2;s++)
        for (unsigned i=0;i<128;i++)
            pending[s][i]=(Sprite){0x00c000c0,0xc0,0xc0};
    memset(host_obj_queued,0,sizeof host_obj_queued);
    memset(host_obj_shown,0,sizeof host_obj_shown);
}
int NNS_G2dGetNewOamManagerInstance(void *mem,u16 first,u16 count,u16 af,u16 ac,int screen) {
    if ((unsigned)screen>=2 || !count || first+count>128 || af+ac>32) return 0;
    if (!ac) af=32;
    SpriteManager *m=mem;
    *m=(SpriteManager){.screen=screen,.first=first,.next=first,.last=first+count-1,
        .firstAffine=af,.nextAffine=af,.lastAffine=ac ? af+ac-1 : 0};
    return 1;
}
int func_0207f138(SpriteManager *m,u16 first,u16 count,int screen) {
    if (!NNS_G2dGetNewOamManagerInstance(m,first,count,first>>2,count>>2,screen))
        return 0;
    m->copyWhole=1;
    return 1;
}
#ifdef GX_DIRECT
int NNS_G2dGetOamManagerOamCapacity(void *manager) {
    SpriteManager *m = manager;
#else
int NNS_G2dGetOamManagerOamCapacity(SpriteManager *m) {
#endif
    if (m->first>m->last || m->next>m->last+1) return 0;
    return m->last + 1 - m->next;
}
int NNS_G2dEntryOamManagerOam(void *mem,const void *data,int count) {
    SpriteManager *m=mem;
    if (count<0 || count>NNS_G2dGetOamManagerOamCapacity(m)) return 0;
    for (int i=0;i<count;i++) {
        Sprite *dst=&pending[m->screen][m->next++];
        // The fourth halfword belongs to the affine matrix, not the sprite.
        memcpy(dst,(const unsigned char *)data+i*8,6);
    }
    return 1;
}
u16 NNS_G2dEntryOamManagerAffine(void *mem,const void *matrix) {
    SpriteManager *m=mem;
    if (m->nextAffine>=32 || m->nextAffine>m->lastAffine) return 0xfffe;
    unsigned slot=m->nextAffine++;
    int v[4];
    memcpy(v,matrix,sizeof v);
    for (int i=0;i<4;i++) pending[m->screen][4*slot+i].affine=(u16)(v[i]>>4);
    return slot;
}
void NNS_G2dApplyOamManagerToHW(void *mem) {
    SpriteManager *m=mem;
    int s=m->screen;
    host_obj_queued[s]=0;
    host_obj_shown[s]=m->next;
    unsigned char *dest=host_oam+s*1024;
    if (m->copyWhole) {
        memcpy(dest+m->first*8,&pending[s][m->first],(m->last-m->first+1)*8);
        return;
    }
    /* The duel transfers attributes and affine slots separately. Transfer
     * the reserved range, including matrices retained across frames. */
    for (unsigned i=m->first;i<=m->last;i++)
        memcpy(dest+i*8,&pending[s][i],6);
    for (unsigned i=4u*m->firstAffine;i<4u*(m->lastAffine+1);i++)
        memcpy(dest+i*8+6,&pending[s][i].affine,2);
}
void NNS_G2dResetOamManagerBuffer(void *mem) {
    SpriteManager *m=mem;
    for (unsigned i=m->first;i<=m->last;i++) {
        Sprite *entry=&pending[m->screen][i];
        /* Fill32(0xc0) in whole mode. Otherwise clear only attribute 0. */
        if (m->copyWhole) *entry=(Sprite){0xc0,0xc0,0};
        else entry->attr01=(entry->attr01 & 0xffff0000u) | 0xc0;
    }
    m->next=m->first;
    m->nextAffine=m->firstAffine;
}
