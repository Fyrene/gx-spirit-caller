#include "island.h"
#include "duel.h"
#include "room.h"
#include "story.h"
#include "platform.h"
#include "game/newgame.h"
#include <stdio.h>
#include <string.h>

CharaScene gOv014_Scene;
CharaMakePlayer gOv014_Player;
CharaMakeMenu gOv014_Menu;
static Input input;
static int selection;
enum { HAIR_KINDS=10, FACE_KINDS=10, CHANGED_HAIR=1, CHANGED_FACE=2, DIALOG_RUN=1 };
#define PLAY_SOUND(id) ((void)0)
#define Ov014_DrawChoice(menu,which) ((void)0)
#define Ov014_OpenDialog(d) (selection=1)
#define func_ov005_021ad018(name,mode) ((void)0)
#include "build/buttons.inc"

enum { WHITE=0xffffff, DARK=0x092149, ORANGE=0xf5ab39, BLUE=0x1e5893 };
static u32 rgb(u16 c) {
    return ((c&31)*255/31<<16)|(((c>>5)&31)*255/31<<8)|((c>>10)&31)*255/31;
}
void image(int start,const u16 *pic) {
    for (int i=0;i<N;i++) if (pic[i]!=65535) pixels[start+i]=rgb(pic[i]);
}
void box(int x,int y,int w,int h,u32 colour) {
    for (int j=y;j<y+h && j<2*H;j++)
        for (int i=x;i<x+w && i<W;i++) pixels[j*W+i]=colour;
}
void label(int x,int y,const char *s,u32 colour) {
    while (*s && x<=W-8) {
        const unsigned char *glyph=art.font[(unsigned char)*s++];
        for (int j=0;j<12;j++)
            for (int i=0;i<8;i++) if (glyph[j]&(128>>i)) pixels[(y+j)*W+x+i]=colour;
        x+=8;
    }
}
void button(int x,int y,int w,int h,const char *s,int selected) {
    box(x,H+y,w,h,selected?ORANGE:BLUE);
    box(x+2,H+y+2,w-4,h-4,selected?0xffe6aa:0xd9edff);
    label(x+(w-(int)strlen(s)*8)/2,H+y+(h-12)/2,s,DARK);
}
static int hit(int x,int y,int w,int h) {
    return input.touch && input.x>=x && input.x<x+w && input.y>=y && input.y<y+h;
}

int Ov014_InitCharaMake(void) {
    gOv014_Scene.nameFirst=gOv014_Scene.step==STEP_INIT;
    gOv014_Menu.toKeyboard=gOv014_Scene.nameFirst;
    gOv014_Scene.step=STEP_UPDATE-1;
    return 1;
}

int func_ov005_021acfb0(void) {
    static const char keys[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz01234567";
    char *name=gOv014_Menu.name;
    int len=(int)strlen(name);
    int c=input.letter;
    image(0,art.bg[0]);
    image(N,art.bg[1]);
    label(64,146,"Nom du duelliste",WHITE);
    label(56,H+5,name,WHITE);
    for (int i=0;i<60;i++) {
        int x=13+21*(i%10), y=22+24*(i/10);
        label(x+6,H+y+6,(char[]){keys[i],0},DARK);
        if (hit(x,y,21,24)) c=keys[i];
    }
    button(10,166,60,24,"Effacer",0);
    button(74,166,100,24,"Espace",0);
    button(178,166,68,24,"OK",len>0);
    if (hit(74,166,100,24)) c=' ';
    if (hit(10,166,60,24) || (input.pressed&2)) {
        if (len) name[len-1]=0;
    } else if (c>=32 && c<256 && len<16 && (len || c!=' ')) {
        name[len]=(char)c;
        name[len+1]=0;
    }
    return name[0] && (hit(178,166,68,24) || (input.pressed&1));
}

static void portrait(void) {
    CharaMakePlayer *p=&gOv014_Player;
    image(0,art.bg[2]);
    image(0,art.part[11+2*(p->hair-1)]);
    image(0,art.part[30]);
    image(0,art.part[31]);
    image(0,art.part[p->face-1]);
    image(0,art.part[10+2*(p->hair-1)]);
}

int Ov014_UpdateCharaMake(void) {
    CharaMakeMenu *m=&gOv014_Menu;
    if (gOv014_Scene.nameFirst) return 1;
    portrait();
    image(N,art.bg[3]);
    for (int i=0;i<3;i++) {
        int y=8+48*i;
        char value[24];
        if (!i) strcpy(value,m->name);
        else snprintf(value,sizeof value,"No.%02u",i==1?gOv014_Player.hair:gOv014_Player.face);
        label(18,H+y+5,art.labels[i==0?3:i==1?5:4],WHITE);
        label(18,H+y+21,value,ORANGE);
        if (!i) button(176,y,72,40,"Nom",m->row==0);
        else for (int j=0;j<2;j++)
            button(176+j*37,y,35,40,j?">":"<",m->row==i && m->column==j);
    }
    button(44,156,162,26,"OK",m->row==3);
    int key=input.pressed;
    if (m->dialog) {
        box(22,H+52,212,90,DARK);
        label(82,H+64,art.labels[6],WHITE);
        button(36,94,84,34,art.labels[0],!selection);
        button(136,94,84,34,art.labels[1],selection);
        if (key&48) selection^=1;
        if (hit(36,94,84,34)) return 1;
        if ((key&2) || hit(136,94,84,34)) m->dialog=0;
        if (key&1) {
            m->dialog=0;
            return !selection;
        }
        return 0;
    }
    if (key&64) m->row=(m->row+3)%4;
    if (key&128) m->row=(m->row+1)%4;
    if (key&48) m->column^=1;
    int press=key&1;
    if (hit(176,8,72,40)) { m->row=0; press=1; }
    if (hit(44,156,162,26)) { m->row=3; press=1; }
    for (int i=1;i<=2;i++)
        for (int j=0;j<=1;j++)
            if (hit(176+37*j,8+48*i,35,40)) {
                m->row=i;
                m->column=j;
                press=1;
            }
    return press && Ov014_PressMenuButton(m);
}

int Ov014_FinishCharaMake(void) {
    if (gOv014_Menu.toKeyboard) gOv014_Scene.step=STEP_KEYBOARD-1;
    else store_player(&gOv014_Menu);
    return 1;
}

int typing(void) { return gOv014_Scene.step==STEP_KEYBOARD; }
int game_tick(Input pad) {
    input=pad;
    if (!stage) {
        return title_dispatch(pad);
    } else if (stage==ISLAND) {
        island_tick(pad);
    } else if (stage==DUEL) {
        return duel_tick(pad);
    } else if (stage==ROOM) {
        return room_tick(pad);
    } else if (stage==STORY) {
        stage=story_tick(pad);
    } else if (stage==SCRIPT_ERROR) {
        return -1;
    } else if (stage==CREATION) {
        if (Ov014_RunCharaMakeScene()) stage=STORY;
    } else {
        static int page;
        if (pad.pressed&2 || hit(68,155,120,37)) { stage=ROOM; return 0; }
        if (pad.pressed&80 || hit(0,155,128,37)) page=(page+3)%4;
        if (pad.pressed&160 || hit(128,155,128,37)) page=(page+1)%4;
        portrait();
        box(0,H,256,H,DARK);
        label(12,H+5,art.labels[2],ORANGE);
        label(176,H+5,"40 cartes",WHITE);
        for (int i=0;i<10;i++) label(8,H+22+i*13,art.cards[10*page+i],WHITE);
        button(8,155,58,30,"<",0);
        button(190,155,58,30,">",0);
        label(116,H+164,(char[]){'1'+page,'/','4',0},WHITE);
        return 1;
    }
    return 0;
}
