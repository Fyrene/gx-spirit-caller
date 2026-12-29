/* Non-affine SpriteList_AddCell, including the final EUR 0207f934 rounding.
 * Use real six-byte NCER entries, independently calculate the hardware words. */
#include "cell_oam.h"
#include "cell_set.h"
#include "title/title_files.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
extern int CellAnimation_GetFrameCount(CellAnimation *);
extern unsigned char host_oam[];
extern int gLayerSpriteMappings[2];
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"submission %d: %s\n",__LINE__,#x); return 1; } } while (0)
static int pixel(int x) {
    int y=x+2048;
    return y<0 ? -((-y+4095)/4096) : y/4096;
}
int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    int before=duel_live_bytes(0);
    const SpriteFiles *files=pc_title_files(3,0);
    SpriteFiles paths={.ncer=files->ncer,.nanr=files->nanr};
    AnimationBank *bank;
    CellBank *cells;
    CellAnimation *sprites[24]={0};
    void *loaded[2];
    pc_load_cell_set(&bank,&cells,sprites,24,0,0,ENGINE_SUB,&paths,0,0,loaded);
    CellAnimation *origin=NULL;
    for (int i=0;i<24 && sprites[i] && !origin;i++)
        for (int j=0;j<CellAnimation_GetFrameCount(sprites[i]);j++) {
            CellAnimation_SetFrame(sprites[i],j);
            if (!sprites[i]->cell) { origin=sprites[i]; break; }
        }
    CHECK(origin);
    SpriteList_Create(3);
    static const int offsets[]={0,2047,2048,2049,4095,-1,-2048,-2049,-4096};
    unsigned mismatches=0,checks=0,submissions=0;
    for (unsigned e=0;e<2;e++) {
        unsigned eng=e+1;
        for (int mapping=0;mapping<=2;mapping+=2) {
            gLayerSpriteMappings[e]=mapping;
            gLayerSpriteMappings[1-e]=2-mapping;
            for (unsigned cell=0;cell<4;cell++) {
                PcCellParts parts;
                CHECK(pc_bank_cell(bank,cell,&parts) && parts.count && parts.count<=32);
                for (int mode=0;mode<2;mode++) for (int i=0;i<9;i++) for (int j=0;j<9;j++) {
                    int xy[]={255*4096+offsets[i],-4096+offsets[j]};
                    int pri=(i+j)&3, pal=i&1 ? 512*3 : 32*5;
                    const int pic=0x1c000+128;
                    unsigned char neighbor[1024];
                    memcpy(neighbor,host_oam+(1-e)*1024,1024);
                    SpriteList_Clear(eng);
                    if (mode)
                        pc_submit_cell_mode(eng,origin,cell,xy,5,pri,pic,pal,mode);
                    else
                        pc_submit_cell(eng,origin,cell,xy,5,pri,pic,pal);
                    SpriteList_Send(eng);
                    CHECK(!memcmp(neighbor,host_oam+(1-e)*1024,1024));
                    submissions++;
                    for (unsigned k=0;k<parts.count;k++) {
                        u16 want[3],got[3];
                        memcpy(want,parts.data+k*6,6);
                        memcpy(got,host_oam+1024*e+k*8,6);
                        want[0]=(want[0]&0xe300)|(mode<<10)|((want[0]+pixel(xy[1]))&255);
                        want[1]=(want[1]&0xfe00)|((want[1]+pixel(xy[0]))&511);
                        int tile=((want[2]&1023)+pic/(32<<mapping))%1024;
                        int color=((want[2]>>12)+pal/(pal>=512 ? 512 : 32))%16;
                        want[2]=tile|(pri<<10)|(color<<12);
                        checks++;
                        if (memcmp(want,got,6) && !mismatches++)
                            fprintf(stderr,"engine %u cell %u offsets %d %d got %04x %04x %04x expected %04x %04x %04x\n",
                                eng,cell,offsets[i],offsets[j],got[0],got[1],got[2],want[0],want[1],want[2]);
                    }
                }
            }
        }
        SpriteList_Free(eng);
    }
    SpriteSet_Free(bank,sprites,loaded);
    CHECK(duel_live_bytes(0)==before);
    printf("%u submissions, %u/%u part mismatches\n",submissions,mismatches,checks);
    return mismatches!=0;
}
