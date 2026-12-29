#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <setjmp.h>
#include <string.h>
#include "card.h"
#include "resources.h"
#include "records.h"
#include "duel_setup.h"
#include "duel_trigger.h"
#define D gOv002_Duel
extern int Ov002_ReadPuzzleLine(char *,int,char **),Ov002_ParsePuzzleLine(char *);
extern const char *Puzzle_GetFile(int);
extern int Ov002_TakeNextCardIndex(int);
#include "prompt_text.h"
#include "game/scene2d.h"
#include "card_storage.h"
#include "card_readers.h"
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
_Static_assert(offsetof(Ov002Duel,records)==0x10e4 && offsetof(Ov002Duel,nodes)==0x14e4 &&
               sizeof(Ov002Node)==8 && offsetof(Ov002Node,value)==4,"EUR prompt offsets");
static jmp_buf denied;
#define abort() longjmp(denied,1)
/* PROMPTS */
#undef abort
static int refuses(int index){
    if(setjmp(denied))return 1;
    pc_prompt(0x35,index);
    return 0;
}
#undef Card_GetName
#undef DialogText_Get
/* REAL PROMPT */
static void names(void){
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    const int messages[]={0xe,0x17,0x18,0x1c,0x2f,0x34,0x35,0x72,0xec,
                          0xfa,0x12b,0x13f,0x142,0x148,0x149};
    unsigned cases=0;
    for(int lang=1;lang<=5;lang++){
        gSave.language=lang;
        CardData_Load(lang);
        assert(duel_block_length(cards.indices)==6080);
        for(unsigned j=0;j<sizeof messages/sizeof *messages;j++){
            int msg=messages[j];
            const char *fmt=DialogText_Get(msg);
            const char *token=strstr(fmt,"%s");
            for(int id=0;id<7040;id++){
                int key=(id+31*j)&511;
                unsigned char *p=(unsigned char *)&D+0x10e4+4*key;
                p[0]=(u8)id;p[1]=(u8)((id>>8)|0xe0);
                unsigned row=id<4000?0:cards.indices[id-4000];
                const char *name=cards.names+cards.name_offsets[2*row];
                char expected[512];
                int n=token?snprintf(expected,sizeof expected,"%.*s%s%s",
                        (int)(token-fmt),fmt,name,token+2):snprintf(expected,sizeof expected,"%s",fmt);
                assert(n>=0 && n<256);
                selected=-1;text[0]=0;
                assert(linked_prompt(msg,key)==1 && selected==key);
                assert(!strcmp(expected,text));
                cases++;
            }
        }
        CardData_Free();
    }
    printf("localized copy prompts %u across five languages\n",cases);
}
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
        Ov002_InitPlayerDecks(p,&deck);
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
        while(Ov002_ReadPuzzleLine(line,256,&pos)){
            if(Ov002_ParsePuzzleLine(line))break;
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
    unsigned high=0;
    memset(&D,0x5a,sizeof D);
    for(unsigned key=256;key<512;key++){
        PcTrigger t;u32 count=0;
        assert(pc_insert_trigger(&t,1,&count,1,0x1339,key,0)==PC_INSERTED);
        assert(t.index==key);
        /* Model the pinned EUR ldrh with duel bytes, never records[key]. */
        unsigned char *p=(unsigned char *)&D+0x10e4+4*key;
        for(unsigned id=0;id<7040;id++){
            p[0]=(u8)id;
            p[1]=(u8)((id>>8)|(((key+id)&7)<<5));
            unsigned raw=p[0]+256u*p[1];
            char expected[64];
            snprintf(expected,sizeof expected,"select card%u",raw&8191u);
            selected=heading=-1;text[0]=0;
            assert(pc_prompt(0x35,t.index)==1 && selected==(int)key && heading==0x35);
            assert(!strcmp(text,expected));
            high++;
        }
        p[0]=0x80;p[1]=0x1b;
        assert(refuses(key));
        p[0]=p[1]=255;
        assert(refuses(key));
    }
    assert(refuses(-1) && refuses(512));
    printf("high copy prompt words %u, 514 guarded inputs\n",high);
    names();
}
