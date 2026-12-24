// Exercise the unmodified scene step table independently of the main dispatch.
#define main gx_program_main
#include "../main.c"
#undef main
#include "game/ov014_core.h"
#include "card_context.h"
#include <stdlib.h>
extern int Ov014_RunCharaMakeScene(void),creation_begin(void);
#define CHECK(e) do { if (!(e)) { fprintf(stderr,"Failed line %d: %s\n",__LINE__,#e); return 1; } } while (0)
int main(int argc,char **argv) {
    FILE *out=argc==2?fopen(argv[1],"wb"):NULL;
    CHECK(argc==1 || out);
    data_021040ac.frame=6332;
    data_02104f4c.language=data_02104f4c.nameLanguage=3;
    strcpy(data_02104f4c.name,"DeSmuME");
    CHECK(host_open() && card_open() && creation_begin());
    int before=-1,previous=0;
    int done=0;
    for (int t=0;t<300;t++) {
        int keys=0;
        if (scanf("%d",&keys)!=1) return 2;
        host_controls((Input){.pressed=keys&~previous});
        data_02104bac.held=keys;
        previous=keys;
        if (before!=gOv014_Scene.step) {
            before=gOv014_Scene.step;
            fprintf(stderr,"update %d scene step %d name %s\n",t,before,gOv014_Menu.name);
        }
        done=Ov014_RunCharaMakeScene();
        if (!t) {
            CHECK(*func_0202b100(4007));
            CHECK(data_0219a93c->dialog_count==596 && data_0219a93c->base_14 && data_0219a93c->table_10);
        }
        host_end_frame();
        if (out) {
            unsigned short rgb[2*N];
            for (int j=0;j<2*N;j++) {
                unsigned v=pixels[j];
                rgb[j]=((v>>19)&31)|((v>>6)&992)|((v<<7)&31744);
            }
            CHECK(fwrite(rgb,sizeof rgb,1,out)==1);
        }
        if (done) break;
    }
    if (out) fclose(out);
    CHECK(!data_0219a93c->ids && !data_0219a93c->dialog_count && !data_0219a93c->base_14);
    CHECK(done && gOv014_Player.started);
    fprintf(stderr,"saved %s looks=%08x\n",data_02104f4c.name,data_02104f4c.looks);
    CHECK(!strcmp(data_02104f4c.name,"DeSmuMa"));
    CHECK(data_02104f4c.looks==0x52008442);
    return 0;
}
