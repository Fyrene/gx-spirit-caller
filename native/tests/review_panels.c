/* Overlay 2 filter sheets. Compare the complete sub BG bank, including
 * gaps between icons, both character uploads and untouched map rows. */
#include "card.h"
#include "records.h"
#include "menu/menu.h"
#include "bg_banks.h"
#include "game/scene2d.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
static unsigned word(const unsigned char *p){
    unsigned v;
    memcpy(&v,p,4);
    return v;
}
typedef struct { unsigned char *file,*tiles; unsigned n,w,h; unsigned char *map; } Sheet;
static int load(Sheet *s,unsigned addr){
    char path[28];
    CHECK(card_overlay_data(2,addr-0x021aa4a0,path,sizeof path));
    CHECK(memchr(path,0,sizeof path));
    unsigned char *f=File_Load(path,4,0);
    CHECK(f && card_length(f)>=28);
    size_t off=16u+word(f+20);
    CHECK(off+32<=card_length(f));
    if(addr==0x022cbda0){
        CHECK(!memcmp(f+off,"OBJD",4) && word(f+off+12)==128 && word(f+off+28)==2048);
        CHECK(off+160+2048<=card_length(f));
        s->file=f; s->tiles=f+off+160; s->n=2048;
        return 0;
    }
    CHECK(!memcmp(f+off,"BGDT",4));
    s->map=f+off+28;
    s->w=word(f+off+16)&65535; s->h=word(f+off+16)>>16;
    CHECK(word(f+off+12)==2*s->w*s->h);
    size_t at=off+28+((word(f+off+12)+3)&~3u);
    s->n=word(f+off+24);
    CHECK(s->n && !(s->n%64) && at+s->n<=card_length(f));
    s->file=f; s->tiles=f+at;
    return 0;
}
static unsigned short expected[65536];
extern unsigned char host_palette[2048];
static unsigned char obj[0x20000];
static unsigned char palette[2048];
extern unsigned char host_sub_bg_ext[0x8000];
static unsigned char ext[0x8000];

static int stage(Sheet *s,unsigned offset,unsigned pal,unsigned short *map,unsigned w,unsigned h){
    CHECK(s->w==w && s->h==h && offset+s->n<=31*2048 && s->map[-20]==1);
    memcpy((unsigned char *)expected+offset,s->tiles,s->n);
    for(unsigned y=0;y<h;y++) for(unsigned x=0;x<w;x++){
        unsigned short cell;
        memcpy(&cell,s->map+2*(y*w+x),2);
        map[y*32+x]=cell+offset/64+pal*4096;
    }
    return 0;
}
static int frames(void){
    const unsigned address[]={0x022cbc38,0x022cbc54,0x022cbc70,0x022cbc88,
                              0x022cbca4,0x022cbcc0,0x022cbd84,0x022cbda0};
    Sheet s[8]={0};
    for(int i=0;i<8;i++) CHECK(!load(s+i,address[i]));
    unsigned char *bank=host_vram+0x80000;
    host_io[4096+14]=0x80;
    host_io[4096+15]=31;
    memset(ext,0xb6,sizeof ext);
    memcpy(host_sub_bg_ext,ext,sizeof ext);
    int cases=0;
    for(int k=0;k<6;k++) for(int row=0;row<=(k<4?0:28);row++){
        int limit=k<4?32:k==4?127:28-row;
        for(int n=0;n<=limit;n++){
            PcMenu m={.mode=k==0?32:k==1?11:k==2?-1:0,.row=row,.bits=n},ref;
            memset(m.icons,0x63,sizeof m.icons);
            memcpy(&ref,&m,sizeof m);
            memset(expected,0xa5,sizeof expected);
            memcpy(bank,expected,sizeof expected);
            memset(obj,0x79,sizeof obj);
            memcpy(host_obj_tiles[1],obj,sizeof obj);
            unsigned short *p=expected+31*1024;
            if(k<4){
                const unsigned pal[]={2,7,6,3};
                int direct=k==1 || k==2;
                CHECK(!stage(s+k,k==2?0x1040:0xdc40,pal[k],direct?p:ref.icons,32,direct?24:3));
                ref.f34=k==0?2:k==1?22:k==2?21:n;
                if(!k) memcpy(p,ref.icons,128);
                if(k==3){
                    memcpy(p,ref.icons,64);
                    int i=0;
                    for(;i<n-2;i++) memcpy(p+32*(i+1),ref.icons+32,64);
                    memcpy(p+32*(i+1),ref.icons+64,64);
                }
                Ov002_DrawDialogFrame(&m,n);
            } else if(k==4){
                CHECK(!stage(s+4,0xa040,4,p+32*row+4,24,4));
                CHECK(!stage(s+5,0xb840,4,ref.icons,24,4));
                for(int bit=0;bit<7;bit++) if(n&(1<<bit))
                    for(int t=0;t<16;t++)
                        p[32*(row+t/4)+4+4*bit+t%4]=0x42e1+4*bit+t%4+24*(t/4);
                Ov002_DrawPhaseChoices(&m);
            } else {
                CHECK(!stage(s+6,0xc440,3,ref.icons,32,3));
                memcpy(obj+0xc980,s[7].tiles,s[7].n);
                for(int j=0;j<n+2;j++)
                    memcpy(p+32*(row+2+j),ref.icons+(j==0?0:j==n+1?64:32),64);
                Ov002_DrawReplyFrame(&m,n);
            }
            CHECK(!memcmp(&ref,&m,sizeof ref));
            CHECK(!memcmp(expected,bank,sizeof expected));
            CHECK(!memcmp(obj,host_obj_tiles[1],sizeof obj));
            CHECK(!memcmp(ext,host_sub_bg_ext,sizeof ext));
            CHECK(!memcmp(host_palette,palette,sizeof palette));
            cases++;
        }
    }
    for(int i=0;i<8;i++) Memory_Free(s[i].file);
    printf("%d duel panel layouts, eight EUR sheets\n",cases);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    void (*draw[])(PcMenu *)={Ov002_DrawTypeChoices,Ov002_DrawAttributeChoices,Ov002_DrawDieFaceChoices};
    const int gap[]={92,36,24};
    unsigned char *bank=host_vram+0x80000;
    host_io[4096+13]=31;
    memset(palette,0x93,sizeof palette);
    memcpy(host_palette,palette,sizeof palette);
    int cases=0;
    for(int k=0;k<3;k++){
        Sheet s[2];
        CHECK(!load(s,0x022cbcdc+56*k) && !load(s+1,0x022cbcf8+56*k));
        for(int row=0;row<=18;row++) for(int b=0;b<66;b++){
            unsigned mask=b<32?1u<<b:b<64?~(1u<<(b-32)):b==64?0:~0u;
            PcMenu m={.bits=mask,.row=row},before;
            memcpy(&before,&m,sizeof m);
            memset(bank,0xa5,sizeof expected);
            memcpy(expected,bank,sizeof expected);
            unsigned short *p=expected+31*1024+row*32;
            memset(p,0,(18-row)*64);
            int start=26*row+1;
            for(int j=0;j<2;j++){
                unsigned offset=(start+j*gap[k])*64;
                CHECK(offset+s[j].n<=31*2048);
                memcpy((unsigned char *)expected+offset,s[j].tiles,s[j].n);
            }
            for(int i=0;i<(k?6:20);i++){
                unsigned dim=k?((unsigned short)(~mask>>16)>>(i+1))&1:(~mask>>(i+1))&1;
                unsigned value=(start+4*i+dim*gap[k])|0x2000;
                unsigned short *q=p+(k?7+i*3:6+i/10*64+i%10*2);
                for(int t=0;t<4;t++) q[t/2*32+t%2]=value+t;
            }
            draw[k](&m);
            CHECK(!memcmp(&before,&m,sizeof m));
            CHECK(!memcmp(expected,bank,sizeof expected));
            CHECK(!memcmp(host_palette,palette,sizeof palette));
            cases++;
        }
        Memory_Free(s[1].file);
        Memory_Free(s[0].file);
    }
    CHECK(!frames() && !memcmp(host_palette,palette,sizeof palette));
    printf("%d filter panels, six EUR tile sheets\n",cases);
    return 0;
}
