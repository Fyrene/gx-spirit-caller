/* Private EUR slot lookup. These four tables use the original 24-byte
 * records, not the wider C CardEffect layout. Only fitsSlot is projected. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fit_handler.h"
#include "build/fit-bindings.h"
/* Other C users own widened CardEffect tables. Do not let those
 * providers satisfy the packed lookup or export their addresses here. */
#define Ov002_FindEffectRecord packed_effect_lookup
#define gOv002_Category0Effects packed_spell
#define gOv002_Category1EffectRecords packed_monster
#define gOv002_Category2EffectRecords packed_other
#define gOv002_PlayerStartedEffects packed_last
#include "../src/overlay002/Ov002_FindEffectRecord.c"
_Static_assert(sizeof(Record)==24 && sizeof(Query)==4,"EUR query prefix");
extern int native_Ov002_FitsSlotDesertSunlight(void *,int,int);
extern int native_Ov002_FitsSlotMindHaxorz(void *,int,int);
extern int Ov002_FitsSlotTargetableFaceUpMonster(void *,int,int);
extern int native_Ov002_FitsSlotBlastHeldByATribute(void *,int,int);
Record gOv002_Category0Effects[812],gOv002_Category1EffectRecords[477];
Record gOv002_Category2EffectRecords[193],gOv002_PlayerStartedEffects[224];
static NativeFit handlers[1706];
static Record *const tables[]={gOv002_Category0Effects,gOv002_Category1EffectRecords,
                               gOv002_Category2EffectRecords,gOv002_PlayerStartedEffects};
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
        if (Ov002_FindEffectRecord(&q)!=r) return 0;
        handlers[n].card=r->id;
        switch (r->fields[1]) {
        case ADDR_Ov002_FitsSlotDesertSunlight: handlers[n].fitsSlot=native_Ov002_FitsSlotDesertSunlight; break;
        case ADDR_Ov002_FitsSlotMindHaxorz: handlers[n].fitsSlot=native_Ov002_FitsSlotMindHaxorz; break;
        case ADDR_func_ov002_021ec094: handlers[n].fitsSlot=Ov002_FitsSlotTargetableFaceUpMonster; break;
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
    Record *r=Ov002_FindEffectRecord(&q);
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
