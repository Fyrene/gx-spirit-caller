static char *pending_name;
static int func_0201e7e4(CellAnimation *anim) { return anim->control.active; }
static void reset_anim(CellAnimation *anim) {
    anim->control.time=0;
    anim->control.active=1;
    NNS_G2dTickCellAnimation(anim,0);
}
#define func_0201e800(anim,n) reset_anim(anim)
#define func_0201e7ec(anim,n) ((anim)->control.active=(n))
extern int func_0201942c(int);
#include "build/portraits.inc"
extern int func_ov000_021b2324(unsigned *),func_ov000_021b2350(unsigned *),func_ov000_021b2384(int *);
static int set_actor(int *a) {
    unsigned i=a[0],id=a[1];
    if (i>=2 || !id || id>255) { fault=1; return 0; }
    struct Actor *p=people+i;
    struct Obj *obj=(struct Obj *)p;
    CellAnimation **bank=event_sprites(i+1,id,obj->xscale,obj->yscale);
    if (!bank) { fault=1; return 0; }
    memcpy(portraits[i],bank,18*sizeof(*bank));
    obj->id=id;
    p->active=1;
    return 1;
}
static int set_expression(int *a) {
    if ((unsigned)a[0]>=2 || (unsigned)a[1]>=6) { fault=1; return 0; }
    return func_ov000_021b2324((unsigned *)a);
}
static int move_actor(int *a) {
    if ((unsigned)a[0]>=2 || (unsigned)(a[1]+512)>1024 || (unsigned)(a[2]+512)>1024 ||
        (unsigned)a[3]>255) { fault=1; return 0; }
    return func_ov000_021b2350((unsigned *)a);
}
static int wait_actor(int *a) {
    if ((unsigned)*a>=2) { fault=1; return 0; }
    return func_ov000_021b2384(a);
}
extern int func_ov000_021b2104(int *),func_ov000_021b215c(int *);
static int name_pending;
void func_ov000_021adc50(char *name) {
    pending_name=name;
    name_pending=1;
}
// Special IDs 76..93 use a separate ARM9 string table, not GAME text.
struct { char *v[18]; } gSpiritDuelistNames;
static int name_entry(int *a) {
    if (a[0]<-1 || a[0]>95 || (a[0]>=76 && a[0]<=93)) { fault=1; return 0; }
    return func_ov000_021b2104(a);
}
static int draw_name(int *a) {
    if (a[0]<1 || a[0]>3611) { fault=1; return 0; }
    return func_ov000_021b215c(a);
}
