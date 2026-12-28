/* Offsets are those of the raw EUR event work area. No host model of the
 * dispatch callbacks is used. Work only with the solo selection state. */
#include "game/ov002_selection.h"
extern int func_ov002_021e71a4(void),func_ov002_021e72a8(void),func_ov002_021e7418(void);
extern void func_ov002_021e2e80(int,u32,int,u32);
_Static_assert(sizeof(Ov002Selection)==28 && offsetof(LegacyEvents,secondary_count)==0x480 &&
    offsetof(LegacyEvents,primary_count)==0x490 && offsetof(LegacyEvents,chain_active)==0x598 &&
    offsetof(LegacyEvents,chain_step)==0x59c && offsetof(LegacyEvents,resolving)==0x5a0 &&
    offsetof(LegacyEvents,reactions.running)==0x688,"EUR response views");

static void seed_rows(LegacyEvents *e,unsigned n){
    *e=(LegacyEvents){.primary_count=n,.chain_step=17,.secondary_count=9,
                      .depth=0,.pending=7,.owner_handle=0x4512,.list_start=127};
    for(unsigned i=0;i<48;i++){
        memset(e->entries+i,0xa0+i,24);
        e->entries[i].id=4507;
    }
}

static int chain_rows(void){
    LegacyEvents *e=&data_ov002_022ce288;
    LegacyEvents expected;
    unsigned selected=0;
    for(unsigned n=0;n<=48;n++){
        seed_rows(e,n);
        expected=*e;
        unsigned moved=n<16?n:16, consumed=n<16?n:15;
        /* First write the secondary window. The subsequent shift reads
         * that modified window when n > 32. */
        unsigned char *base=(unsigned char *)&expected;
        memcpy(base+768,base,24*moved);
        memmove(base,base+24*consumed,24*(n-consumed));
        expected.primary_count=n-consumed;
        expected.secondary_count=moved;
        expected.chain_step=0;
        expected.chain_active=n!=0;
        CHECK(func_ov002_021e71a4()==1 && !memcmp(e,&expected,sizeof expected));
    }
    const u16 ids[]={0x12fd,0x1300,0x1517,0x1932,0x1a38,0x1b06};
    /* No assertion about reachability or the selective path above 32. */
    for(unsigned n=0;n<=32;n++) for(unsigned first=0;first<=n;first++){
        seed_rows(e,n);
        if(first<n) e->entries[first].id=ids[first%6];
        if(first+1<n) e->entries[n-1].id=ids[(first+1)%6];
        expected=*e;
        expected.chain_active=expected.secondary_count=first<n;
        expected.chain_step=0;
        if(first<n){
            unsigned char *base=(unsigned char *)&expected;
            memcpy(base+768,base+24*first,24);
            memmove(base+24*first,base+24*(first+1),24*(n-first-1));
            expected.primary_count--;
        }
        CHECK(func_ov002_021e72a8()==1 && !memcmp(e,&expected,sizeof expected));
        selected++;
    }
    for(unsigned step=0;step<256;step++) for(unsigned n=0;n<=32;n+=8){
        seed_rows(e,n);
        expected=*e;
        if(step<=2 && n) expected.secondary_count=expected.chain_step=0;
        Ov002Selection *s=&data_ov002_022cd300;
        memset(s,0x5a,sizeof *s);
        ((unsigned char *)s)[25]=step;
        Ov002Selection want=*s;
        if(step<5) ((unsigned char *)&want)[25]=5;
        CHECK(!func_ov002_021e7418());
        CHECK(!memcmp(&want,s,sizeof want) && !memcmp(e,&expected,sizeof expected));
    }
    data_ov002_022cd300=(Ov002Selection){0};
    *e=(LegacyEvents){0};
    printf("49 bulk, %u selective, 1280 response rows\n",selected);
    return 0;
}
