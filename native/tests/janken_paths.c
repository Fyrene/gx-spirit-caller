#include "game/ov003_core.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) {fprintf(stderr,"Janken line %d\n",__LINE__);return 1;} } while (0)
int main(void) {
    char *base[]={gOv003_PathCoinObj,gOv003_PathCoinCursor,gOv003_PathCoinKati,
        gOv003_PathSenkouBar,gOv003_PathSenkouBarCursor,gOv003_PathTimeObj};
    FILE *f=fopen("build/janken-files.txt","r");
    CHECK(f);
    for (int i=0;i<6;i++) {
        char buffers[4][64],name[68];
        SpriteFiles files={buffers[0],buffers[1],buffers[2],buffers[3]};
        Ov003_WriteSpritePaths(&files,base[i]);
        for (int j=0;j<4;j++) {
            CHECK(fgets(name,sizeof name,f));
            name[strcspn(name,"\r\n")]=0;
            CHECK(!strcmp(name,buffers[j]));
        }
        const char *stars=gOv003_StrengthTexts.texts[i];
        CHECK(strlen(stars)==10);
        for (int j=0;j<5;j++) CHECK(!memcmp(stars+j*2,gOv003_StrengthTexts.texts[j<i?5:0],2));
    }
    CHECK(fgetc(f)==EOF && !fclose(f));
    for(int width=6;width<=20;width+=14) {
        u16 map[4*32]={0};
        Ov003_WriteMap(NULL,map+33,17,width,2,1);
        for(int j=0;j<128;j++) {
            int x=j%32-1,y=j/32-1;
            CHECK(map[j]==(x>=0 && x<width && y>=0 && y<2 ? 0x1000+17+x+y*width : 0));
        }
    }
    puts("24 original Janken sprite paths, six relocated strengths and two text maps OK");
    return 0;
}
