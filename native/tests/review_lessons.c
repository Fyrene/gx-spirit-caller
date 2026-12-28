#include "academy/game/ov013_core.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern void Ov010_MakeTutorialPath(char *,int);
extern int Ov010_GetTutorialTextSize(int,int);
extern int Ov010_ReadTutorialText(int,void *,int);

int main(int argc,char **argv) {
    CHECK(argc==2 && card_open_eur(argv[1]));
    for(int lang=0;lang<6;lang++) {
        gSave.language=lang;
        for(int file=0;file<3;file++) {
            char path[34];
            memset(path,'!',sizeof path);
            Ov010_MakeTutorialPath(path+1,file);
            CHECK(path[0]=='!' && path[33]=='!' && memchr(path+1,0,32));
            puts(path+1);
        }
        for(int kind=0;kind<2;kind++) for(int row=0;row<209;row++) {
            int size=Ov010_GetTutorialTextSize(kind,row);
            unsigned char buf[1040];
            CHECK(size>=0 && size<=1024);
            memset(buf,0xa5,sizeof buf);
            CHECK(Ov010_ReadTutorialText(kind,buf+8,row)==size);
            for(int i=0;i<8;i++) CHECK(buf[i]==0xa5);
            for(size_t i=8+size;i<sizeof buf;i++) CHECK(buf[i]==0xa5);
            printf("%d %d %d %d ",lang,kind,row,size);
            for(int i=0;i<size;i++) printf("%02x",buf[8+i]);
            puts(".");
        }
    }
    return 0;
}
