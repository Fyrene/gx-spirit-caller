/* Public ownership boundary. Use disk strides in fixtures, native typed
 * objects for all pointer walks. Borrowed keys must never be freed. */
#include "animation_loader.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
static int playback(void) {
    for (unsigned n=0;n<=256;n++) {
        unsigned char *ptr[]={(void *)Object3d_AllocColourStates(n),(void *)Object3d_AllocMatrixStates(n),
                              (void *)Object3d_AllocTextureStates(n),(void *)Object3d_AllocVisibilityStates(n)};
        const unsigned strides[]={0x38,0x18,8,8};
        for (int k=0;k<4;k++) {
            size_t bytes=n*strides[k];
            CHECK(ptr[k] && (uintptr_t)ptr[k]%8==0);
            CHECK(duel_block_length(ptr[k])==(n?bytes:4));
            for (size_t j=0;j<bytes;j++) CHECK(!ptr[k][j]);
            memset(ptr[k],0xa0+k,bytes);
        }
        for (int k=3;k>=0;k--) {
            for (size_t j=0;j<n*strides[k];j++) CHECK(ptr[k][j]==0xa0+k);
            Memory_FreeBlock(ptr[k]);
        }
        CHECK(!duel_live_bytes(0));
    }
    return 0;
}
static int nested(void) {
    /* Four distinct media types sharing just one backing allocation.
     * Each table has three rows, with independent second and last entries. */
    unsigned *raw=Memory_AllocForGroup(4096,8,0);
    memset(raw,0,4096);
    for (int m=0;m<4;m++) {
        unsigned *h=raw+m*256;
        memcpy(h,m==1?"YITA":"YIMA",4);
        h[1]=(m==0?0x9f67u:0x9f68u)<<16;
        h[6]=3;
        h[7]=32;
        for (unsigned i=0;i<3;i++) {
            unsigned off=128+i*128;
            unsigned *items=h+off/4;
            if (m<2) {
                unsigned stride=m==0?4:3;
                unsigned *entry=h+8+i*stride;
                entry[0]=1;
                entry[stride-1]=off;
                for (unsigned j=0;j<(m==0?13u:5u);j++) {
                    if (m==0) {
                        items[2*j]=0x10001;
                        items[2*j+1]=off+104+j;
                    } else {
                        items[4*j]=1;
                        items[4*j+2]=off+80+j;
                        items[4*j+3]=off+96+j*2;
                    }
                }
            } else {
                unsigned *entry=h+8+i*(m==2?6:4);
                entry[0]=1;
                entry[1]=0x20001;
                entry[2]=off;
                entry[3]=off+4;
                if (m==2) entry[4]=off+8;
            }
        }
    }
    unsigned snapshot[1024];
    memcpy(snapshot,raw,sizeof snapshot);
    TileData *a=open_material(raw,1024);
    AnimData *b=open_texture(raw+256,1024);
    TrackDataA *c=open_color(raw+512,1024);
    TrackDataB *d=open_visibility(raw+768,1024);
    CHECK(a && b && c && d && a->count==3 && b->count==3 && c->count==3 && d->count==3);
    for (unsigned i=0;i<3;i++) {
        char *base=(char *)raw+128+i*128;
        for (unsigned j=0;j<13;j++) CHECK(a->groups[i]->cells[j]->data==base+104+j);
        for (unsigned j=0;j<5;j++) {
            Anim *anim=b->groups[i]->anims[j];
            CHECK(anim->values==base+1024+80+j && (char *)anim->lengths==base+1024+96+2*j);
        }
        CHECK(c->tracks[i]->pad8==base+2048 && c->tracks[i]->padc==base+2052);
        CHECK((char *)c->tracks[i]->lengths==base+2056);
        CHECK(d->tracks[i]->pad8==base+3072 && (char *)d->tracks[i]->lengths==base+3076);
    }
    /* Retain a last child independently to verify one release, and leave
     * an empty child slot of each type as allowed by the EUR cleanup. */
    void *last[]={a->groups[2]->cells[12],b->groups[2]->anims[4],c->tracks[2],d->tracks[2]};
    for (int i=0;i<4;i++) duel_retain(last[i]);
    Memory_FreeBlock(a->groups[1]->cells[1]);
    a->groups[1]->cells[1]=NULL;
    Memory_FreeBlock(b->groups[1]->anims[1]);
    b->groups[1]->anims[1]=NULL;
    Memory_FreeBlock(c->tracks[1]);
    c->tracks[1]=NULL;
    Memory_FreeBlock(d->tracks[1]);
    d->tracks[1]=NULL;
    CHECK(Object3d_FreeColourTracks(a) && Object3d_FreeVisibilityTracks(d) && Object3d_FreeTextureTracks(c) && Object3d_FreeMatrixTracks(b));
    CHECK(!Object3d_FreeColourTracks(NULL) && !Object3d_FreeVisibilityTracks(NULL) && !Object3d_FreeTextureTracks(NULL) && !Object3d_FreeMatrixTracks(NULL));
    for (int i=0;i<4;i++) Memory_FreeBlock(last[i]);
    CHECK(duel_live_bytes(0)==4096 && !memcmp(raw,snapshot,sizeof snapshot));
    Memory_FreeBlock(raw);
    CHECK(!duel_live_bytes(0));
    return 0;
}
int main(void) {
    CHECK(!playback() && !nested());
    puts("1028 cursor allocations and 4 shared-buffer track trees released");
    return 0;
}
