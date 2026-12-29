#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define NNS_G2dEntryOamManagerAffine submit_matrix
#define NNS_G2dEntryOamManagerOam submit_sprite
#define Ov002_AcquireSmallCardTiles get_tile
#define Ov002_GetCardAnimationDelay get_priority
#define Ov002_GetPileBasePosition point_out
#define G2x_SetBlendAlpha_ blend
#include "pc/board_rotation.c"
#include "pc/func_ov002_0229d5c0.c"
#include "pc/func_ov002_0229ec04.c"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
static short gSinCosTable[8192];
static int index0;
static struct {int matrix[2][4],count,n,blend,key;unsigned char oam[6];} trace;
uint16_t submit_matrix(void *p,const void *matrix){
    CHECK(p==gOv002_BoardOamManager && trace.count<2);
    memcpy(trace.matrix[trace.count],matrix,16);return (index0+trace.count++)&31;
}
int submit_sprite(void *p,const void *s,int n){
    CHECK(p==gOv002_BoardOamManager && n==1 && !trace.n++);
    memcpy(trace.oam,s,6);return 1;
}
void blend(volatile void *reg,int a,int b,int x,int y){
    CHECK(reg==host_io+0x1050 && !a && b==63 && x+y==16);
    trace.blend=x+1;
}
int get_tile(Tbl *tbl,int id){CHECK(tbl==&gOv002_SmallCardCache);trace.key=id;return (id%128)*128;}
int get_priority(void *v){return ((Node *)v)->status;}
static Vec given_pos(int side,int slot){return (Vec){side*224+slot,slot*9-12};}
void point_out(Vec *v,int side,int slot){*v=given_pos(side,slot);}
/* EUR */
int main(int argc,char **argv){
    CHECK(argc==2);
    FILE *f=fopen(argv[1],"rb");
    CHECK(f && fread(gSinCosTable,sizeof gSinCosTable,1,f)==1 && !fclose(f));
    for(unsigned i=0;i<4096;i++)CHECK(pc_sine(i)==gSinCosTable[2*i] && pc_cosine(i)==gSinCosTable[2*i+1]);
    unsigned char ref[sizeof trace];
    int nodes=0,poses=0;
    for(index0=0;index0<31;index0++){
        memset(&trace,0,sizeof trace);eur_rot();memcpy(ref,&trace,sizeof ref);
        int a=gOv002_CardRotationAffines[0],b=gOv002_CardRotationAffines[1];
        memset(&trace,0,sizeof trace);Ov002_PrepareCardRotations();
        CHECK(a==index0 && b==a+1 && gOv002_CardRotationAffines[0]==a && gOv002_CardRotationAffines[1]==b);
        CHECK(!memcmp(ref,&trace,sizeof trace));
        for(int angle=0;angle<32;angle++)for(int view=0;view<16;view++)for(int face=0;face<2;face++)
        for(int fade=0;fade<=32;fade++){
            Node p={.active=index0!=0,.angle=angle,.view=view,.flags=face<<14,.key=4011+angle,
                .x=angle*17-9,.y=view*21-5,.status=index0%3-1,.fade=fade};
            memset(&trace,0,sizeof trace);eur_draw(&p);memcpy(ref,&trace,sizeof ref);
            memset(&trace,0,sizeof trace);Ov002_DrawBoardCard(&p);
            CHECK(!memcmp(ref,&trace,sizeof trace));nodes++;
        }
    }
    for(int local=0;local<2;local++)for(int bits=0;bits<64;bits++){
        gOv002_DuelInfo[1]=local;
        for(int n=-32768;n<=32767;n++){
            Obj o={.side=bits&1,.kind=bits>>1,.amount=n};
            Vec real,want=eur_pos(&o);
            Ov002_GetPileTopPosition(&real,&o);
            CHECK(real.x==want.x && real.y==want.y);poses++;
        }
    }
    printf("%d board nodes, %d offsets\n",nodes,poses);
}
