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
    gOv002_CardList=(PcListState){.count=4};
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
        Ov002_DrawDialogText(m,headings[h]);
        CHECK(m->row>=0 && m->row<=18);
        for(int shift=0;shift<66;shift++){
            int best=0;
            size_t longest=0;
            for(int i=0;i<4;i++){
                int id=0x196+(shift+i*17)%66;
                gOv002_CardListCards[i]=(Ov002CardWord){.id=id};
                size_t len=plain_choice(plain,DialogText_Get(id));
                if(len>longest){best=id;longest=len;}
            }
            char *dst=(char *)G2S_GetBG2CharPtr()+64*(32*m->row+1);
            memset(expected,0x55,sizeof expected);
            memset(dst,0x55,sizeof expected);
            Text_InitArea(&gTextState,24,18);
            Text_Draw8bppWithPalette(&gTextState,DialogText_Get(best),expected,0,4,12);
            int lines=(gTextState.y+(gTextState.x?12:0)+7)/8-1;
            CHECK(Ov002_MeasureLongestReply(m)==lines && !memcmp(dst,expected,sizeof expected));
        }
    }
    *m=(PcMenu){0};
    gOv002_CardList=(PcListState){0};
    return 0;
}

#include "links/dispatch.h"
_Static_assert(offsetof(LegacyEvents,first_result)==0x5b4 &&
               offsetof(Ov002Player,deckCount)==0x10 && offsetof(Ov002Player,handCount)==12 &&
               offsetof(Ov002Player,lifePoints)==0 && sizeof(Ov002Player)==0x868,"effect start");
static int scorpion_choice(void){
    PcMenu *m=pc_menu_state();
    Ov002Duel *d=&gOv002_Duel;
    for(int p=0;p<2;p++)for(int deck=0;deck<2;deck++)for(int ai=0;ai<2;ai++){
        *m=(PcMenu){0};
        memset(d,0,sizeof *d);
        d->players[p].deckCount=1-deck;
        d->players[1-p].deckCount=deck;
        d->players[1-p].deck[0].id=4507;
        gOv002_Chain=(LegacyEvents){0};
        gOv002_CardList=(PcListState){0};
        gOv002_PlayerTypes[p]=ai;
        PcTrigger t={.id=0x1656,.side=p,.mode=1};
        CHECK(!pc_chain_dispatch(&t,NULL,0) && gOv002_Chain.first_result==1);
        if(ai){
            CHECK(!m->active && d->dialogResult==2);
            continue;
        }
        CHECK(m->active && m->mode==3 && m->count==3 && gOv002_CardListCards[1].id==0x1b1);
        CHECK(Ov002_IsDialogChoiceEnabled(m,1)==deck);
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
        Ov002_DrawDialogChoice(m,1);
        Text_InitArea(&gTextState,24,18);
        Text_Draw8bppWithPalette(&gTextState,out,tiles,0,5,12);
        CHECK(!memcmp(tiles,dst,sizeof tiles));
    }
    gOv002_PlayerTypes[0]=gOv002_PlayerTypes[1]=0;
    gOv002_Chain=(LegacyEvents){0};
    *m=(PcMenu){0};
    return 0;
}

/* EUR 022a10fc. Keep the two address spaces separate, including bytes
 * cleared beyond a short label and bytes written beyond the clear. */
static int selection_images(void){
    static const int heads[]={0x67,0x7f,0x81,0x103,0x104,0x117,0x126,
                              0xf1,0xf2,0x12d,0x3d,0x14,0x29,0xeb};
    static char chars[65536];
    static u16 cells[1024];
    u16 saved,control=4u<<2;
    memcpy(&saved,host_io+0x100c,2);
    memcpy(host_io+0x100c,&control,2);
    char *bg=G2S_GetBG2CharPtr();
    u16 *map=G2S_GetBG2ScrPtr();
    CHECK(bg==(char *)map+65536);
    PcMenu *m=pc_menu_state();
    gOv002_CardList=(PcListState){.count=1};
    for(int h=0;h<14;h++){
        int mode=h<7?3:h==7?5:h==8?6:h==9?10:12;
        *m=(PcMenu){.mode=mode,.count=1};
        Ov002_DrawDialogText(m,heads[h]);
        int row=m->row;
        CHECK(row>=0 && row<=18);
        int n=mode==3?133:mode==5?20:mode==6?18:mode==10?256:5;
        for(int j=0;j<n;j++){
            char s[256]={0},digits[8];
            int i=j,tile=26*row+1,top=row,col=3,x=0,y=2,w=26,ht=2;
            if(mode==3){
                int id=j==132?0:0x196+j/2;
                i=0;
                gOv002_CardListCards[0]=(Ov002CardWord){.id=id,.marked=j&1};
                if(id && (j&1)) strcpy(s,DialogText_Get(id));
                if(id && !(j&1)){
                    memcpy(s,"@4",2);
                    plain_choice(s+2,DialogText_Get(id));
                }
                w=24;ht=18;y=5;col=68;
            }else if(mode==5 || mode==6){
                if(mode==5){
                    tile=26*row+0xb9;top+=4;
                    CHECK(snprintf(s,sizeof s,"@1%s",Card_GetTypeName(i+1))<128);
                }else{
                    tile=26*row+0x49;top+=2;i=j%6;
                    m->bits=j<12?1u<<(17+i):0;
                    m->mask=j>=6 && j<12?2<<i:0;
                    CHECK(snprintf(s,sizeof s,"@%d%s",j<6?1:4,Card_GetAttributeName(i+1))<128);
                }
            }else if(mode==10){
                m->bits=0x12e;
                const char *fmt=DialogText_Get(0x12e);
                CHECK(strlen(fmt)<240);
                snprintf(digits,sizeof digits,"%u",(unsigned char)i);
                memcpy(s,"@1",2);
                expand(s+2,fmt,'d',digits);
                col=12;
            }else{
                static const int limits[]={0,1,255,32768,65535};
                i=limits[j];
                snprintf(s,sizeof s,"@1\x81~%d",i);
                ht=18;x=104;y=4;col=35;
            }
            memset(bg,0x55,sizeof chars);
            memset(map,0x55,sizeof cells);
            memset(chars,0x55,sizeof chars);
            memset(cells,0x55,sizeof cells);
            char *dst=chars+64*tile;
            u16 *p=cells+32*top;
            memset(dst,0,(18-row)*0x680);
            memset(p,0,(18-row)*64);
            if(*s){
                Text_InitArea(&gTextState,w,ht);
                if(mode==5 || mode==6) x=104-Text_GetWidth(s,12)/2;
                if(mode==10 || mode==12) Text_DrawMixed8bppWithPalette(&gTextState,s,dst,x,y,12);
                else Text_Draw8bppWithPalette(&gTextState,s,dst,x,y,12);
                Text_WriteMap(&gTextState,p+col,tile,0);
                if(mode==12){
                    p[46]=0x2281;p[47]=0x2282;p[78]=0x2283;p[79]=0x2284;
                }
            }
            Ov002_DrawDialogChoice(m,i);
            CHECK(!memcmp(chars,bg,sizeof chars) && !memcmp(cells,map,sizeof cells));
        }
    }
    memcpy(host_io+0x100c,&saved,2);
    *m=(PcMenu){0};
    gOv002_CardList=(PcListState){0};
    return 0;
}
