#include "card.h"
#include <stdio.h>
#include <string.h>
#define Compression_FindLongestMatch eur_match
#include "../../src/main/Compression_FindLongestMatch.legacy.c"
#undef Compression_FindLongestMatch
extern u32 Compression_FindLongestMatch(const u8 *,const u8 *,u32,u16 *);
extern void Runtime_SetRandomSeed(u32);
extern int rand(void),gRandSeed;
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} }while(0)

static int seeds(void){
    /* 020a9950 is a single word store through the same address the LCG
       loads and updates. No host pointer is stored in this word. */
    const u32 code[]={0xe59f2020,0xe59f0020,0xe5923000,0xe59f101c,
        0xe0000093,0xe2800039,0xe2800a03,0xe5820000,0xe0010820,0xe12fff1e,
        0x02102aa0,0x41c64e6d,0x7fff,0xe59f1004,0xe5810000,0xe12fff1e,0x02102aa0};
    u32 actual[17];
    CHECK(card_main_data(0x020a991c,actual,sizeof actual) && !memcmp(code,actual,sizeof code));
    for(unsigned i=0;i<65536;i++)for(unsigned high=0;high<4;high++){
        u32 value=i|((high==0?0:high==1?65535:high==2?i:65535-i)<<16);
        Runtime_SetRandomSeed(value);
        CHECK(!memcmp(&value,&gRandSeed,sizeof value));
        for(int step=0;step<4;step++){
            value=value*0x41c64e6du+12345u;
            CHECK(rand()==(int)((value>>16)&0x7fff));
            CHECK(!memcmp(&value,&gRandSeed,sizeof value));
        }
    }
    puts("262144 seed writes and 1048576 draws matched the EUR instruction contract");
    return 0;
}
static int windows(void){
    /* Keep a real 4096-byte prefix so even the original unbounded
       subtraction stays inside the same array at stream offset zero. */
    static u8 storage[WINDOW_SIZE+8192+32];
    u8 *begin=storage+WINDOW_SIZE;
    unsigned rows=0,hits=0;
    for(unsigned pattern=0;pattern<5;pattern++){
        for(unsigned i=0;i<sizeof storage;i++){
            storage[i]=(u8)(pattern==0?0:pattern==1?i%2:pattern==2?i%17:
                             pattern==3?i/7:(i*97u)^(i>>3));
        }
        for(unsigned pos=0;pos<=8192;pos++)for(unsigned j=0;j<8;j++){
            const unsigned sizes[]={0,1,2,3,4,17,18,31};
            u16 a=0xfedc,b=a;
            u32 ref=eur_match(begin,begin+pos,sizes[j],&a);
            u32 got=Compression_FindLongestMatch(begin,begin+pos,sizes[j],&b);
            CHECK(ref==got && a==b);
            if(got){
                CHECK(b>=2 && b<=pos && b<=4096 && got<=18 && got<=sizes[j]);
                if(!pattern)CHECK(b==(pos>4096?4096:pos));
                hits++;
            }else CHECK(b==0xfedc);
            rows++;
        }
    }
    printf("%u EUR compression rows, %u matches\n",rows,hits);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    CHECK(!seeds() && !windows());
    return 0;
}
