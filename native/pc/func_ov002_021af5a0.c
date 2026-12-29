#include "game/ov002_duel.h"

typedef struct { int life, count, prev, state; char pad[0x20]; Ov002Slot cards[11]; char tail[0x75c]; } Player;

extern u32 gOv002_CardList[];

extern int gOv002_DuelInfo[];
extern int Ov002_ReadPuzzleLine(char *dst, int max, char **srcp);
extern int Ov002_ParsePuzzleLine(char *line);
extern void Ov002_QueueCommand(u16 a0,u16 a1,u16 a2,u16 a3);
#include "commands/screen.h"
void Ov002_LoadPuzzleDuel(char *src) {
    char buf[0x100];
    Ov002Node *e;
    int side, i;
    int j;
    unsigned n;
    gOv002_Duel.players[0].lifePoints=8000;
    gOv002_Duel.players[1].lifePoints=8000;
    gOv002_Duel.players[0].nextIndex=1;
    gOv002_Duel.players[1].nextIndex=1;
    Ov002_QueueCommand(1,0,0,0);
    while (Ov002_ReadPuzzleLine(buf,0x100,&src)) {
        if (Ov002_ParsePuzzleLine(buf)) break;
    }
    gOv002_Duel.players[0].lastIndex=gOv002_Duel.players[0].nextIndex-1;
    gOv002_Duel.players[1].lastIndex=gOv002_Duel.players[1].nextIndex-1;
    for(side=0;side<2;side++) {
        Ov002Slot *c = gOv002_Duel.players[side&1].slots;
        Player *p=(Player *)&gOv002_Duel.players[side&1];
        for(i=0;i<=10;i++) {

            int id=c->card.id;
            if(id) {
                c->card.id=0;

                int cmd=(side?0x8000:0)|0x44;
                int index=(u8)i;

                Ov002_QueueCommand((u16)cmd,index,(u16)id,(u16)(p->cards[0].active+p->cards[0].value*10));
                if(p->cards[0].counter) Ov002_QueueCommand((side?0x8000:0)|0x3a,(u16)index,(u16)p->cards[0].counter,(u16)(p->cards[0].counter>>16));
            }
            c++;
            p=(Player *)((char *)p+0x14);
        }
    }
    for(j=0,n=gOv002_CardList[3];(unsigned)j<n;) {
        e=&gOv002_Duel.nodes[j+1];
        int cmd=(e->value&0xff?0x8000:0)|0x36;
        int value=(u8)(e->value>>8)|((u8)e->kind<<8);
        Ov002_QueueCommand((u16)cmd,(u16)value,e->pair,0);
        n=gOv002_CardList[3];
        e->kind=0;
        j++;
    }
    side=gOv002_DuelInfo[4];
    gOv002_CardList[3]=0;
    gOv002_Duel.turnPlayer=side;
    Ov002_QueueCommand((gOv002_DuelInfo[4]?0x8000:0)|0x55,0,(u16)gOv002_Duel.players[gOv002_DuelInfo[4]&1].handCount,0);
    side=1-gOv002_Duel.turnPlayer;
    Ov002_QueueCommand((side?0x8000:0)|0x55,0,(u16)gOv002_Duel.players[side&1].handCount,0);
    gOv002_Duel.players[0].handCount=0;
    gOv002_Duel.players[1].handCount=0;
    if(gOv002_Duel.duelKind==3) {
        Ov002_QueueCommand((u16)((gOv002_Duel.phase+11)|(gOv002_DuelInfo[1]?0x8000:0)),0,0,0);
        gOv002_Duel.phase=7;
        Ov002_QueueCommand(0x66,0,5,0);
    }
    Ov002_StartScreenCommand(13,0,gOv002_Duel.players[0].lifePoints,0);
    Ov002_StartScreenCommand(13,1,gOv002_Duel.players[1].lifePoints,0);
    Ov002_StartScreenCommand(20,0,13,0);
    Ov002_StartScreenCommand(20,1,13,0);
    Ov002_StartScreenCommand(20,0,12,0);
    Ov002_StartScreenCommand(20,1,12,0);
    Ov002_StartScreenCommand(20,0,14,0);
    Ov002_StartScreenCommand(20,1,14,0);
    Ov002_StartScreenCommand(20,0,15,0);
    Ov002_StartScreenCommand(20,1,15,0);
}
