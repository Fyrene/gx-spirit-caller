#include "request/request.h"
#include "links/slot_selection.h"
#include "prompt_text.h"
#include "game/scene2d.h"
#include "card_storage.h"
#include "card_readers.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"providers:%d %s\n",__LINE__,#x); return 1; } } while (0)
extern int data_ov002_022cd744[];
extern PcFit Ov002_EffectFitsSlot,func_ov002_0225764c,func_ov002_022410f0;
#define FILTERS(F) F(022107b4) F(0221292c) F(02270184) F(02271710) F(022705f8) F(02270de8) \
                   F(02270fcc) F(022716a8) F(02271524) F(02271608) F(0227548c)
#define DECL(id) extern int func_ov002_##id(int,int,int);
FILTERS(DECL)
#define PAIR(id) {0x##id,func_ov002_##id},
static const struct { int addr; TargetFilter filter; } requests[]={FILTERS(PAIR)};
static const struct { int addr; PcFit *filter; } slots[]={
    {0x021f27b4,fit_func_ov002_021f27b4},{0x021f208c,fit_func_ov002_021f208c},
    {0x022575c8,Ov002_EffectFitsSlot},{0x0225764c,func_ov002_0225764c},
    {0x022410f0,func_ov002_022410f0}
};
#include "menu/menu.h"
#include "card_list_storage.h"
#include <stddef.h>

_Static_assert(offsetof(PcMenu,mode)==4 && offsetof(PcMenu,entries)==0x68 &&
               offsetof(PcMenu,scratch)==0x70 && offsetof(PcMenu,ids)==0x78,
               "two intervening 32-bit pointer slots widen on PC");
extern int func_ov002_021afc6c(int index);
static int menu_rows(void) {
    int entries[256], scratch[256], ids[256];
    PcMenu menu={.entries=entries, .scratch=scratch, .ids=ids};
    for (int i=0;i<256;i++) {
        entries[i]=255-i;
        scratch[i]=i;
        ids[i]=5000+i;
        data_ov002_022cdc88[i].id=4001+i;
        data_ov002_022ce088[i]=(i<<8)|(1+i%13);
    }
    for (int m=-78;m<=-74;m++) for (int i=0;i<256;i++) {
        menu.mode=m;
        int j=255-i, special=m>=-77 && m<=-75;
        CHECK(func_ov002_022abf88(&menu,i)==(special?5000+i:4001+j));
        CHECK(func_ov002_022abfc0(&menu,i)==(special?0:func_ov002_021afc6c(j)));
        CHECK(func_ov002_022abff4(&menu,i)==(special?0:1+j%13));
        CHECK(func_ov002_022ac028(&menu,i)==j);
    }
    puts("1280 duel menu rows across 5 modes OK");
    return 0;
}

static int callbacks(void) {
    for (unsigned i=0;i<sizeof requests/sizeof *requests;i++) {
        CHECK(pc_request_reference(requests[i].filter)==requests[i].addr);
        CHECK(pc_request_filter(7,requests[i].addr)==requests[i].filter);
        CHECK(!pc_request_filter(9,requests[i].addr));
        CHECK(!pc_request_filter(7,requests[i].addr+1));
    }
    Ov002Duel *d=&data_ov002_022cf16c;
    for (unsigned i=0;i<sizeof slots/sizeof *slots;i++) for (int p=0;p<2;p++) {
        data_ov002_022cd744[p]=0;
        Ov002_StartSlotSelection(p,4711,slots[i].filter);
        CHECK(d->selectionKind==8 && d->selectionPlayer==p && d->selectionCard==4711);
        CHECK(d->selectionFilter==slots[i].addr && pc_slot_filter(slots[i].addr)==slots[i].filter);
    }
    return 0;
}
static void expand(char *out,const char *fmt,char spec,const char *insert) {
    while (*fmt) {
        if (*fmt=='%' && fmt[1]==spec) {
            strcpy(out,insert);
            strcat(out,fmt+2);
            return;
        }
        *out++=*fmt++;
    }
    *out=0;
}
int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]) && !callbacks());
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    int baseline=duel_live_bytes(0);
    int ids[]={0x8c,0x45,0x143,0x13,0xd1,0xd2,0xd3};
    unsigned tests=0, counts=0;
    for (int lang=1;lang<=5;lang++) {
        gSave.language=lang;
        CardData_Load(lang);
        if (lang==1) CHECK(!menu_rows());
        char out[256],ref[768],second[256];
        for (int id=4000;id<4000+(int)(duel_block_length(cards.indices)/2);id++) {
            const char *name=Card_GetName(id);
            if (!*name) continue;
            for (unsigned j=0;j<sizeof ids/sizeof *ids;j++) {
                const char *fmt=DialogText_Get(ids[j]);
                CHECK(strlen(fmt)+strlen(name)<sizeof ref);
                expand(ref,fmt,'s',name);
                CHECK(strlen(ref)<sizeof out);
                pc_expand_text(out,fmt,"%s",name);
                CHECK(!strcmp(out,ref));
                if (ids[j]==0xd1) {
                    const char *next=Card_GetName(0x10bc);
                    CHECK(strlen(out)+strlen(next)<sizeof ref);
                    expand(ref,out,'s',next);
                    CHECK(strlen(ref)<sizeof second);
                    pc_expand_text(second,out,"%s",next);
                    CHECK(!strcmp(second,ref));
                }
                tests++;
            }
        }
        /* EUR 0229cde8 appends decimal remainders for nonnegative values.
         * Cover all phase counts and both graveyards, including neighbors. */
        static const int messages[]={0x119,0x37,0x11d,0x5a,0x4e,0x4c,0x116};
        for (unsigned j=0;j<sizeof messages/sizeof *messages;j++) {
            const char *fmt=DialogText_Get(messages[j]);
            CHECK(fmt && *fmt && strlen(fmt)+3<sizeof out);
            for (int n=0;n<=200;n++) {
                char digits[16]={0};
                int pos=15, v=n;
                do {
                    digits[--pos]=(char)('0'+v%10);
                    v/=10;
                } while (v);
                expand(ref,fmt,'d',digits+pos);
                pc_request_number(out,fmt,n);
                CHECK(!strcmp(out,ref));
                counts++;
            }
        }
        for (int i=0;i<3;i++) {
            const char *fmt=DialogText_Get(i==2 ? 0x9b : 2);
            CHECK(strlen(fmt)<255);
            expand(ref,fmt,'d',i==1 ? "3" : "2");
            pc_request_number(out,fmt,i==1 ? 3 : 2);
            CHECK(!strcmp(out,ref));
        }
        CardData_Free();
        CHECK(duel_live_bytes(0)==baseline);
    }
    CHECK(tests>10000 && counts==7035);
    printf("%u bounded number formats OK\n",counts);
    printf("11 filter IDs, 10 slot dispatches, 15 numbers and %u name formats OK\n",tests);
    return 0;
}
