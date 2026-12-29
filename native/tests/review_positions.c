#include "board_message.h"
#include "records.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
#define Ov002_GetDuelEffectPosition reference_location
#include "../../src/overlay002/Ov002_GetDuelEffectPosition.c"
#undef Ov002_GetDuelEffectPosition
__typeof__(gOv002_AttackSoundTicksAtStart) gOv002_AttackSoundTicksAtStart;
extern int Ov002_GetDuelEffectPosition(char *,int,int,int,void *);
extern int reference_pair(char *,unsigned short,unsigned short);
_Static_assert(sizeof(BoardCard)==2 && offsetof(BoardMessage,source)==0xc72 &&
               offsetof(BoardMessage,from)==0xc94 && offsetof(BoardMessage,offsets)==0xd08,
               "two widened pointers before position fields");
static _Alignas(8) char eur[0xd0c];
static BoardMessage msg;
static void store(char *p,int n){ memcpy(p,&n,4); }
static void setup(int v){
    gOv002_DuelInfo[1]=v&1;
    for(int s=0;s<2;s++){
        char *q=gOv002_HandViews+s*0xcc;
        store(q+0xa4,(v+s*3)%14);
        store(q+0xa8,(v+s)%7);
        for(int j=0;j<4;j++){
            short size=(v+j*19+s)%82;
            memcpy(gOv002_BoardView.rows[s][j]+42,&size,2);
        }
    }
    unsigned short sel=((v>>1)&1)|((v%7==0?4:11)<<1)|(((v>>2)&255)<<6);
    memcpy(data_ov002_022d1910+0x90,&sel,2);
    for(int j=0;j<3;j++)
        store(eur+0xd00+4*j,msg.offsets[j]=(v>>j)&1);
}
int main(int argc,char **argv){
    short xyz[16][3];
    CHECK(argc==2 && duel_records_load("duel-records.bin"));
    FILE *f=fopen(argv[1],"rb");
    CHECK(f && fread(xyz,1,sizeof xyz,f)==sizeof xyz && fgetc(f)==EOF && !fclose(f));
    for(int i=0;i<16;i++){
        CHECK(gOv002_DuelEffectAreaPositions[i][0]==xyz[i][0]);
        CHECK(gOv002_EffectAreaPosition_Y[i][0]==xyz[i][1]);
        CHECK(gOv002_EffectAreaPositions_Z[i][0]==xyz[i][2]);
    }
    memcpy(&gOv002_AttackSoundTicksAtStart.x,xyz[11],6);
    for(int k=0;k<1024;k++){
        setup(k);
        for(int side=0;side<2;side++) for(int slot=-1;slot<=16;slot++){
            int a[5]={7,0,0,0,9}, b[5]={7,0,0,0,9};
            CHECK(reference_location(eur,side,slot,k%80,a+1)==1);
            CHECK(Ov002_GetDuelEffectPosition((char *)&msg,side,slot,k%80,b+1)==1);
            CHECK(!memcmp(a,b,sizeof a));
        }
    }
    for(unsigned i=0;i<65536;i++){
        memset(&msg,0xa5,sizeof msg);
        memset(eur,0xa5,sizeof eur);
        setup(i);
        BoardMessage expected=msg;
        unsigned short a=i,b=(i*173+71)&65535;
        BoardCard src,dst;
        memcpy(&src,&a,2);
        memcpy(&dst,&b,2);
        CHECK(reference_pair(eur,a,b)==1);
        CHECK(Ov002_SetDuelEffectLocations(&msg,src,dst)==1);
        memcpy(&expected.source,eur+0xc6a,2);
        memcpy(&expected.destination,eur+0xc6c,2);
        memcpy(expected.from,eur+0xc8c,12);
        memcpy(expected.to,eur+0xc98,12);
        CHECK(!memcmp(&expected,&msg,sizeof msg));
    }
    puts("16 EUR triples, 36864 location vectors and 65536 message pairs");
}
