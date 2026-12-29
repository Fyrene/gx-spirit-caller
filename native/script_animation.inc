/* Validate the offsets used by each EUR loader then check its returned
 * pointer graph. The range checks also guard the runtime readers. */
#include <stddef.h>
extern void Memory_FreeBlock(void *);
#if ANIM_pose
void *open_pose(char *p,size_t n) {
    if(n<sizeof(Src13)) return 0;
    Src13 *s=(Src13 *)p;
    if((unsigned)s->f20>=n || (unsigned)s->f28>=n || (unsigned)s->f30>=n ||
       (unsigned)s->f38>=n) return 0;
    return Object3d_CreateNodeAnimation(s);
}
int check_pose(char *p,size_t n) {
    Src13 *s=(Src13 *)p;
    Dst13 *d=open_pose(p,n);
    if(!d) return 0;
    int ok=d->f4==p+s->f20 && d->f8==p+s->f28 && d->fc==p+s->f30 &&
        d->f14==p+s->f38 && d->f0==s->f18 && d->f10==s->f34;
    Memory_FreeBlock(d);
    return ok;
}
#else
#if ANIM_texture
_Static_assert(sizeof(DiskEntry)==12 && sizeof(DiskItem)==16,"disk strides");
#define Record DiskEntry
#define ItemRecord DiskItem
#define ITEMS 5
#define OPEN_ANIM open_texture
#define CHECK_ANIM check_texture
#define OPEN Object3d_CreateMatrixTracks
#define OWNER Result
#elif ANIM_material
_Static_assert(sizeof(Record)==16 && sizeof(ItemRecord)==8,"disk strides");
#define ITEMS 13
#define OPEN_ANIM open_material
#define CHECK_ANIM check_material
#define OPEN Object3d_CreateColourTracks
#define OWNER List
#else
_Static_assert(sizeof(Record)==24,"disk stride");
#define OPEN_ANIM open_color
#define CHECK_ANIM check_color
#define OPEN Object3d_CreateTextureTracks
#define OWNER List
#endif

void *OPEN_ANIM(char *p,size_t n) {
    if(n<sizeof(Header)) return 0;
    Header *h=(Header *)p;
    if((unsigned)h->offset>n || (h->offset&3) ||
        (unsigned)h->count>(n-h->offset)/sizeof(Record)) return 0;
    Record *r=(Record *)(p+h->offset);
    for(int i=0;i<h->count;i++) {
#if ANIM_color
        if(r[i].kind && ((unsigned)r[i].x>=n || (unsigned)r[i].y>=n ||
                         (unsigned)r[i].z>=n)) return 0;
#else
#if ANIM_material
        if(!r[i].kind) continue;
#endif
        unsigned off=r[i].offset;
        if(off>n || (off&3) || n-off<ITEMS*sizeof(ItemRecord)) return 0;
        ItemRecord *v=(ItemRecord *)(p+off);
        for(int j=0;j<ITEMS;j++) {
#if ANIM_texture
            if((unsigned)v[j].a>=n || (unsigned)v[j].b>=n) return 0;
#else
            if((unsigned)v[j].offset>=n) return 0;
#endif
        }
#endif
    }
    return OPEN(h);
}
int CHECK_ANIM(char *p,size_t n) {
    OWNER *o=OPEN_ANIM(p,n);
    if(!o) return 0;
    Header *h=(Header *)p;
    Record *r=(Record *)(p+h->offset);
    int ok=o->count==h->count;
    for(int i=0;i<o->count;i++) {
#if ANIM_color
        Entry *e=o->items[i];
        ok &= e->kind==r[i].kind;
        if(e->kind) ok &= e->x==p+r[i].x && e->y==p+r[i].y && e->z==p+r[i].z;
#else
        Entry *e=o->entries[i];
        for(int j=0;j<ITEMS;j++) {
            Item *d=e->items[j];
#if ANIM_material
            ok &= e->kind==r[i].kind;
            if(r[i].kind) {
                ItemRecord *v=(ItemRecord *)(p+r[i].offset)+j;
                ok &= d->data==p+v->offset && d->a==v->a && d->b==v->b;
            }
#else
            ItemRecord *v=(ItemRecord *)(p+r[i].offset)+j;
            ok &= d->a==p+v->a && d->b==p+v->b && d->value==v->value;
#endif
            Memory_FreeBlock(d);
        }
        Memory_FreeBlock(e->items);
#endif
        Memory_FreeBlock(e);
    }
#if ANIM_color
    Memory_FreeBlock(o->items);
#else
    Memory_FreeBlock(o->entries);
#endif
    Memory_FreeBlock(o);
    return ok;
}
#endif
