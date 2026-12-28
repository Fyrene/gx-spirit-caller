#include <stdio.h>
#include <stdlib.h>
#include "pc/menu/strip.cpp"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
int gSharedState[16];
u8 data_ov002_022d0f98[64],host_palette[2048];
CardTiles data_ov002_022d1014;
static u16 palette[2];
static int flags,kind,seed;
static struct {u8 parts[96][6];int n,refresh,slider;} trace;
int NNS_G2dEntryOamManagerOam(void *queue,const void *o,int n){
    CHECK(queue==data_ov002_022d0f98 && trace.n<96 && n==1);
    memcpy(trace.parts[trace.n++],o,6);return 1;
}
void pc_draw_menu_slider(PcMenu *){trace.slider=trace.n;}
void func_ov002_022ac03c(PcMenu *){trace.refresh++;}
int func_ov002_021afaf0(void){return 1+(seed&1);}
int func_ov002_021afbc4(void){return 1+seed%9;}
int func_ov002_0229d0b0(CardTiles *p,int id){CHECK(p==&data_ov002_022d1014);return (id%128)*128;}
int func_ov002_022a16b0(PcMenu *p){return p->row-6;}
void func_ov002_022a2a40(PcMenuPoint *p,PcMenu *,int i){p->x=48+i*32;p->y=80;}
int func_ov002_022abf88(PcMenu *,int i){return 4000+i;}
int func_ov002_022abfc0(PcMenu *,int){return flags;}
int func_ov002_022abff4(PcMenu *,int){return kind;}
int func_ov002_022ac028(PcMenu *,int i){return (seed+i)%100;}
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
        memset(&trace,0,sizeof trace);func_ov002_022ad7e4(&menu);
        CHECK(!memcmp(ref,&trace,sizeof trace) && !memcmp(host_palette+0x77c,palette,4));n++;
    }
    printf("%d solo strip frames\n",n);
}
