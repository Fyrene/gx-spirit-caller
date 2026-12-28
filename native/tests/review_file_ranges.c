#include "game/scene2d.h"
#include "card.h"
#include <nitro/fs.h>
#include <stdio.h>
#include <string.h>
#define FS_SeekFile reference_seek
#include "../../src/main/FS_SeekFile.c"
#undef FS_SeekFile
#define FS_InitFile reference_init
#include "../../src/main/FS_InitFile.c"
#undef FS_InitFile

#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    const char *templates[]={"bin/GAME_Indx_#.bin","bin/GAME_Text_#.bin","/Mail/Mail_Text_#.bin"};
    for(int lang=0;lang<8;lang++) for(int k=0;k<3;k++) {
        gSave.language=lang;
        int raw[18]={0},localized[18]={0};
        FS_InitFile(raw);
        FS_InitFile(localized);
        CHECK(!FS_OpenFile(raw,templates[k]));
        if(lang<6) {
            char explicit_path[32];
            strcpy(explicit_path,templates[k]);
            *strchr(explicit_path,'#')="JEGFIS"[lang];
            CHECK(FS_OpenFile(raw,explicit_path));
        }
        CHECK(card_open_localized(localized,templates[k])==(lang<6));
        CHECK(!memcmp(raw,localized,sizeof raw));
    }
    gSave.language=0;
    int count=0, init=0, seek=0, close=0, flags=0, checks=0;
    char path[80];
    int fid,lo,hi;
    while(scanf("%d %d %d %79[^\r\n]",&fid,&lo,&hi,path)==4) {
        int f[18];
        memset(f,0xa5,sizeof f);
        Obj_t expected;
        memset(&expected,0xa5,sizeof expected);
        reference_init(&expected);
        FS_InitFile(f);
        init+=memcmp(f,&expected,sizeof expected)!=0;
        CHECK(!f[9] && !f[10] && !f[11] && f[8]==(int)0xa5a5a5a5u);
        CHECK(!FS_OpenFile(f,"/not-present.in-rom") && !f[2] && !f[3] && f[4]==14);
        f[3]=0x120;
        CHECK(FS_OpenFile(f,path) && f[9]==lo && f[10]==hi && f[11]==lo);
        CHECK(f[2]==1 && f[4]==6 && !f[5] && f[8]==fid);
        CHECK(f[12]==lo && f[13]==hi && f[14]==fid);
        for(int k=15;k<18;k++) CHECK(f[k]==(int)0xa5a5a5a5u);
        const char *forms[]={"rom:%s","RoM:/./%s","\\%s","rom:/bin/../%s","../%s",
                             "missing/../%s","rom://%s","bad:/%s","bin/GAME_Indx_#.bin"};
        for(unsigned k=0;k<sizeof forms/sizeof *forms;k++) {
            char alias[112];
            snprintf(alias,sizeof alias,forms[k],path);
            if(k==2) for(char *p=alias;*p;p++) {
                if(*p=='/') *p='\\';
                else if(*p>='a' && *p<='z') *p-='a'-'A';
            }
            int test[18],before[18];
            memset(test,0xa5,sizeof test);
            FS_InitFile(test);
            test[3]=0x120;
            memcpy(before,test,sizeof test);
            CHECK(FS_OpenFile(test,alias)==(k<5));
            CHECK(!memcmp(test,k<5?f:before,sizeof test));
        }
        flags+=f[3]!=0x110;
        int n=hi-lo;
        int deltas[]={-n-1,-n,-1,0,1,n/2,n,n+1};
        for(int origin=-1;origin<=3;origin++) for(int p=0;p<3;p++) {
            for(unsigned k=0;k<sizeof deltas/sizeof *deltas;k++) {
                int trial[18];
                memcpy(trial,f,sizeof f);
                trial[11]=lo+p*n/2;
                obj_t ref;
                memcpy(&ref,trial,sizeof ref);
                int expect=reference_seek(&ref,deltas[k],origin);
                int actual=FS_SeekFile(trial,deltas[k],origin);
                seek+=actual!=expect || trial[11]!=ref.cur;
                trial[11]=lo+p*n/2;
                int before[18];
                memcpy(before,f,sizeof before);
                before[11]=trial[11];
                CHECK(!memcmp(before,trial,sizeof before));
                checks++;
            }
        }
        /* Nonzero SDK fields expose a missing close transition. */
        f[2]=42; f[4]=6;
        int after[18];
        memcpy(after,f,sizeof after);
        after[2]=0; after[3]&=~0x30; after[4]=14;
        CHECK(FS_CloseFile(f));
        close+=memcmp(after,f,sizeof f)!=0;
        count++;
    }
    fprintf(stderr,"files=%d checks=%d init=%d flags=%d seek=%d close=%d\n",count,checks,init,flags,seek,close);
    CHECK(count==5152 && !(init||flags||seek||close));
    return 0;
}
