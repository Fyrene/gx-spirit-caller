#include <stdio.h>
#include <stdlib.h>
#include "pc/menu/strip.cpp"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
int gSharedState[16];
u8 gOv002_BoardOamManager[64],host_palette[2048];
CardTiles gOv002_SmallCardCache;
static u16 palette[2];
static int flags,kind,seed;
static struct {u8 parts[96][6];int n,refresh,slider;} trace;
int NNS_G2dEntryOamManagerOam(void *queue,const void *o,int n){
    CHECK(queue==gOv002_BoardOamManager && trace.n<96 && n==1);
    memcpy(trace.parts[trace.n++],o,6);return 1;
}
void pc_draw_menu_slider(PcMenu *){trace.slider=trace.n;}
void Ov002_LoadCardListSprites(PcMenu *){trace.refresh++;}
int Ov002_GetListSelectionLimit(void){return 1+(seed&1);}
int Ov002_GetCardListCount(void){return 1+seed%9;}
int Ov002_AcquireSmallCardTiles(CardTiles *p,int id){CHECK(p==&gOv002_SmallCardCache);return (id%128)*128;}
int Ov002_GetDialogTop(PcMenu *p){return p->row-6;}
void Ov002_GetDialogChoicePosition(PcMenuPoint *p,PcMenu *,int i){p->x=48+i*32;p->y=80;}
int Ov002_GetDisplayedListCardId(PcMenu *,int i){return 4000+i;}
int Ov002_GetDisplayedListCardFlags(PcMenu *,int){return flags;}
int Ov002_GetDisplayedListCardArea(PcMenu *,int){return kind;}
int Ov002_GetDisplayedListSelectionOrder(PcMenu *,int i){return (seed+i)%100;}
u32 Card_GetType(int id){return 1+id%20;}
u32 Card_GetAttribute(int id){return id%8;}
u32 Card_GetIcon(int id){return id%7;}
int Card_IsMonster(int id){return id&1;}
/* EUR */
int main(){
    int n=0;
    for(int bits=0;bits<256;bits++)for(kind=10;kind<=16;kind++)for(seed=0;seed<256;seed++){
        flags=((bits&127)<<6)|((bits&128)<<8)|(kind==10?1:kind==16?0:2<<(kind-11));
        if((flags&0xc00)==0xc00)continue;
        PcMenu menu{};
        menu.mode=-7;menu.sort=seed%8;menu.fade=seed%17;menu.cursor=seed%10;
        menu.redraw=seed&1;menu.scroll=seed%4;menu.index=menu.scroll+seed%6;
        menu.invalid=(seed>>5)&1;menu.row=seed%16;gSharedState[14]=seed;
        memset(host_palette,0xa5,sizeof host_palette);memset(palette,0xa5,sizeof palette);
        memset(&trace,0,sizeof trace);eur_draw(&menu);
        u8 ref[sizeof trace];memcpy(ref,&trace,sizeof ref);
        memset(&trace,0,sizeof trace);Ov002_DrawCardListStrip(&menu);
        CHECK(!memcmp(ref,&trace,sizeof trace) && !memcmp(host_palette+0x77c,palette,4));n++;
    }
    printf("%d solo strip frames\n",n);
}
