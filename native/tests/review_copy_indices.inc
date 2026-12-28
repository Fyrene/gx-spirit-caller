#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "card.h"
#include "resources.h"
#include "records.h"
#include "duel_setup.h"
#include "duel_trigger.h"
#define D data_ov002_022cf16c
extern int func_ov002_021aeb00(char *,int,char **),func_ov002_021aec04(char *);
extern const char *Puzzle_GetFile(int);
extern int Ov002_TakeNextCardIndex(int);
#include "prompt_text.h"
static int heading,selected;
static char text[256];
static void observe(int mode,const char *s,int key){
    assert(mode==1);selected=key;strcpy(text,s);
}
static const char *card_name(int id){
    static char buf[32];snprintf(buf,sizeof buf,"card%d",id);return buf;
}
#define Card_GetName card_name
#define DialogText_Get(msg) ((heading=(msg)),"select %s")
/* PROMPTS */
/* SETUP */
static unsigned maxindex,steps;
static void check_next(int p,int last){
    Ov002Player *r=&D.players[p];
    assert(last>=0 && last<=125 && r->nextIndex==last+1);
    r->lastIndex=last;
    for(int j=0;j<256;j++){
        int next=r->nextIndex;
        int idx=Ov002_TakeNextCardIndex(p);
        assert(idx==next && idx>=1 && idx<128);
        assert(r->nextIndex==(idx==127?last+2:idx+1));
        Ov002CardWord word={.player=p,.index=idx,.id=0x1415};
        unsigned copy=word.index*2+word.player;
        assert(copy<256);
        PcTrigger t;u32 count=0;
        assert(pc_insert_trigger(&t,1,&count,1,word.id,copy,0)==PC_INSERTED);
        assert(t.index==copy);
        D.records[copy].id=word.id;
        const int messages[]={0x1c,0x34,0x35,0x72,0xec,0xfa,0x13f,0x142};
        int msg=messages[j%8];
        assert(eur_prompt(msg,copy)==1 && selected==(int)copy && heading==msg);
        assert(!strcmp(text,"select card5141"));
        selected=heading=-1;text[0]=0;
        assert(pc_prompt(msg,t.index)==1 && selected==(int)copy && heading==msg);
        assert(!strcmp(text,"select card5141"));
        if(copy>maxindex)maxindex=copy;
        steps++;
    }
}
int main(int argc,char **argv){
    assert(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    PcDuelDeck deck={0};
    struct Input input={0};
    int setups=0,peak=0;
    for(int i=0;i<80;i++)deck.deck[i]=input.deck[i]=4100+i;
    for(int i=0;i<30;i++)deck.extra[i]=input.extra[i]=5000+i;
    for(int p=0;p<2;p++)for(int n=0;n<=80;n++)for(int x=0;x<=30;x++){
        deck.deckCount=input.deckCount=n;
        deck.extraCount=input.extraCount=x;
        memset(&D,0,sizeof D);
        eur_setup(p,&input);
        Ov002Duel expected=D;
        memset(&D,0,sizeof D);
        func_ov002_021ba834(p,&deck);
        assert(!memcmp(&expected,&D,sizeof D));
        check_next(p,n+x);setups++;
    }
    const int ids[]={/* IDS */};
    for(int j=0;j<45;j++){
        memset(&D,0,sizeof D);
        D.players[0].nextIndex=D.players[1].nextIndex=1;
        void *block=duel_try_load(Puzzle_GetFile(ids[j]),4,0);assert(block);
        size_t n=duel_block_length(block);
        char *buf=malloc(n+1);assert(buf);
        memcpy(buf,block,n);buf[n]=0;
        char line[256],*pos=buf;
        while(func_ov002_021aeb00(line,256,&pos)){
            if(func_ov002_021aec04(line))break;
        }
        for(int p=0;p<2;p++){
            int last=D.players[p].nextIndex-1;
            if(last>peak)peak=last;
            check_next(p,last);
        }
        free(buf);duel_free(block);
    }
    printf("%d setups 45 puzzle pairs peak %d, %u generated copies max %u\n",setups,peak,steps,maxindex);
    assert(maxindex==255);
    for(unsigned key=256;key<512;key++){
        PcTrigger t;u32 count=0;
        assert(pc_insert_trigger(&t,1,&count,1,0x1339,key,0)==PC_INSERTED);
        assert(t.index==key); /* Do not dereference this as a record. */
    }
}
