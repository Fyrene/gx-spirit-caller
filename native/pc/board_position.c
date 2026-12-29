#include "board_message.h"
#include <string.h>

typedef struct { int x,y,z; } Vec;
typedef BoardCard Card;
/* The fallback XYZ triple aliases row 11 of the EUR position table. */
extern short gOv002_DuelEffectAreaPositions[][3], gOv002_EffectAreaPosition_Y[][3], gOv002_EffectAreaPositions_Z[][3];
extern char gOv002_HandViews[];
extern char data_ov002_022d1910[];
extern struct { char pad[0x280]; char rows[2][4][0x2c]; } gOv002_BoardView;
extern int gOv002_DuelInfo[];
static inline char *row(char *base,int side,int slot) { char *q=base; if(slot>=12) q=q+0x280+side*0xb0+(slot-12)*0x2c; else q=0; return q; }
int Ov002_GetDuelEffectPosition(char *p,int side,int slot,int index,void *out) {
    Vec v;
    Card c;
    if (slot < 0 || slot >= 16) {
        v.x=gOv002_DuelEffectAreaPositions[11][0];
        v.y=gOv002_EffectAreaPosition_Y[11][0];
        v.z=gOv002_EffectAreaPositions_Z[11][0];
        memcpy(out,&v,sizeof v);
        return 1;
    }
    v.x=gOv002_DuelEffectAreaPositions[slot][0];
    v.y=gOv002_EffectAreaPosition_Y[slot][0];
    v.z=gOv002_EffectAreaPositions_Z[slot][0];
    if (slot == 11) {
        char *q=gOv002_HandViews+side*0xcc;
        int count=*(int *)(q+0xa4);
        memcpy(&c,data_ov002_022d1910+0x90,sizeof c);
        if (count>=8) count=8;
        index-=*(int *)(q+0xa8);
        if(count>0) v.x+=(2*index-(count-1))*30;
        if(c.slot==11 && c.side==side) {
            c.index-=*(int *)(q+0xa8);
            if(((BoardMessage *)p)->offsets[c.index%3]!=0) {
                if(index<c.index) v.x-=8;
                else if(index>c.index) v.x+=8;
            }
        }
    } else if ((unsigned)(slot-12)<=3) {
        char *q;
        int n;
        q=row((char *)&gOv002_BoardView,side,slot);
        n=*(short *)(q+0x2a);
        if(n>40) n=40;
        v.y+=n*20/40;
    }
    if(side==(gOv002_DuelInfo[1]^1)) {v.x=-v.x;v.z=-v.z;}
    memcpy(out,&v,sizeof v);
    return 1;
}
