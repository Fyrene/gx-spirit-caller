/* Compile the original order of setup calls. Bridge only the DS argument
 * declarations. Both paths use the production shuffle, HUD and queues. */
#include "records.h"
#include "commands/screen.h"
#include "command_queue.h"
#include <stdarg.h>
#define gOv002_DuelInfo config_ref
#define gOv002_PlayerTypes controllers_ref
#define gOv002_DuelInfo_StartingDecks first_ref
#define gOv002_DuelInfo_Player1StartingDeck second_ref
#define Ov002_InitDuel deal_ref
#define Ov002_InitPlayerDecks cards_ref
#define Ov002_StartScreenCommand screen_ref
#include "../../src/overlay002/Ov002_InitDuel.c"
#undef Ov002_StartScreenCommand
#undef Ov002_InitPlayerDecks
#undef Ov002_InitDuel
#undef gOv002_DuelInfo
#undef gOv002_PlayerTypes
#undef gOv002_DuelInfo_StartingDecks
#undef gOv002_DuelInfo_Player1StartingDeck
Config config_ref;
int controllers_ref[2];
char first_ref[264],second_ref[264];
extern PcCommandQueue gOv002_CommandQueue;
extern unsigned char gOv002_PileViews[352];
extern void Ov002_InitPileView(void *,int,int);
void cards_ref(int side,void *data){
    PcDuelDeck deck;
    memcpy(&deck,data,sizeof deck);
    Ov002_InitPlayerDecks(side,&deck);
}
int screen_ref(int cmd,...){
    va_list args;
    va_start(args,cmd);
    int a=va_arg(args,int);
    int b=va_arg(args,int);
    int c=va_arg(args,int);
    va_end(args);
    return Ov002_StartScreenCommand(cmd,a,b,c);
}
static int deals(void){
    PcDuelSetup setup={0};
    PcCommandQueue queue;
    CHECK(duel_records_load("build/solo/duel-records.bin"));
    for(int i=0;i<8;i++) Ov002_InitPileView(gOv002_PileViews+i*44,i/4,i%4+12);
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
        gOv002_DuelInfo=setup;
        CHECK(deal_ref()==1);
        memcpy(&reference,d,sizeof reference);
        memcpy(&queue,&gOv002_CommandQueue,sizeof queue);
        gOv002_DuelInfo=setup;
        CHECK(Ov002_InitDuel()==1);
        CHECK(!memcmp(d,&reference,sizeof reference));
        CHECK(!memcmp(&queue,&gOv002_CommandQueue,sizeof queue));
        CHECK(d->turnPlayer==first && queue.count==3);
        count++;
    }
    printf("%d paired solo initializations\n",count);
    return 0;
}
