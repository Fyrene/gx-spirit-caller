#include "card.h"
#include "duel_card_tables.h"
#include "card_readers.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
extern void *Card_LoadTexture128(int);
extern void Ov010_UnpackCardPicture(void *,void *);
#include "../pc/graphics_file.h"
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d id %d %s\n",__LINE__,id,#x);return 1;} } while(0)
static unsigned char raw[12000];
static unsigned short pixels[128*128+2];
static unsigned modes[4], seen[1460];
static unsigned half(const unsigned char *p){return p[0]+256u*p[1];}
static int picture(int id,unsigned bytes,void *file){
    const unsigned char *img=raw+bytes-6144;
    CHECK((unsigned char *)GraphicsFile_GetPalette(file)==(unsigned char *)file+28);
    memset(pixels,0xaa,sizeof pixels);
    Ov010_UnpackCardPicture(pixels+1,file);
    CHECK(pixels[0]==0xaaaa && pixels[16385]==0xaaaa);
    for(unsigned i=0;i<16384;i++){
        unsigned x=i%128,y=i/128,block=32*(y/4)+x/4;
        unsigned info=half(img+4096+2*block),mode=info>>14;
        unsigned index=(img[block*4+y%4]>>(2*(x%4)))&3;
        unsigned start=28+4*(info&16383);
        if(!(i%4) && !(y%4)) modes[mode]++;
        unsigned value=0;
        if(mode>=2 || index!=3){
            value=0x8000;
            if(index<2 || !(mode&1)){
                CHECK(start+2*index+2<=bytes-6164);
                value|=half(raw+start+2*index);
            } else {
                CHECK(start+4<=bytes-6164);
                /* EUR software uses 3:4 for the final mixed colour. */
                unsigned a=mode==1?4:index==2?5:3,b=mode==1?4:index==2?3:4;
                for(int bit=0;bit<=10;bit+=5){
                    unsigned c=(half(raw+start)>>bit)&31,d=(half(raw+start+2)>>bit)&31;
                    value|=((a*c+b*d)/8)<<bit;
                }
            }
        }
        CHECK(pixels[i+1]==value);
    }
    return 0;
}
int main(int argc,char **argv){
    int id=0;
    CHECK(argc==3 && card_open_eur(argv[1]));
    FILE *f=fopen(argv[2],"rb");
    unsigned short ids[3040];
    unsigned offsets[1461];
    CHECK(f && fread(ids,sizeof ids,1,f)==1 && fread(offsets,sizeof offsets,1,f)==1);
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    CardData_Load(1);
    int baseline=duel_live_bytes(0);
    for(id=4000;id<7040;id++){
        unsigned row=ids[id-4000];
        CHECK(row<1460 && Card_GetIndex(id)==row);
        unsigned size=offsets[row+1]-offsets[row];
        CHECK(size>=6192 && size<=sizeof raw && !fseek(f,sizeof ids+sizeof offsets+offsets[row],SEEK_SET));
        CHECK(fread(raw,size,1,f)==1);
        void *file=Card_LoadTexture128(id);
        CHECK(file && duel_block_length(file)>=size && !memcmp(file,raw,size));
        if(!seen[row]++) CHECK(!picture(id,size,file));
        Task_InvokeLocked(file);
        CHECK(duel_live_bytes(0)==baseline);
    }
    for(int i=0;i<1460;i++) CHECK(seen[i]);
    CardData_Free();
    CHECK(!fclose(f));
    printf("3040 loads, 1460 pictures, 23920640 pixels, modes %u/%u/%u/%u\n",
           modes[0],modes[1],modes[2],modes[3]);
    return 0;
}
