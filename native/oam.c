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
static u16 owners[2][128], affineOwners[2][32];
static u16 nextOwner;

/* The EUR SDK checks both endpoints, then passes (last-first)*2 bytes
 * to MIi_CpuClear16. A one-entry allocation therefore marks no entries. */
static int all_free(const u16 *table, unsigned first, unsigned last) {
    for (unsigned i=first;i<=last;i++)
        if (table[i]!=0xffff) return 0;
    return 1;
}
static void reserve(u16 *table, unsigned first, unsigned last, u16 id) {
    for (unsigned i=first;i<last;i++) table[i]=id;
}
void NNS_G2dInitOamManagerModule(void) {
    /* EUR initializes every halfword before either transfer mode runs. */
    for (unsigned s=0;s<2;s++)
        for (unsigned i=0;i<128;i++)
            pending[s][i]=(Sprite){0x00c000c0,0xc0,0xc0};
    memset(owners,0xff,sizeof owners);
    memset(affineOwners,0xff,sizeof affineOwners);
    memset(host_obj_queued,0,sizeof host_obj_queued);
    memset(host_obj_shown,0,sizeof host_obj_shown);
}
int NNS_G2dGetNewOamManagerInstance(void *mem,u16 first,u16 count,u16 af,u16 ac,int screen) {
    if ((unsigned)screen>=2 || !count || first+count>128 || af+ac>32) return 0;
    SpriteManager *m=mem;
    u16 last=first+count-1;
    if (!all_free(owners[screen],first,last)) return 0;
    m->oam.id=nextOwner++;
    m->oam.sprites.from=m->oam.sprites.current=first;
    m->oam.sprites.to=last;
    reserve(owners[screen],first,last,m->oam.id);
    /* Slot reservations persist even if the second allocation fails. */
    if (ac) {
        u16 end=af+ac-1;
        if (!all_free(affineOwners[screen],af,end)) return 0;
        m->oam.matrices.from=m->oam.matrices.current=af;
        m->oam.matrices.to=end;
        reserve(affineOwners[screen],af,end,m->oam.id);
    } else {
        m->oam.matrices.from=m->oam.matrices.current=32;
        m->oam.matrices.to=0;
    }
    m->oam.copyWholeRange=0;
    m->oam.index=screen;
    return 1;
}
int G2d_ReserveSpriteSlots(SpriteManager *m,u16 first,u16 count,int screen) {
    if (!NNS_G2dGetNewOamManagerInstance(m,first,count,first>>2,count>>2,screen))
        return 0;
    m->oam.copyWholeRange=1;
    return 1;
}
#ifdef GX_DIRECT
int NNS_G2dGetOamManagerOamCapacity(void *manager) {
    SpriteManager *m = manager;
#else
int NNS_G2dGetOamManagerOamCapacity(SpriteManager *m) {
#endif
    if (m->oam.sprites.from>m->oam.sprites.to || m->oam.sprites.current>m->oam.sprites.to+1) return 0;
    return m->oam.sprites.to + 1 - m->oam.sprites.current;
}
int NNS_G2dEntryOamManagerOam(void *mem,const void *data,int count) {
    SpriteManager *m=mem;
    if (count<0 || count>NNS_G2dGetOamManagerOamCapacity(m)) return 0;
    for (int i=0;i<count;i++) {
        Sprite *dst=&pending[m->oam.index][m->oam.sprites.current++];
        // The fourth halfword belongs to the affine matrix, not the sprite.
        memcpy(dst,(const unsigned char *)data+i*8,6);
    }
    return 1;
}
u16 NNS_G2dEntryOamManagerAffine(void *mem,const void *matrix) {
    SpriteManager *m=mem;
    if (m->oam.matrices.current>=32 || m->oam.matrices.current>m->oam.matrices.to) return 0xfffe;
    unsigned slot=m->oam.matrices.current++;
    int v[4];
    memcpy(v,matrix,sizeof v);
    for (int i=0;i<4;i++) pending[m->oam.index][4*slot+i].affine=(u16)(v[i]>>4);
    return slot;
}
void NNS_G2dApplyOamManagerToHW(void *mem) {
    SpriteManager *m=mem;
    int s=m->oam.index;
    host_obj_queued[s]=0;
    host_obj_shown[s]=m->oam.sprites.current;
    unsigned char *dest=host_oam+s*1024;
    if (m->oam.copyWholeRange) {
        memcpy(dest+m->oam.sprites.from*8,&pending[s][m->oam.sprites.from],(m->oam.sprites.to-m->oam.sprites.from+1)*8);
        return;
    }
    /* The duel transfers attributes and affine slots separately. Transfer
     * the reserved range, including matrices retained across frames. */
    for (unsigned i=m->oam.sprites.from;i<=m->oam.sprites.to;i++)
        memcpy(dest+i*8,&pending[s][i],6);
    for (unsigned i=4u*m->oam.matrices.from;i<4u*(m->oam.matrices.to+1);i++)
        memcpy(dest+i*8+6,&pending[s][i].affine,2);
}
void NNS_G2dResetOamManagerBuffer(void *mem) {
    SpriteManager *m=mem;
    for (unsigned i=m->oam.sprites.from;i<=m->oam.sprites.to;i++) {
        Sprite *entry=&pending[m->oam.index][i];
        /* Fill32(0xc0) in whole mode. Otherwise clear only attribute 0. */
        if (m->oam.copyWholeRange) *entry=(Sprite){0xc0,0xc0,0};
        else entry->attr01=(entry->attr01 & 0xffff0000u) | 0xc0;
    }
    m->oam.sprites.current=m->oam.sprites.from;
    m->oam.matrices.current=m->oam.matrices.from;
}
