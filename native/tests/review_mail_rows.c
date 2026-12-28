#include "list/game/ov005_core.h"
#include "game/scene2d.h"
#include "card.h"
#include "list/mail.h"
#include "save/mail.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stddef.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
_Static_assert(offsetof(Save,name)==0x2105989-0x2104f4c && sizeof(PcMailEntry)==6 &&
               offsetof(PcMailEntry,flags)==4,"EUR mailbox and player name");
static int checks;
static int substitute(const char *text){
    char expected[16384]={0},got[16385]={0};
    const char *src=text;
    int n=0;
    while(*src){
        if(!gSave.language && ((unsigned char)*src>=128)){
            CHECK(src[1]);
            expected[n++]=*src++;
            expected[n++]=*src++;
        }else if(!strncmp(src,"^p",2)){
            strcpy(expected+n,gSave.name);
            n+=strlen(gSave.name);
            src+=2;
        }else expected[n++]=*src++;
    }
    got[n+1]=0x57;
    CHECK(Ov015_InsertPlayerName(NULL,text)==n && Ov015_InsertPlayerName(got,text)==n);
    CHECK(!memcmp(got,expected,n+1) && got[n+1]==0x57);
    checks++;
    return 0;
}
static int language(FILE *f,int lang){
    unsigned char *data[3];
    unsigned len[3];
    for(int i=0;i<3;i++){
        CHECK(fread(&len[i],4,1,f)==1 && len[i]>0 && len[i]<65536);
        data[i]=malloc(len[i]);
        CHECK(data[i] && fread(data[i],1,len[i],f)==len[i]);
    }
    int live=duel_live_bytes(0);
    pc_mail=(PcMailbox){0};
    gSave.language=lang;
    Text_SetLanguage(lang);
    Mail_ResetOpen();
    pc_start_mail_list();
    CHECK(len[0]==122*16 && duel_block_length(pc_mail_list.index)==len[0] &&
          !memcmp(data[0],pc_mail_list.index,len[0]));
    CHECK(duel_block_length(pc_mail_list.subjects)==len[1] &&
          !memcmp(data[1],pc_mail_list.subjects,len[1]));
    int ids[122],count=0;
    for(int i=0;i<122;i++){
        unsigned row[4];
        memcpy(row,data[0]+16*i,16);
        int valid=(pc_mail.open[i/32]>>(i%32))&1;
        CHECK(valid==!!row[1] && valid==!!row[3]);
        CHECK(Ov015_ReadMessage(i,NULL)==(int)row[3]);
        if(!valid) continue;
        ids[count++]=i;
        CHECK(row[0]+row[1]<=len[1] && row[2]+row[3]<=len[2]);
        CHECK(Ov015_GetSubject(i)==pc_mail_list.subjects+row[0]);
        char source[514];
        memset(source,0x51,sizeof source);
        CHECK(row[3]<=512 && Ov015_ReadMessage(i,source+1)==(int)row[3]);
        CHECK(source[0]==0x51 && source[row[3]+1]==0x51 && !memcmp(data[2]+row[2],source+1,row[3]));
        for(int size=0;size<=20;size++){
            memset(gSave.name,'A'+size,size);
            gSave.name[size]=0;
            CHECK(!substitute(source+1));
        }
    }
    CHECK(count==72 && !substitute("a^^p^p^x^p") && !substitute("\x81^p^p"));
    pc_finish_mail_list();
    CHECK(!Ov015_GetSubject(ids[0]) && !Ov015_ReadMessage(ids[0],NULL));
    for(int n=1;n<=MAIL_CAPACITY;n++){
        pc_mail.count=n;
        pc_mail.next=(n*17)%MAIL_CAPACITY;
        for(int j=0;j<n;j++){
            int slot=(pc_mail.next+MAIL_CAPACITY-1-j)%MAIL_CAPACITY;
            pc_mail.entries[slot]=(PcMailEntry){.kind=ids[j%count],.flags=(n+j)&3};
        }
        pc_start_mail_list();
        int max=16*n-151;
        CHECK(Ov015_GetListScrollMax()==(max<0?0:16*(max/16+1)));
        int a=7,b=9;
        CHECK(!Ov015_GetMailRow(0,&a,&b) && a==7 && b==9);
        for(int j=0;j<n;j++) for(int mask=0;mask<4;mask++){
            a=b=-1;
            char *title=Ov015_GetMailRow(j+1,(mask&1)?&a:NULL,(mask&2)?&b:NULL);
            CHECK(title==Ov015_GetSubject(ids[j%count]));
            CHECK(a==((mask&1)?(((n+j)&1)?0:0x3fff):-1));
            CHECK(b==((mask&2)?(((n+j)&2)?1:2):-1));
        }
        pc_finish_mail_list();
        CHECK(duel_live_bytes(0)==live);
    }
    for(int i=0;i<3;i++) free(data[i]);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==3 && card_open_eur(argv[1]));
    FILE *f=fopen(argv[2],"rb");
    CHECK(f);
    Text_LoadHalfWidthFonts(12);
    for(int k=0;k<6;k++) CHECK(!language(f,k));
    CHECK(fgetc(f)==EOF && !fclose(f));
    Text_FreeFonts();
    printf("732 mail rows, %d name expansions, 480 scroll limits, 77760 icon pairs\n",checks);
}
