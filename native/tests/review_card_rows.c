#include "game/scene2d.h"
#include "card.h"
#include "pc/card_readers.h"
extern void *Card_ReadText(int);
#include "card_genre.h"
#include "shop/catalog.h"
extern void GameText_Load(int), GameText_Free(void);
extern char *GameText_Get(int);
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern int Card_GetDeckLimit(int), Card_GetOwnedCount(int);
extern void Card_SetOwnedCount(int,int);
extern char *Card_GetRubyName(int);
#include "pc/text_scratch.h"

static int owned(unsigned id,unsigned idx) {
    unsigned char *save=(unsigned char *)&gSave;
    unsigned pos=0xc74+idx/2;
    CHECK(save+pos==gSave.cardCounts+idx/2);
    for(int value=0;value<16;value++){
        unsigned char old=(unsigned char)(id+value*37);
        save[pos]=old;
        CHECK(Card_GetOwnedCount(id)==(idx%2?old/16:old%16));
        Card_SetOwnedCount(id,value);
        CHECK(save[pos]==(idx%2?old%16+value*16:old/16*16+value));
        CHECK(Card_GetOwnedCount(id)==value);
        save[pos]=0xa5;
    }
    return 0;
}
int main(int argc,char **argv) {
    CHECK(argc==3 && card_open_eur(argv[1]));
    FILE *f=fopen(argv[2],"rb");
    CHECK(f);
    unsigned short limits[98][2],ids[3040];
    unsigned props[1460][2],genre[1460][2];
    CHECK(fread(limits,sizeof limits,1,f)==1 && fread(ids,sizeof ids,1,f)==1);
    CHECK(fread(props,sizeof props,1,f)==1 && fread(genre,sizeof genre,1,f)==1);
    for(int id=0;id<=65535;id++){
        int n=3;
        for(int i=0;i<98;i++)if(limits[i][0]==id){n=limits[i][1];break;}
        CHECK(Card_GetDeckLimit(id)==n);
    }
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    gSave.language=1;
    CardData_Load(1);
    memset(&gSave,0xa5,sizeof gSave);
    gSave.language=1;
    Save before=gSave;
    int byrow[1460]={0};
    for(int id=4000;id<7040;id++){
        unsigned idx=ids[id-4000];
        CHECK(idx<1460 && Card_GetIndex(id)==idx);
        byrow[idx]=id;
        CHECK(Card_GetPack(id)==(props[idx][1]/8388608)%32);
        CHECK(Card_GetRarity(id)==(props[idx][1]/1048576)%8);
        CHECK(!owned(id,idx) && !memcmp(&before,&gSave,sizeof before));
    }
    for(int pinned=0;pinned<2;pinned++){
        if(pinned) CHECK(duel_mount_genre(genre,sizeof genre));
        for(int i=0;i<1460;i++){
            CHECK(byrow[i]);
            uint32_t dst[4]={1,2,3,4};
            Card_ReadGenres(byrow[i],dst+1);
            CHECK(dst[0]==1 && dst[3]==4 && !memcmp(dst+1,genre[i],8));
        }
    }
    CHECK(!duel_mount_genre(NULL,0));
    unsigned total=0,alias_errors=0;
    for(int lang=0;lang<6;lang++){
        gSave.language=lang;
        CardData_Load(lang);
        for(int i=0;i<1460;i++) for(int k=0;k<2;k++){
            unsigned n;
            unsigned char buf[1024];
            CHECK(fread(&n,4,1,f)==1 && n<=sizeof buf && fread(buf,n,1,f)==1);
            int id=byrow[i];
            memset(gTextReadBuffer,0xa5,sizeof gTextReadBuffer);
            void *data=k?Card_ReadText(id):(void *)Card_GetRubyName(id);
            if(k) CHECK(data==gTextReadBuffer);
            else if(!lang) {
                unsigned char index[12];
                CHECK(fread(index,12,1,f)==1);
                alias_errors+=data!=gTextReadBuffer;
                if(n<12) CHECK(!memcmp((char *)gTextReadBuffer+n,index+n,12-n));
                CHECK(((unsigned char *)gTextReadBuffer)[n<12?12:n]==0xa5);
            }
            else if(lang) CHECK(data==Card_GetName(id));
            if(!data || memcmp(buf,data,n)) {
                fprintf(stderr,"lang %d row %d id %d field %d size %u\n",lang,i,id,k,n);
                return 1;
            }
            total+=n;
        }
    }
    for(int lang=0;lang<6;lang++){
        unsigned offsets[2410];
        unsigned char text[40000];
        gSave.language=lang;
        CHECK(fread(offsets,sizeof offsets,1,f)==1);
        unsigned size=offsets[2409]+4;
        CHECK(size<=sizeof text && fread(text,size,1,f)==1);
        GameText_Load((lang+1)%6);
        CHECK(!memcmp(cards.offsets,offsets,sizeof offsets) && !memcmp(cards.text,text,size));
        for(int i=0;i<2410;i++) CHECK(GameText_Get(i)==cards.text+offsets[i]);
        GameText_Free();
        for(int i=0;i<2409;i++) {
            unsigned n=offsets[i+1]-offsets[i];
            memset(gTextReadBuffer,0xa5,sizeof gTextReadBuffer);
            char *ptr=GameText_Get(i);
            CHECK(ptr==(char *)gTextReadBuffer && !memcmp(ptr,text+offsets[i],n));
            if(n<8) CHECK(!memcmp(ptr+n,(unsigned char *)(offsets+i)+n,8-n));
            CHECK((unsigned char)ptr[n<8?8:n]==0xa5);
        }
    }
    CardData_Free();
    CHECK(fgetc(f)==EOF && !ferror(f));
    fclose(f);
    fprintf(stderr,"unexpected Japanese buffers %u\n",alias_errors);
    CHECK(!alias_errors);
    printf("65536 limits, 3040 ids, 48640 counts, 2920 genres, 28914 game accesses, 17520 localized records (%u bytes)\n",total);
    return 0;
}
