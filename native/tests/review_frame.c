#include "script_data.h"
#include "card.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
extern unsigned Script_GetFrame(void);
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)

_Static_assert(52+8*(24+128*12)==0x30f4,"EUR player clear");
_Static_assert(offsetof(PcScriptPlayer,sizes)==24 && offsetof(PcScriptPlayer,slots)==56 &&
               sizeof(PcScriptPlayer)==56+8*(48+128*24),"64-bit player clear");
int main(int argc,char **argv){
    PcScriptPlayer expected;
    PcScriptPlayer *p=&data_02194340;
    CHECK(argc==2 && card_open_eur(argv[1]));
    memset(&expected,0,sizeof expected);
    CHECK(card_main_data(0x020c6878,expected.sizes,sizeof expected.sizes));
    for(int state=-1;state<=3;state++){
        memset(p,0xa5,sizeof *p);
        CHECK(ScriptPlayer_Init()==1 && !memcmp(&expected,p,sizeof expected));
        p->state=state;
        p->current=5;
        CHECK(ScriptPlayer_Update()==1);
        CHECK(p->current==(state==1?8:5) && Script_GetFrame()==(unsigned)(state==1));
        p->current=3;
        CHECK(ScriptPlayer_Draw()==1);
        CHECK(p->current==((state==1||state==2)?8:3) && Script_GetFrame()==(unsigned)(state==1));
    }
    puts("7 ROM limits, 5 full clears, 10 script dispatch gates");
}
