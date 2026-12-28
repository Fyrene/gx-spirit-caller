/* Reference for the byte-counting loop in 0229cfa0/020aaddc. */
static size_t plain_choice(char *to,const char *s){
    size_t n=0;
    for(size_t j=0;s[j];j++){
        if(s[j]=='@' && s[j+1]>='0' && s[j+1]<='9') j++;
        else to[n++]=s[j];
    }
    to[n]=0;
    return n;
}
static int choices_height(void){
    static const int headings[]={0x67,0x7f,0x81,0x103,0x104,0x117,0x126};
    static char expected[24*18*64];
    PcMenu *m=pc_menu_state();
    *m=(PcMenu){.mode=3,.count=4};
    data_ov002_022cdc78=(PcListState){.count=4};
    char plain[256],actual[256];
    for(int id=0x196;id<=0x1d7;id++){
        char *s=DialogText_Get(id);
        CHECK(s && strlen(s)<256);
        size_t length=plain_choice(plain,s);
        pc_menu_plain_text(actual,sizeof actual,s);
        CHECK(length+2<256 && !strcmp(plain,actual));
        if(strlen(s)>=128 || length+2>=128)
            CHECK(gSave.language==4 && id==0x1b1 && strlen(s)==142 && length==134);
    }
    for(int h=0;h<7;h++){
        func_ov002_022a0e60(m,headings[h]);
        CHECK(m->row>=0 && m->row<=18);
        for(int shift=0;shift<66;shift++){
            int best=0;
            size_t longest=0;
            for(int i=0;i<4;i++){
                int id=0x196+(shift+i*17)%66;
                data_ov002_022cdc88[i]=(Ov002CardWord){.id=id};
                size_t len=plain_choice(plain,DialogText_Get(id));
                if(len>longest){best=id;longest=len;}
            }
            char *dst=(char *)G2S_GetBG2CharPtr()+64*(32*m->row+1);
            memset(expected,0x55,sizeof expected);
            memset(dst,0x55,sizeof expected);
            Text_InitArea(&gTextState,24,18);
            func_02005188(&gTextState,DialogText_Get(best),expected,0,4,12);
            int lines=(gTextState.y+(gTextState.x?12:0)+7)/8-1;
            CHECK(func_ov002_022a0c1c(m)==lines && !memcmp(dst,expected,sizeof expected));
        }
    }
    *m=(PcMenu){0};
    data_ov002_022cdc78=(PcListState){0};
    return 0;
}

#include "links/dispatch.h"
_Static_assert(offsetof(LegacyEvents,first_result)==0x5b4 &&
               offsetof(Ov002Player,deckCount)==0x10 && offsetof(Ov002Player,handCount)==12 &&
               offsetof(Ov002Player,lifePoints)==0 && sizeof(Ov002Player)==0x868,"effect start");
static int scorpion_choice(void){
    PcMenu *m=pc_menu_state();
    Ov002Duel *d=&data_ov002_022cf16c;
    for(int p=0;p<2;p++)for(int deck=0;deck<2;deck++)for(int ai=0;ai<2;ai++){
        *m=(PcMenu){0};
        memset(d,0,sizeof *d);
        d->players[p].deckCount=1-deck;
        d->players[1-p].deckCount=deck;
        d->players[1-p].deck[0].id=4507;
        data_ov002_022ce288=(LegacyEvents){0};
        data_ov002_022cdc78=(PcListState){0};
        data_ov002_022cd744[p]=ai;
        PcTrigger t={.id=0x1656,.side=p,.mode=1};
        CHECK(!pc_chain_dispatch(&t,NULL,0) && data_ov002_022ce288.first_result==1);
        if(ai){
            CHECK(!m->active && d->dialogResult==2);
            continue;
        }
        CHECK(m->active && m->mode==3 && m->count==3 && data_ov002_022cdc88[1].id==0x1b1);
        CHECK(func_ov002_022a0f8c(m,1)==deck);
        char out[256],tiles[24*18*64]={0};
        if(deck) strcpy(out,DialogText_Get(0x1b1));
        else {
            memcpy(out,"@4",2);
            plain_choice(out+2,DialogText_Get(0x1b1));
        }
        if(gSave.language==4) CHECK(strlen(out)==(deck?142:136));
        int offset=64*(26*m->row+1);
        char *dst=(char *)G2S_GetBG2CharPtr()+offset;
        memset(dst,0,sizeof tiles);
        func_ov002_022a10fc(m,1);
        Text_InitArea(&gTextState,24,18);
        func_02005188(&gTextState,out,tiles,0,5,12);
        CHECK(!memcmp(tiles,dst,sizeof tiles));
    }
    data_ov002_022cd744[0]=data_ov002_022cd744[1]=0;
    data_ov002_022ce288=(LegacyEvents){0};
    *m=(PcMenu){0};
    return 0;
}
