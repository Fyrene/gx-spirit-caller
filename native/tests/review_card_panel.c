#include "card_text.h"
#include "card.h"
#include "card_storage.h"
#include "card_genre.h"
#include "effect_audio.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
extern unsigned char host_io[8192];
extern void *func_0201d4b4(int),*func_0201d530(int);
extern void Text_FreeFonts(void);
static int selectors(void) {
    unsigned code[4];
    CHECK(card_main_data(0x0202c9a0,code,sizeof code));
    CHECK(code[1]==0xe5900024 && code[3]==0x0219ad48);
    PcCardText *p=CardText_GetState();
    CHECK(p==&gCardText);
    char rest[]="abc";
    for (int w=0;w<512;w++) for (int k=0;k<8;k++) for (int n=-2;n<=1;n++) {
        *p=(PcCardText){.active=k&1,.width=w,.end=w+96+n,.more=k&2,.enabled=k&4,
                        .ticks=511-w,.background=2,.foreground=3,.description={.rest=rest}};
        CardText_SetView(0x1234+w);
        CHECK(p->mode==0x1234+w && p->dirty && CardText_IsEnabled()==(k&4));
        CHECK(CardText_HasMore()==(k==7));
        CHECK(CardText_Update()==(k&1));
        int end=w+96+n;
        if ((k&5)==5) end=n>=-1?0:end+1;
        CHECK(p->ticks==511-w+(k&1) && p->end==end && p->description.rest==rest);
        CHECK(p->background==2 && p->foreground==3);
    }
    *p=(PcCardText){0};
    return 0;
}
extern unsigned char host_palette[2048];
static unsigned word(const unsigned char *p) {
    unsigned v;
    memcpy(&v,p,4);
    return v;
}
static int image(const char *path,const unsigned char *tiles,const unsigned char *palette) {
    const unsigned char *file=func_02006c0c(path,4,0);
    CHECK(file && card_length(file)>=60 && !memcmp(file+16,"PALT",4));
    size_t off=16u+(size_t)word(file+20);
    CHECK(off+28<=card_length(file) && !memcmp(file+off,"BGDT",4));
    CHECK(word(file+24)==16 && !memcmp(file+28,palette,32));
    size_t start=off+28+((word(file+off+12)+3u)&~3u);
    CHECK(word(file+off+24)==128 && start+128<=card_length(file));
    CHECK(!memcmp(file+start,tiles,128));
    return 0;
}
static int pictures(int screen,int layer) {
    unsigned names[15];
    short effects[34];
    CHECK(card_main_data(0x020be9ac,names,sizeof names));
    CHECK(card_main_data(0x020be9e8,effects,sizeof effects));
    unsigned char *base=func_0201d530(layer),*pal=host_palette+1024*screen;
    for (int i=0;i<15;i++) {
        char name[16],path[64];
        CHECK(card_main_data(names[i],name,sizeof name) && memchr(name,0,sizeof name));
        snprintf(path,sizeof path,"/Duel2D/%s16_%s.LZ5bg",i<6?"icon":"attr",name);
        int off=i<6?0x2160:0x20e0;
        if (i<6) CardText_LoadIconPicture(i+1);
        else CardText_LoadAttributePicture(i-5);
        CHECK(!image(path,base+off,pal+(i<6?0x60:0x40)));
        base[off]^=255;
        unsigned char changed=base[off];
        if (i<6) CardText_LoadIconPicture(i+1);
        else CardText_LoadAttributePicture(i-5);
        CHECK(base[off]==changed);
    }
    CardText_LoadIconPicture(0);
    CardText_LoadAttributePicture(0);
    for (int j=0;j<256;j++) CHECK(!base[0x20e0+j]);
    for (int i=0;i<34;i++) for (int j=0;j<6;j++) {
        char path[64];
        snprintf(path,sizeof path,"/Duel2D/eff16_%02d.LZ5bg",effects[i]);
        CardText_LoadEffectPicture(j,i);
        CHECK(!image(path,base+0x21e0+128*j,pal+0xc0+32*j));
    }
    return 0;
}
static int indicator(void) {
    int frames[20];
    CHECK(card_main_data(0x020bea2c,frames,sizeof frames));
    for (int screen=0;screen<2;screen++) {
        int bg=5*screen+2;
        unsigned char *io=host_io+screen*4096;
        io[12]=io[14]=0;
        io[13]=14;
        io[15]=15;
        CardText_Init(bg,bg+1);
        CHECK(!gCardText.active && gCardText.id==-1 && !gCardText.more && !gCardText.phase);
        CHECK(gCardText.start==256 && gCardText.dirty && gCardText.mode==0);
        CardText_SetVisible(1);
        CHECK(!pictures(screen,bg+1));
        unsigned short *map=func_0201d4b4(bg);
        for (int i=0;i<160;i++) for (int enabled=0;enabled<=1;enabled++) {
            gCardText.ticks=i;
            memset(map,0xa5,0x600);
            CardText_DrawPageIndicator(enabled);
            int frame=frames[(i/4)%20];
            for (int k=0;k<768;k++) {
                int x=k%32-27,y=k/32-19;
                int value=0xa5a5;
                if (x>=0 && y>=0 && y<3)
                    value=enabled && frame>=0 ? 0x4290+15*frame+5*y+x:0;
                CHECK(map[k]==value);
            }
        }
        unsigned char *tiles=func_0201d530(bg+1);
        memset(tiles,0x6a,0x5201);
        CardText_StartPage(0);
        CHECK(gCardText.phase==1 && !gCardText.more);
        for (int i=0;i<=0x5200;i++) CHECK(tiles[i]==(i>=0x24e0 && i<0x5200?0:0x6a));
        CardText_SetVisible(0);
        CHECK(!CardText_Draw());
    }
    return 0;
}
static int catalog(void) {
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    const void *genre=func_02006c0c("bin/CARD_Genre.bin",4,0);
    CHECK(genre && duel_mount_genre(genre,card_length(genre)));
    int order[34];
    CHECK(card_main_data(0x020bead0,order,sizeof order));
    Text_LoadHalfWidthFonts(15);
    int seen=0,turns=0;
    for (int lang=1;lang<=5;lang++) {
        gSave.language=lang;
        CardData_Load(lang);
        GameText_Load(lang);
        int bg=(lang%2)*5+2;
        CardText_Init(bg,bg+1);
        CardText_SetVisible(1);
        unsigned short *map=func_0201d4b4(bg+1);
        for (int i=1;i<1460;i++) {
            int id=cards.properties[i][0]&8191;
            if (!id) continue;
            CHECK(id>=4000 && id<7040 && cards.indices[id-4000]==i);
            CardText_SetCard(id);
            CHECK(gCardText.enabled && !gCardText.dirty && gCardText.id==id && gCardText.phase==1);
            unsigned short *name=func_0201d4b4(bg);
            CHECK(!gCardText.end && !(gCardText.width&7));
            int left=gCardText.width>=256?0:(256-gCardText.width)/16;
            for (int k=0;k<96;k++) CHECK(name[k]==(k%32<left?0:17+64*(k/32)+k%32-left));
            unsigned long long bits;
            memcpy(&bits,(const char *)genre+8*i,8);
            int count=0;
            for (int j=0;j<34;j++) {
                CHECK((unsigned)order[j]<64);
                if (bits>>order[j]&1) count++;
            }
            for (int j=0;j<6;j++) for (int p=0;p<4;p++) {
                int tile=j<count ? ((6+j)<<12)|(0x10f+4*j+p):0;
                CHECK(map[0x280+2*j+(p/2)*32+p%2]==tile);
            }
            for (int page=0;page<8;page++) {
                CHECK(CardText_Draw() && gCardText.phase==2);
                CardText_TurnPage();
                CHECK(gCardText.phase==2);
                CHECK(CardText_Draw() && gCardText.phase==3);
                CHECK(map[0x6c]==0x1127 && map[0x6c+18*32+18]==0x128f);
                for (int k=0;k<64 && gCardText.phase;k++) CHECK(CardText_Update() && CardText_Draw());
                CHECK(!gCardText.phase);
                if (Text_IsFinished(&gCardText.description)) break;
                CHECK(CardText_HasMore() && page<7);
                CardText_TurnPage();
                CHECK(gCardText.phase==1 && gCardText.more);
                pc_audio_silent_tick();
                turns++;
            }
            CardText_SetCard(id);
            CHECK(!gCardText.phase);
            seen++;
        }
        CardText_SetVisible(0);
        GameText_Free();
        CardData_Free();
    }
    Text_FreeFonts();
    CHECK(seen==7295 && turns==2128);
    printf("EUR panel: %d card selections, %d page turns\n",seen,turns);
    return 0;
}
int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    void *sdat=func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds=func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    CHECK(!selectors() && !indicator() && !catalog());
    return 0;
}
