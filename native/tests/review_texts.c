#include "story_code.h"
#include "resources.h"
#include "card.h"
#include "shop/catalog.h"
#include <nitro/std.h>
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern char *STD_ConcatenateString(char *,const char *);
static int paths(void){
    char path[80];
    int n=0;
    while(fgets(path,sizeof path,stdin)){
        path[strcspn(path,"\r\n")]=0;
        size_t len=strlen(path);
        CHECK(len && len<64 && path[0]!='/');
        for(size_t split=0;split<=len;split+=len/2+1){
            char suffix[80],out[84],prefix[80];
            memcpy(prefix,path,split);
            prefix[split]=0;
            memcpy(suffix,path+split,len-split+1);
            memset(out,0x55,sizeof out);
            CHECK(STD_CopyString(out+2,prefix)==out+2 && !strcmp(out+2,prefix));
            CHECK(out[split+3]==0x55);
            CHECK(STD_ConcatenateString(out+2,suffix)==out+2 && !strcmp(out+2,path));
            CHECK(out[1]==0x55 && out[len+3]==0x55);
            out[1]='/';
            CHECK(File_Exists(out+1));
        }
        CHECK(File_Exists(path));
        path[len]='~';
        path[len+1]=0;
        CHECK(!File_Exists(path));
        n++;
    }
    CHECK(n==5152);
    fprintf(stderr,"%d NitroFS names and negatives\n",n);
    return 0;
}
static int fields(PcPackTables *table,int lang,int full){
    CHECK(duel_block_length(table->offsets)==216);
    CHECK(!!table->descriptions==full);
    for(int id=0;id<=26;id++)for(int field=0;field<=full;field++){
        char *base=field?table->descriptions:table->names;
        char *text=field?PackText_GetText(id):PackText_GetName(id);
        CHECK(text==base+table->offsets[id*2+field]);
        size_t room=duel_block_length(base)-(size_t)(text-base);
        CHECK(memchr(text,0,room));
        size_t n=strlen(text);
        CHECK(n<1024);
        char out[1028];
        memset(out,0xa5,sizeof out);
        CHECK(STD_CopyString(out+1,"!")==out+1);
        CHECK(STD_ConcatenateString(out+1,text)==out+1);
        CHECK(!memcmp(out+2,text,n+1) && (unsigned char)out[n+3]==0xa5);
        unsigned hash=2166136261u;
        for(size_t i=0;i<n;i++)hash=(hash^(unsigned char)text[i])*16777619u;
        printf("%d %d %d %d %zu %08x\n",lang,id,field,table->offsets[id*2+field],n,hash);
    }
    return 0;
}
extern void Text_LoadFonts(int),Text_FreeFonts(void);
extern void GameText_Load(int),GameText_Free(void);
static int typing(void){
    int baseline=duel_live_bytes(0),frames=0;
    TextDraw styles[]={Text_DrawOwnWithDropShadow,Text_DrawOwnWithOutline,Text_DrawWithOutline};
    unsigned delays[]={0,1,2,7,255};
    char samples[][32]={"AB CD","A\nBC","\x82\xa0\x82\xa2",""};
    Text_LoadFonts(0x8c); /* 12 and 14 pixel widths plus the 12 pixel mono sheets */
    for(int style=0;style<3;style++)for(int s=0;s<4;s++)
    for(int i=0;i<5;i++)for(int initial=0;initial<3;initial++){
        Text_SetLanguage(s!=2);
        _Alignas(8) char a[32*8*32]={0},b[sizeof a]={0};
        TextState t;
        Text_InitArea(&t,32,8);
        Text_SetOwnColours(&t,15,5);
        Text_SetDelay(&t,delays[i]);
        t.timer=initial;
        t.cursor=33;
        TextState ref=t;
        int x=style==2?4:5,y=style==2?20:1,size=style==2?14:12;
        Text_StartTyping(&t,samples[s],a,x,y,size,styles[style]);
        ref.rest=samples[s];
        ref.tiles=b;
        ref.startX=x;
        ref.startY=y;
        ref.y=y;
        ref.size=size;
        ref.draw=styles[style];
        for(int tick=0;;tick++){
            CHECK(tick<256);
            CHECK(t.tiles==a && t.rest==ref.rest && t.draw==ref.draw);
            CHECK(!memcmp(&t,&ref,0x28) && !memcmp(a,b,sizeof a));
            int done=!ref.rest;
            if(!done && ref.timer--==0){
                ref.timer=ref.delay;
                ref.draw(&ref,ref.rest,b,ref.startX,ref.y,ref.size);
                ref.cursor=ref.x-ref.startX;
                CHECK(ref.rest);
                if(!*ref.rest)ref.rest=NULL;
            }
            CHECK(Text_UpdateTyping(&t)==done);
            frames++;
            if(done)break;
        }
    }
    Text_FreeFonts();
    CHECK(duel_live_bytes(0)==baseline);
    for(unsigned timer=0;timer<256;timer++)for(unsigned delay=0;delay<256;delay++){
        TextState t={.timer=timer,.delay=delay,.cursor=511};
        Text_StartTyping(&t,samples[0],NULL,513,515,17,NULL);
        CHECK(!Text_UpdateTyping(&t));
        CHECK(t.startX==1 && t.y==515 && t.startY==3 && t.size==1);
        CHECK(t.rest==samples[0] && t.timer==(timer?timer-1:delay) && t.cursor==511);
    }
    fprintf(stderr,"%d drawing ticks, 65536 timer pairs\n",frames);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(!paths());
    CHECK(!typing());
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    int baseline=duel_live_bytes(0);
    CardData_Load(2);
    DuelCardTables before=cards;
    int live=duel_live_bytes(0);
    struct { unsigned long long left; PcPackTables t; unsigned long long right; } storage;
    memset(&storage,0xa5,sizeof storage);
    PcPackTables *t=&storage.t;
    PackText_SetWork(t);
    CHECK(!t->names && !t->descriptions && !t->offsets);
    for(int i=0;i<6;i++){
        PackText_Load(i);
        CHECK(!fields(t,i,1));
        PackText_LoadNames((i+1)%6);
        CHECK(!fields(t,(i+1)%6,0));
        CHECK(!memcmp(&cards,&before,sizeof cards));
        if(i&1)PackText_Load(-1);else PackText_LoadNames(-1);
        CHECK(!t->names && !t->descriptions && !t->offsets);
        PackText_Free();
        CHECK(duel_live_bytes(0)==live);
        CHECK(storage.left==0xa5a5a5a5a5a5a5a5ULL && storage.right==storage.left);
    }
    CardData_Free();
    for(int lang=1;lang<=5;lang++){
        gSave.language=lang;
        DuelCardTables blank=cards;
        GameText_Load(lang);
        CHECK(cards.offsets && cards.text);
        GameText_Free();
        GameText_Free();
        CHECK(!memcmp(&blank,&cards,sizeof cards));
    }
    CHECK(duel_live_bytes(0)==baseline);
    return 0;
}
