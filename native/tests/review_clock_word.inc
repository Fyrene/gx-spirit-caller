#define GetSystemWork clock_work
#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "pc/duel_exit.c"
#include "pc/day/day.h"
static int words[0x8e0/4], expected[0x8e0/4];
char *GetSystemWork(void){return (char *)words;}
/* EUR */
extern int Time_GetPartOfDay(int);
int main(void){
    for(unsigned x=0;x<65536;x++){
        unsigned v=x*0x10001u;
        memset(words,x>>8,sizeof words);
        words[0x8d0/4]=(int)(0xa55ac33cu^v);
        assert(SysWork_GetTime()==eur_GetTime());
        memcpy(expected,words,sizeof words);
        eur_SetTime(v);
        unsigned hour=eur_GetTime();
        int slot=words[0x8d0/4];
        memcpy(words,expected,sizeof words);
        SysWork_SetTime(v);
        expected[0x8d0/4]=slot;
        assert(SysWork_GetTime()==hour && hour==(x&255) && !memcmp(words,expected,sizeof words));
    }
    for(int path=0;path<=4096;path++)for(unsigned h=0;h<256;h++){
        SysWork_SetTime(h);
        int old=path+(int)SysWork_GetTime(),now=(int)(path+SysWork_GetTime());
        assert(old==now && Time_GetPartOfDay(now)==(old<144?0:old<192?1:2));
    }
    puts("clock 65536 reads and writes");
}
