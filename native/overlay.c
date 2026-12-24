// Code is linked statically. Keep the game's overlay request, unload and
// selection logic. Only sizes and IDs are carried over from the ARM images.
#include "card.h"
#include <stdio.h>
#include <stdint.h>
#include "build/overlay.inc"
enum { BANKS=24 };
Pair data_020c3e84[BANKS];
Kind data_020c3e88[BANKS];
static struct { unsigned packed,size; } images[BANKS];
extern void func_020071c4(void);
extern void func_020071a4(int,int,int);
int overlay_open(void) {
    FILE *f=fopen("banks.bin","rb");
    if (!f) return 0;
    int ok=1;
    for (int i=0;i<BANKS && ok;i++) {
        Pair *p=data_020c3e84+i;
        ok=fread(p,sizeof *p,1,f)==1 && (unsigned)p->id<BANKS &&
            fread(images+p->id,sizeof *images,1,f)==1 &&
            images[p->id].packed && images[p->id].packed<=images[p->id].size && images[p->id].size<=0x400000;
        data_020c3e88[i].w=p->w;
    }
    ok=ok && fgetc(f)==EOF;
    fclose(f);
    data_02104f1c.ovl0=data_02104f1c.ovl1=-1;
    return ok;
}
// Native allocations are process-owned. No ARM executable data, DS heap,
// interrupt handlers, or instruction cache are installed by this loader.
void FS_SetDefaultDMA(int n) { (void)n; }
int FS_UnloadOverlay(int cpu,int id) { (void)cpu;(void)id; return 1; }
void DC_StoreAll(void) {}
void func_020067f8(void) {}
void func_02006918(void) {}
void func_020057dc(void) {}
int func_02038b94(int id) {
    if (id!=0 && id!=5 && id!=14 && id!=11 && id!=18) {
#ifdef GX_MAP_QUEUE
        extern int janken_bound(void);
        if (id==2) {
            extern int duel_bound(void);
            if (images[id].packed!=657252 || images[id].size!=1191520 ||
                data_02104f1c.cur0!=2 || data_02104f1c.cur1!=-1 || !duel_bound()) return 0;
        } else if (id==3) {
            if (images[id].packed!=13124 || images[id].size!=22880 ||
                data_02104f1c.cur0!=3 || data_02104f1c.cur1!=1 || !janken_bound()) return 0;
        } else {
            extern int room_loader_bound(void);
            if (id!=12 || images[12].packed!=6760 || images[12].size!=10560 ||
                data_02104f1c.cur0!=12 || data_02104f1c.cur1!=1 || !room_loader_bound()) return 0;
        }
#else
        return 0;
#endif
    }
    card_open_cost(images[id].packed);
    for (unsigned n=0;n<images[id].packed;n+=512) card_sector_cost();
    if (images[id].packed!=images[id].size) card_expand_cost(images[id].size);
    return 1;
}
static int loading;
void overlay_request(int a,int b,int flags) {
    if ((unsigned)a>=BANKS || (b!=-1 && (unsigned)b>=BANKS)) { loading=-1; return; }
    func_020071a4(a,b,flags);
    loading=0;
}
int overlay_ready(void) {
    if (loading<0) return -1;
    if (data_02104f1c.pending) {
        int bootstrap=!data_02104f1c.loaded;
        if (!bootstrap) { card_next_overlay(); card_begin_batch(); }
        func_020071c4();
        if (!data_02104f1c.loaded) return -1;
        if (!bootstrap) {
            card_submit();
            loading=1;
            return 0;
        }
    }
    if (loading && !card_complete()) return 0;
    loading=0;
    return data_02104f1c.loaded;
}
