#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
/* HEAD */
PcFieldMenu BOARD;
PcLifeHud gOv002_DuelStatus;
PcFieldSequence gOv002_DuelBanner;
BoardMessage gOv002_DuelEffects;
PcFieldStatus gOv002_CardInfo;
_Static_assert(offsetof(PcFieldMenu,timer)==0x578 && offsetof(PcFieldMenu,first)==0x618,"board");
static PcMenu menu;
PcMenu *pc_menu_state(void){return &menu;}
static Entry entry;
static int seed,cmd,n;
static uintptr_t trace[20][6];
static int record(int id,uintptr_t a,uintptr_t b,uintptr_t c,uintptr_t d,uintptr_t e){
    uintptr_t row[]={id,a,b,c,d,e};
    assert(n<20);
    memcpy(trace[n++],row,sizeof row);
    return seed;
}
static unsigned read_word(const void *p){u16 x;memcpy(&x,p,2);return x;}
static Entry *lookup(void *p,int a,int b,int c){
    record(80,(uintptr_t)p,a,b,c,0);
    return cmd!=21 && (seed&3)==2 ? NULL : &entry;
}
#define Ov002_FetchBoardCardEntry lookup
#define Ov002_AddBoardCard(p,v,b) record(81,(uintptr_t)p,v,read_word(b),0,0)
#define Ov002_ChangeBoardCardPosition(p,b) record(82,(uintptr_t)p,read_word(b),0,0,0)
#define Ov002_MoveBoardCard(p,v,b,c) record(83,(uintptr_t)p,v,read_word(b),read_word(c),0)
#define Ov002_MoveBoardCardImmediately(p,v,b,c) record(84,(uintptr_t)p,v,read_word(b),read_word(c),0)
#define Ov002_SwapBoardCards(p,b,c) record(85,(uintptr_t)p,read_word(b),read_word(c),0,0)
#define Ov002_OpenDialog(p,a,b,c) record(86,(uintptr_t)p,a,(uintptr_t)(uint32_t)(b),(uint32_t)(c),0)
#define Ov002_SetDuelEffectLocations(p,a,b) record(87,(uintptr_t)p,read_word(&(a)),read_word(&(b)),0,0)
/* EUR */
#undef Ov002_OpenDialog
#define Ov002_OpenDialog(p,a,b,c) record(86,(uintptr_t)p,a,(uintptr_t)(b),(uint32_t)(c),0)
#undef Ov002_SetDuelEffectLocations
static unsigned card_word(BoardCard b){return read_word(&b);}
#define Ov002_SetDuelEffectLocations(p,a,b) record(87,(uintptr_t)p,card_word(a),card_word(b),0,0)
/* PC */
#define STATE(X) X(BOARD) X(gOv002_DuelStatus) X(gOv002_CardInfo) X(data_ov002_022d1910) X(entry) X(ROOT) X(gSharedState) X(gOv002_HandViews)
int main(void){
    unsigned runs=0;
    for(cmd=0;cmd<=62;cmd++)for(unsigned i=0;i<4096;i++){
        unsigned v=i*2654435761u;
        int a=i&1,b=(int)v,c=(int)(v^0x88080000);
        seed=i%7 ? (int)(v&0x7fffffff):0;
        switch(cmd){
        case 2:case 61:a=i%4;break;
        case 4:b=i%8;break;
        case 14:c=(i%8)*256+(i%3==0);break;
        case 20:case 22:b=(i/2)%16;break;
        case 23:case 34:case 37:a=i;break;
        case 24:a=((i%10)<<16)|(i&255);break;
        case 26:case 27:case 32:a=v>>16;break;
        case 29:case 30:case 31:case 35:case 51:c=i%256;break;
        case 52:a=v>>16;b=i%256;break;
        case 53:b=i%256;break;
        }
        gOv002_DuelCardRecords[i%256].value=0x19a2+i%5;
        gOv002_DuelInfo.player=(i>>2)&1;
        H(gOv002_CommandQueue,6)=((u16[]){0,1,0x1513,3})[i%4];
        I(data_ov002_022d016c,0xcf8)=(i>>3)%5;
        unsigned char previous[32768];
        for(int p=0;p<2;p++){
#define CLEAR(x) memset(&(x),i%3==0?0:0xff,sizeof(x));
            STATE(CLEAR)
            entry.f0=i&1;
            BOARD.unk634=i%8;
            BOARD.ticks=i%170;
            BOARD.slot=(int)(i%3)-1;
            I(gSharedState,0xbb4)=i%2;
            I(ROOT,0xd4)=i%64;
            n=0;memset(trace,0,sizeof trace);
            int ret=p?Ov002_StartScreenCommand(cmd,a,b,c):reference(cmd,(Args){{a,b,c}});
            size_t off=0;
#define CHECK(x) do{assert(off+sizeof(x)<=sizeof previous);if(!p)memcpy(previous+off,&(x),sizeof(x));else assert(!memcmp(previous+off,&(x),sizeof(x)));off+=sizeof(x);}while(0);
            CHECK(ret) CHECK(n) CHECK(trace) STATE(CHECK)
        }
        runs++;
    }
    for(unsigned i=0;i<65536;i++){
        Bits bits;memcpy(&bits,&i,2);assert(card_word(message_card(bits))==i);
    }
    char text[]="prompt";
    for(int mode=1;mode<=2;mode++){
        n=0;pc_show_prompt_text(mode,text,3);
        assert(n==1 && trace[0][0]==86 && trace[0][1]==(uintptr_t)&menu &&
            trace[0][2]==(unsigned)mode && trace[0][3]==(uintptr_t)text && trace[0][4]==3);
    }
    printf("%u dispatch pairs, all card words, both text modes\n",runs);
}
