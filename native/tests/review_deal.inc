/* Compile the original order of setup calls. Bridge only the DS argument
 * declarations. Both paths use the production shuffle, HUD and queues. */
#include "records.h"
#include "commands/screen.h"
#include "command_queue.h"
#include <stdarg.h>
#define data_ov002_022cd73c config_ref
#define data_ov002_022cd744 controllers_ref
#define data_ov002_022cd750 first_ref
#define data_ov002_022cd858 second_ref
#define func_ov002_021ae89c deal_ref
#define func_ov002_021ba834 cards_ref
#define func_ov002_0229ade0 screen_ref
#include "../../src/overlay002/func_ov002_021ae89c.c"
#undef func_ov002_0229ade0
#undef func_ov002_021ba834
#undef func_ov002_021ae89c
#undef data_ov002_022cd73c
#undef data_ov002_022cd744
#undef data_ov002_022cd750
#undef data_ov002_022cd858
Config config_ref;
int controllers_ref[2];
char first_ref[264],second_ref[264];
extern PcCommandQueue data_ov002_022ce950;
extern unsigned char data_ov002_022d1690[352];
extern void func_ov002_0229e5a0(void *,int,int);
void cards_ref(int side,void *data){
    PcDuelDeck deck;
    memcpy(&deck,data,sizeof deck);
    func_ov002_021ba834(side,&deck);
}
int screen_ref(int cmd,...){
    va_list args;
    va_start(args,cmd);
    int a=va_arg(args,int);
    int b=va_arg(args,int);
    int c=va_arg(args,int);
    va_end(args);
    return func_ov002_0229ade0(cmd,a,b,c);
}
static int deals(void){
    PcDuelSetup setup={0};
    PcCommandQueue queue;
    CHECK(duel_records_load("build/solo/duel-records.bin"));
    for(int i=0;i<8;i++) func_ov002_0229e5a0(data_ov002_022d1690+i*44,i/4,i%4+12);
    int count=0;
    for(int first=0;first<2;first++) for(int ai=0;ai<2;ai++)
    for(int size=0;size<=80;size++){
        setup.first=first;
        setup.seed=(size*4321+first*65535)&65535;
        setup.controllers[0]=ai;
        setup.controllers[1]=1-ai;
        for(int s=0;s<2;s++){
            PcDuelDeck *p=setup.decks+s;
            p->deckCount=s?80-size:size;
            p->extraCount=(s+size)%31;
            for(int i=0;i<80;i++) p->deck[i]=4100+100*s+i;
            for(int i=0;i<30;i++) p->extra[i]=5100+100*s+i;
        }
        memcpy(&config_ref,&setup,20);
        memcpy(controllers_ref,(char *)&setup+8,8);
        memcpy(first_ref,(char *)&setup+20,264);
        memcpy(second_ref,(char *)&setup+284,264);
        data_ov002_022cd73c=setup;
        CHECK(deal_ref()==1);
        memcpy(&reference,d,sizeof reference);
        memcpy(&queue,&data_ov002_022ce950,sizeof queue);
        data_ov002_022cd73c=setup;
        CHECK(func_ov002_021ae89c()==1);
        CHECK(!memcmp(d,&reference,sizeof reference));
        CHECK(!memcmp(&queue,&data_ov002_022ce950,sizeof queue));
        CHECK(d->turnPlayer==first && queue.count==3);
        count++;
    }
    printf("%d paired solo initializations\n",count);
    return 0;
}
