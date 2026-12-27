#include "list/game/ov015_core.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"widgets:%d %s\n",__LINE__,#x); return 1; } } while (0)
static u16 data[6][128][3];
static int check_cell(int area,int press,int base,int room) {
    Sprite buffer[130],expected[130],*next=buffer+1;
    memset(buffer,0x55,sizeof buffer);
    memcpy(expected,buffer,sizeof buffer);
    int left=0,top=0,available=room,count;
    if (area<0) {
        TouchButton b={.kind=BUTTON_PUSH,.state=press,.x=253,.y=189};
        b.cells[0]=(PcCellParts){(const u8 *)data[0],128};
        b.cells[1]=(PcCellParts){(const u8 *)data[1],128};
        left=253;
        top=189;
        count=Ov015_AddButtonSprite(&b,&next,&available);
    } else {
        RangeScrollBar bar={0};
        for (int i=0;i<6;i++) bar.cells[i]=(PcCellParts){(const u8 *)data[i],128};
        for (int i=0;i<SCROLL_AREAS;i++) {
            bar.base.areas[i].left=5*i;
            bar.base.areas[i].top=7*i;
        }
        bar.touched[area]=press;
        bar.base.value=78;
        left=5*(area==SCROLL_AREAS ? SCROLL_AREA_TRACK : area);
        top=area==SCROLL_AREAS ? 7*SCROLL_AREA_TRACK+78 : 7*area;
        count=Ov015_AddScrollBarSprite(&bar,area,base,&next,&available);
    }
    CHECK(count==room && available==0 && next==buffer+1+room);
    for (int j=0;j<room;j++) {
        const u16 *p=data[base+press][j];
        u16 x=(p[1]&0xfe00)|((p[1]+left)&511);
        u16 y=(p[0]&0xff00)|((p[0]+top)&255);
        expected[j+1].attr01=y|((u32)x<<16);
        expected[j+1].attr2=p[2];
    }
    CHECK(!memcmp(buffer,expected,sizeof buffer));
    return 0;
}
int main(void) {
    int checks=0;
    for (int i=0;i<6;i++) for (int j=0;j<128;j++) {
        data[i][j][0]=0x4500+2*j;
        data[i][j][1]=0x8400+4*j;
        data[i][j][2]=i*128+j;
    }
    for (int a=-1;a<=SCROLL_AREAS;a++) for (int p=0;p<=1;p++)
    for (int c=0;c<(a<0 ? 2 : 6);c+=2) for (int n=0;n<=128;n++) {
        CHECK(!check_cell(a,p,c,n));
        checks++;
    }
    for (int height=1;height<=24;height++) for (int i=0;i<height;i++) {
        Cursor cur={0};
        cur.area.bottom=height*8;
        cur.rowHeight=8;
        Ov015_SetCursorRow(&cur,i);
        CHECK(cur.row==i && Ov015_MoveCursorDown(&cur)==(i+1<height));
        if (i+1<height) CHECK(cur.timer==5*4096 && cur.state==CURSOR_GOES_DOWN);
        CHECK(Ov015_MoveCursorUp(&cur)==(i!=0));
        if (i) CHECK(cur.timer==5*4096 && cur.state==CURSOR_GOES_UP);
    }
    for (int n=0;n<64;n++) for (int i=-1;i<=65;i++) {
        RangeScrollBar bar={0};
        bar.base.thumbEnd.top=125;
        bar.base.thumb.top=5;
        bar.page=20;
        Ov015_SetScrollRange(&bar,1,n+1);
        Ov015_SetScrollValue(&bar,i);
        int clamped=i<1 ? 1 : i>n+1 ? n+1 : i;
        CHECK(Ov015_GetScrollValue(&bar)==clamped);
        CHECK(bar.base.value==(n ? 120*(clamped-1)/n : 0));
        CHECK(bar.base.page==(!n ? 0 : n<=10 ? 120 : 1200/n));
    }
    printf("%d bounded sprite writes, 300 cursor rows and 4288 scroll inputs OK\n",checks);
    return 0;
}
