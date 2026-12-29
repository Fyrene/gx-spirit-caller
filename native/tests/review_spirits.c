#include "map_schedule.h"
#include "save/game_save.h"
#include "card.h"
#include "card_storage.h"
extern char *Duelist_GetNameVariant(int,int);
extern void GameText_Load(int), GameText_Free(void);
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"spirits:%d %s\n",__LINE__,#x); return 1; } } while (0)
extern int SysWork_CanSleep(void), Duelist_GetPerson(int);
static unsigned char save[PC_SAVE_BYTES], after[PC_SAVE_BYTES];
static void word(int off, unsigned value) { memcpy(save+off,&value,4); }
int main(int argc, char **argv) {
    unsigned spot;
    int tables[6][3];
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(card_main_data(0x020b59ec,tables,sizeof tables));
    CHECK(card_main_data(0x020c59ec,&spot,4) && spot==0x12d60a);
    pc_save_snapshot(save);
    for (int i=0;i<86;i++) word(12+24*i+8,0xdead0000u+2*i+1);
    pc_restore_snapshot(save);
    for (int id=1;id<=95;id++)
        CHECK(Duelist_GetMapPlace(id)==2*Duelist_GetPerson(id)-1);
    int hits=0;
    for (unsigned ch=1;ch<=45;ch++) for (unsigned part=0;part<16;part++) {
        word(12+0x91c,ch);
        word(12+0x920,part);
        pc_restore_snapshot(save);
        for (unsigned id=1;id<=95;id++) {
            DuelistSpot *p=DuelistSpot_Find(id);
            CHECK(!!p==((spot&0xfffff)==(ch|(part<<8)|(id<<12))));
            if (p) {
                CHECK(p->spot==((spot>>20)&15));
                ++hits;
            }
        }
    }
    CHECK(hits==1);
    for (unsigned t=0;t<256;t++) for (unsigned flags=0;flags<256;flags++) {
        save[12+0x8d2]=t;
        save[12+0x903]=flags;
        pc_restore_snapshot(save);
        CHECK(SysWork_CanSleep()==(t>=0xc0 && !(flags&1)));
    }
    for (unsigned bit=0;bit<32;bit++) for (int invert=0;invert<2;invert++) {
        unsigned mask=(1u<<bit)^(invert ? ~0u : 0u);
        word(0xa74,mask);
        pc_restore_snapshot(save);
        for (int i=0;i<18;i++) CHECK((unsigned)Spirit_IsObtained(0x4c+i)==(mask&(1u<<i)));
    }
    const int row[16]={-1,-1,-1,-1,0,1,1,-1,2,-1,3,5,-1,-1,4,4};
    for (unsigned active=0;active<=16;active++) for (int phase=0;phase<3;phase++) {
        word(0xa64,0xfe0fffffu|(active<<20));
        for (int i=0;i<16;i++) word(0xa80+8*i,0x55aa0000u+(i+phase)%3);
        pc_restore_snapshot(save);
        for (int i=0;i<16;i++) {
            int value=(i==5 || i==6) ? 4096 : 0;
            if (active==(unsigned)i+1 && row[i]>=0) value=tables[row[i]][(i+phase)%3];
            CHECK(Spirit_GetEffect(i)==value);
        }
        pc_save_snapshot(after);
        CHECK(!memcmp(save,after,sizeof save));
    }
    unsigned refs[18];
    char names[0x1c8];
    CHECK(card_main_data(0x020b5ae8,refs,sizeof refs));
    CHECK(card_main_data(0x020c5ab8,names,sizeof names));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    for (int lang=1;lang<=5;lang++) {
        gSave.language=lang;
        GameText_Load(lang);
        CHECK(cards.text && cards.offsets);
        for (int alt=0;alt<2;alt++) for (int id=1;id<=95;id++) {
            char *got=Duelist_GetNameVariant(id,alt);
            if (id>=76 && id<=93) {
                unsigned off=refs[id-76]-0x020c5ab8;
                CHECK(off<sizeof names && memchr(names+off,0,sizeof names-off));
                CHECK(!strcmp(got,names+off));
            } else {
                int index=0x578+100*alt+(id==94 ? 3 : id==95 ? 58 : id);
                CHECK(got==cards.text+cards.offsets[index]);
            }
        }
        GameText_Free();
    }
    puts("950 name selections OK");
    puts("95 locations, 68400 special spot checks, 65536 sleep states, 1152 masks, 816 effects OK");
    return 0;
}
