#include "day/day.h"
#include "save/mail.h"
#include "save/game_save.h"
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"calendar:%d %s\n",__LINE__,#x); return 1; } } while (0)
extern void SysWork_AddDays(unsigned);
extern int SysWork_GetWeekdayAfter(int), SysWork_GetWeekday(void);
extern void SysWork_ResetShipPoints(void);
extern int SysWork_IsFirstShipDue(int), SysWork_CheckFirstShip(void), SysWork_IsSecondShipDue(int), SysWork_CheckSecondShip(void);
extern char *MapPlace_GetBits(void);

/* Frozen from src/main/SysWork_StartNewDay.c starting at TimerEntry.
 * Both versions use the same live system work, mailbox and pack routines. */
static unsigned char *image(void) { return (unsigned char *)&gSave; }
#define gSave image()
#define data_0210674c (image()+0x1800)
#define SysWork_StartNewDay eur_day
#include "review_calendar_eur.inc"
#undef SysWork_StartNewDay
#undef data_0210674c
#undef gSave

static unsigned char initial[PC_SAVE_BYTES], expected[PC_SAVE_BYTES], actual[PC_SAVE_BYTES];
int main(void) {
    unsigned cases=0, weekdays=0;
    for (unsigned d=0;d<30;d++) for (unsigned mask=0;mask<64;mask++) {
        unsigned day=d<28 ? d+28 : 65506+d;
        memset(&gSave,0,sizeof gSave);
        unsigned char *sw=(unsigned char *)GetSystemWork();
        memcpy(sw+0x8d4,&day,2);
        sw[0x8d2]=0xd0;
        sw[0x8e6]=14+((mask>>2)&1);
        sw[0x8f9]=(mask&8);
        sw[0x8f5]=(mask&0x10) ? 0x60 : 0;
        gSave.shopFlags=0x5a00|(mask&3);
        gSave.system.chapter=(mask&32) ? 45 : 3;
        gSave.level=5;
        gSharedState.frame=1009*d+mask;
        for (int i=0;i<95;i++) {
            sw[24*i+16]|=0xf0;
            sw[24*i+17]|=15;
        }
        for (int i=0;i<16;i++) {
            gSave.spiritStates[i].level=i%3;
            gSave.spiritStates[i].rest=(i+mask)%4==3 ? 65535 : (i+mask)%4;
        }
        for (int i=0;i<26;i++) {
            gSave.packs[i].state=(mask+i)%5;
            gSave.packs[i].stock=(d+3*i)%51;
        }
        for (int i=0;i<80;i++)
            pc_mail.entries[i]=(PcMailEntry){(i+mask)%2,0,i,7};
        pc_save_snapshot(initial);
        weekdays|=1u<<SysWork_GetWeekday();
        Runtime_SetRandomSeed(cases);
        eur_day();
        pc_save_snapshot(expected);
        int next=rand();
        pc_restore_snapshot(initial);
        Runtime_SetRandomSeed(cases);
        SysWork_StartNewDay();
        pc_save_snapshot(actual);
        CHECK(!memcmp(expected,actual,sizeof actual) && next==rand());
        CHECK(SysWork_GetDay()==(day>=65535 ? 65535 : day+1));
        CHECK(!gSave.shopFlags);
        for (int i=0;i<80;i++) CHECK(pc_mail.entries[i].flags==7-((i+mask)%2));
        ++cases;
    }
    CHECK(weekdays==127);
    printf("%u whole new-day snapshots and RNG successors OK\n",cases);
    return 0;
}
