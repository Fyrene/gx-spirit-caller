/* Private EUR slot lookup. These four tables use the original 24-byte
 * records, not the wider C CardEffect layout. Only fitsSlot is projected. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fit_handler.h"
#include "build/fit-bindings.h"
/* Other C users own widened CardEffect tables. Do not let those
 * providers satisfy the packed lookup or export their addresses here. */
#define func_ov002_02257464 packed_effect_lookup
#define data_ov002_022c357c packed_spell
#define data_ov002_022c08c4 packed_monster
#define data_ov002_022be1ac packed_other
#define data_ov002_022bf3c4 packed_last
#include "../src/overlay002/func_ov002_02257464.c"
_Static_assert(sizeof(Record)==24 && sizeof(Query)==4,"EUR query prefix");
extern int native_Ov002_FitsSlotDesertSunlight(void *,int,int);
extern int native_Ov002_FitsSlotMindHaxorz(void *,int,int);
extern int func_ov002_021ec094(void *,int,int);
extern int native_Ov002_FitsSlotBlastHeldByATribute(void *,int,int);
Record data_ov002_022c357c[812],data_ov002_022c08c4[477];
Record data_ov002_022be1ac[193],data_ov002_022bf3c4[224];
static NativeFit handlers[1706];
static Record *const tables[]={data_ov002_022c357c,data_ov002_022c08c4,
                               data_ov002_022be1ac,data_ov002_022bf3c4};
static const int counts[]={812,477,193,224};
static int ready;
int init_fit_tables(void) {
    ready=0;
    FILE *f=fopen("build/fit-tables.bin","rb");
    if (!f) return 0;
    int ok=1;
    for (int i=0;i<4;i++)
        if (fread(tables[i],sizeof(Record),counts[i],f)!=(size_t)counts[i]) ok=0;
    if (fgetc(f)!=EOF) ok=0;
    fclose(f);
    if (!ok) return 0;
    unsigned n=0;
    for (int i=0;i<4;i++) for (int j=0;j<counts[i];j++,n++) {
        Record *r=&tables[i][j];
        Query q={.id=r->id,.type=i};
        if (func_ov002_02257464(&q)!=r) return 0;
        handlers[n].card=r->id;
        switch (r->fields[1]) {
        case ADDR_Ov002_FitsSlotDesertSunlight: handlers[n].fitsSlot=native_Ov002_FitsSlotDesertSunlight; break;
        case ADDR_Ov002_FitsSlotMindHaxorz: handlers[n].fitsSlot=native_Ov002_FitsSlotMindHaxorz; break;
        case ADDR_func_ov002_021ec094: handlers[n].fitsSlot=func_ov002_021ec094; break;
        case ADDR_Ov002_FitsSlotBlastHeldByATribute: handlers[n].fitsSlot=native_Ov002_FitsSlotBlastHeldByATribute; break;
        default: handlers[n].fitsSlot=NULL; break;
        }
    }
    ready=1;
    return 1;
}
const NativeFit *native_fit_handler(void *p) {
    Query q;
    if (!ready || !p) abort();
    memcpy(&q,p,sizeof q);
    Record *r=func_ov002_02257464(&q);
    if (!r) return NULL;
    unsigned table=q.type==2 && q.subtype==0x23 ? 0 : q.type;
    size_t offset=r-tables[table];
    for (unsigned i=0;i<table;i++) offset+=counts[i];
    const NativeFit *fit=&handlers[offset];
    if (fit->card!=q.id || (r->fields[1] && !fit->fitsSlot)) {
        fprintf(stderr,"Unsupported EUR slot callback %08x for card %u\n",r->fields[1],r->id);
        abort();
    }
    return fit;
}
