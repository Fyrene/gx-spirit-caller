#include "academy/game/ov013_core.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern int Tutorial_UpdateShown(void), Puzzle_UpdateShown(void);
extern int Tutorial_TakeCompleted(int), Puzzle_TakeCompleted(int);
extern int Store_GetPresentCount(void),Pack_TakeNewMark(int);
extern unsigned char Pack_GetPercent(int);
extern void SysWork_SetTime(unsigned);
extern void Tutorial_ListShown(int *,int *), Puzzle_ListShown(int *);

static unsigned char expected[sizeof(Save)];
static unsigned char *const raw=(unsigned char *)&gSave;
static int marks(void){
    int trials=0;
    for(int k=0;k<2;k++)for(int x=0;x<256;x++)for(int b=0;b<4;b++){
        memset(raw+0x18bc,0xa5,8);
        int offset=0x18c0+2*k;
        raw[offset]=x;
        memcpy(expected,raw,sizeof expected);
        int mask=1<<b;
        int first=(x&mask) && !(x&(mask<<4));
        if(first)expected[offset]|=mask<<4;
        int (*take)(int)=k?Puzzle_TakeCompleted:Tutorial_TakeCompleted;
        CHECK(take(b)==first && !memcmp(raw,expected,sizeof expected));
        CHECK(!take(b) && !memcmp(raw,expected,sizeof expected));
        trials+=2;
    }
    printf("%d completion reads\n",trials);
    return 0;
}
static int inventory(void){
    memset(raw,0,sizeof gSave);
    CHECK(!Pack_TakeNewMark(0));
    int trials=0;
    for(int i=0;i<26;i++)for(int mark=0;mark<=2;mark++){
        unsigned off=0x156c+i*28;
        memset(raw+0x156c,0x55,26*28);
        raw[off]=1;
        raw[off+24]=(17*i+mark)%101;
        raw[off+25]=mark;
        memcpy(expected,raw,sizeof expected);
        CHECK(Pack_GetPercent(i+1)==expected[off+24]);
        if(mark==1)expected[off+25]=0;
        CHECK(Pack_TakeNewMark(i+1)==(mark==1));
        CHECK(!Pack_TakeNewMark(i+1) && !memcmp(raw,expected,sizeof expected));
        trials++;
    }
    unsigned values[]={0,4999,5000,5001,9999,10000,0xffffffffu};
    unsigned seen=0;
    for(int d=0;d<7;d++)for(int late=0;late<2;late++)for(int time=0;time<=255;time++){
        memcpy(GetSystemWork()+0x8d4,&d,4);
        ((char *)GetSystemWork())[0x903]=late;
        SysWork_SetTime(time);
        int clerk=Store_GetClerk();
        CHECK(clerk>=0 && clerk<=3);
        seen|=1u<<clerk;
        for(int i=0;i<7;i++){
            unsigned a=values[i],b=values[(i+2)%7];
            memcpy(raw+0x1854,&a,4);
            memcpy(raw+0x1858,&b,4);
            CHECK(Store_GetPresentCount()==(int)((clerk==1?a:clerk?b:0)/5000u));
            trials++;
        }
    }
    CHECK(seen==15);
    printf("%d pack and clerk cases\n",trials);
    return 0;
}
/* Parse the EUR resource as 7 words per node, with node zero reserved. */
static unsigned word(const unsigned char *p){
    return p[0]|(unsigned)p[1]<<8|(unsigned)p[2]<<16|(unsigned)p[3]<<24;
}
static int trees(void){
    memset(raw,0,sizeof gSave);
    gSave.language=2;
    pc_bind_card_tables(&gOv013_Scene.gameText);
    int baseline=duel_live_bytes(0);
    unsigned char *a=duel_file_load("/DataRoom/tutotree.bin",4,0);
    unsigned char *b=duel_file_load("/DataRoom/puzzletree.bin",4,0);
    CHECK(a && b && duel_block_length(a)>=12 && duel_block_length(b)>=12);
    unsigned na=word(a+4),nb=word(b+4);
    CHECK(na && na<256 && nb && nb<=64);
    CHECK(duel_block_length(a)>=12+28*(na+1) && duel_block_length(b)>=12+28*(nb+1));
    int chapters[]={1,6,7,23,24,39,40,45};
    int trials=0;
    for(int test=0;test<256;test++){
        int chapter=chapters[test%8],level=test%32,clear=(test>>5)&1,marked=(test>>6)&1;
        gSave.system.chapter=chapter;
        gSave.level=level;
        ((char *)GetSystemWork())[0x8f9]=(char)(clear<<7);
        memset(raw+0x1868,0,72);
        memset(raw+0x1888,0xff,32);
        if(test&128)for(int j=0;j<32;j++)raw[0x1868+j]=(unsigned char)(0x81+j);
        if(test&128)raw[0x18af]=0x80;
        CardData_Load(gSave.language);
        for(unsigned j=1;j<=na;j++){
            unsigned req=word(a+12+28*j+16)&65535;
            if(req>=4000){CHECK(req<7040);Card_SetMark(req,0,marked);}
        }
        memcpy(expected,raw,sizeof expected);
        for(unsigned j=1;j<=na;j++){
            const unsigned char *node=a+12+28*j;
            unsigned req=word(node+16)&65535;
            int ready=req>=4000?marked:req==1?chapter>=7:req==2?chapter>=24:
                      req==3?clear:req==4?chapter>=40:1;
            if(word(node+12) || !ready || (expected[0x1868+j/8]&(1u<<(j%8))))continue;
            unsigned hops=0;
            for(unsigned k=j;k;k=word(a+12+28*k+4)){
                CHECK(k<=na && ++hops<=na);
                expected[0x1868+k/8]|=1u<<(k%8);
                expected[0x1888+k/8]&=~(1u<<(k%8));
            }
        }
        for(unsigned j=1;j<=nb;j++){
            const unsigned char *node=b+12+28*j;
            unsigned req=word(node+16),id=req&65535;
            CHECK(id<64);
            if(!word(node+12) && (!(req>>16) || (unsigned)level>(req>>16)))
                expected[0x18a8+id/8]|=1u<<(id%8);
        }
        int shown[8],read[8],puzzles[2];
        Tutorial_ListShown(shown,read);
        Puzzle_ListShown(puzzles);
        CHECK(!memcmp(shown,expected+0x1868,32) && !memcmp(read,expected+0x1888,32));
        CHECK(!memcmp(puzzles,expected+0x18a8,8));
        CardData_Free();
        int t=memcmp(expected+0x1868,raw+0x1868,32)!=0;
        int p=memcmp(expected+0x18a8,raw+0x18a8,8)!=0;
        CHECK(Tutorial_UpdateShown()==t && Puzzle_UpdateShown()==p);
        CHECK(!memcmp(raw,expected,sizeof expected));
        CHECK(!Tutorial_UpdateShown() && !Puzzle_UpdateShown());
        CHECK(!memcmp(raw,expected,sizeof expected));
        trials++;
    }
    duel_free(a);
    duel_free(b);
    CHECK(duel_live_bytes(0)==baseline);
    printf("%u tutorials, %u puzzles, %d snapshots\n",na,nb,trials);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(!marks() && !inventory() && !trees());
    return 0;
}
