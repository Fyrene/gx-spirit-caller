#include <stdlib.h>
#define main gx_program_main
#include "../main.c"
#undef main
#include "host2d.h"
#include "keyboard_refs.h"
#include "card.h"
#include "nitro/g2.h"

extern int data_ov005_021b1e6c[];
extern int func_ov005_021ad060(int *);
extern int func_ov005_021ad018(char *,int),func_ov005_021ad20c(int *);
extern int func_ov005_021ad284(int *);
extern int func_ov005_021af704(unsigned char *,int);
static int step(int *state,int key,int touch,int x,int y) {
    host_controls((Input){.pressed=key,.touch=touch,.x=x,.y=y});
    data_02104bac.held=key;
    return func_ov005_021ad284(state);
}
#define REQUIRE(e) do { if (!(e)) {fprintf(stderr,"Keyboard line %d: %s\n",__LINE__,#e);return 1;} } while (0)

extern int func_ov005_021acfb0(void);
extern int func_ov005_021ad048(void);
static int draw(const char *path,int phase,int frames) {
    char input[32]="DeSmuME"; // Default nickname on the independent reference firmware.
    FILE *out=fopen(path,"wb");
    REQUIRE(out && func_ov005_021ad018(input,3));
    REQUIRE(!func_ov005_021acfb0());
    int previous=0;
    for (int i=0;i<frames;i++) {
        data_021040ac.frame=phase+i;
        int keys,touch,x,y;
        REQUIRE(scanf("%d%d%d%d",&keys,&touch,&x,&y)==4);
        host_controls((Input){.pressed=keys&~previous,.touch=touch,.x=x,.y=y});
        data_02104bac.held=keys;
        previous=keys;
        REQUIRE(!func_ov005_021acfb0());
        host_present();
        u16 frame[2*N];
        for (int j=0;j<2*N;j++) {
            unsigned c=pixels[j];
            u16 rgb=((c>>19)&31)|((c>>6)&992)|((c<<7)&31744);
            frame[j]=rgb;
        }
        REQUIRE(fwrite(frame,sizeof frame,1,out)==1);
    }
    return fclose(out);
}
int main(int argc,char **argv) {
    static char name[32];
    int *s=data_ov005_021b1e6c;
    data_02104f4c.language=3;
    REQUIRE(host_open() && card_open() && card_load_game_text());
    if (argc==4) return draw(argv[1],atoi(argv[2]),atoi(argv[3]));
    func_02001a34(12);
    REQUIRE(func_02006c0c("/Duel2D/MOBJ/WL_Icons.LZ5bg",4,0));
    for (int cycle=0;cycle<80;cycle++) {
        memset(s,0,0x3d4);
        int accept=cycle%2;
        strcpy(name,"Z");
        REQUIRE(func_ov005_021ad018(name,accept?3:0));
        REQUIRE(func_ov005_021ad060(s));
        REQUIRE(!strcmp(name,(char *)(s+18)) && !keyboard_resources(s));
        for (int n=0;n<16;n++) REQUIRE(!step(s,0,0,0,0));
        REQUIRE(s[0]==1 && !*REG_MASTER_BRIGHT);
        REQUIRE(!step(s,2,0,0,0) && !((char *)(s+18))[0]);
        char *letters=func_0202c0c0(0xf7);
        REQUIRE(letters && strlen(letters)>4);
        if (cycle&2) {
            for (int i=0;i<4;i++) {
                REQUIRE(!step(s,0,1,20+i*21,30));
                REQUIRE(!step(s,0,1,20+i*21,30));
                REQUIRE(!step(s,0,0,0,0));
                REQUIRE(!step(s,0,0,0,0));
            }
        } else {
            for (int i=0;i<4;i++) {
                if (i) REQUIRE(!step(s,16,0,0,0));
                REQUIRE(!step(s,1,0,0,0));
                REQUIRE(!step(s,0,0,0,0));
            }
        }
        if (memcmp(s+18,letters,4)) fprintf(stderr,"cycle=%d text=%.4s expected=%.4s\n",cycle,(char *)(s+18),letters);
        REQUIRE(!memcmp(s+18,letters,4));
        REQUIRE(!step(s,2,0,0,0));
        REQUIRE(!memcmp(s+18,letters,3) && !((char *)(s+18))[3]);
        REQUIRE(func_ov005_021af704((unsigned char *)s,3)>0);
        if (accept) {
            REQUIRE(!step(s,8,0,0,0));
            REQUIRE(!step(s,1,0,0,0));
        } else {
            for (int i=0;i<4;i++) REQUIRE(!step(s,2,0,0,0));
        }
        REQUIRE(s[0]==2 && s[34]==accept);
        for (int n=0;n<16;n++) REQUIRE(step(s,0,0,0,0)==(n==15));
        REQUIRE(*REG_MASTER_BRIGHT==0x8010);
        REQUIRE(func_ov005_021ad20c(s)==accept);
        REQUIRE(!s[15] && !s[16] && !(REG_DISPCNT&0x1f00) && !(REG_DB_DISPCNT&0x1f00));
        if (accept) REQUIRE(!strncmp(name,letters,3) && !name[3]);
        else REQUIRE(!strcmp(name,"Z"));
    }
    puts("80 keyboard resource cycles, original layout, typing, deletion, accept and cancel passed");
    return 0;
}
