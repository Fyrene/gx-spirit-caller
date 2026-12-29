#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "duel_card_tables.h"

extern void *Memory_AllocForGroup(int,int,int);
extern void Memory_FreeBlock(void *);
extern int duel_live_bytes(unsigned);
static FILE *open_resource(const char *name) {
    const char *base=strrchr(name,'/');
    if(!base || strlen(name)>64)abort();
    char path[80]="build/";
    if(strstr(name,".."))abort();
    strcat(path,strncmp(name,"deck/",5)==0?name:base+1);
    char *lang=strchr(path,'#');
    if(lang)*lang='F';
    return fopen(path,"rb");
}
void *File_Load(const char *name,int align,int group) {
    FILE *f=open_resource(name);
    if(!f || fseek(f,0,SEEK_END))abort();
    long size=ftell(f);
    if(size<=0 || size>1048576 || fseek(f,0,SEEK_SET))abort();
    void *out=Memory_AllocForGroup((int)size,align,group);
    if(fread(out,1,size,f)!=(size_t)size || fclose(f))abort();
    return out;
}

/* File fixture for the on-demand and resident GameText paths. The
 * original File structure is byte-addressed and only word aligned. */
void Memory_Free(void *p) { Memory_FreeBlock(p); }
char gGameTextIndexPath[]="bin/GAME_Indx_#.bin",gGameTextPath[]="bin/GAME_Text_#.bin";
extern int gTextReadBuffer[256];
static FILE *stream(void *file) {
    FILE *f;
    memcpy(&f,file,sizeof f);
    if(!f)abort();
    return f;
}
void FS_InitFile(void *p) { memset(p,0,0x48); }
int LocalizedFile_Open(void *file,const char *name) {
    FILE *f=open_resource(name);
    if(!f)abort();
    memcpy(file,&f,sizeof f);
    return 1;
}
int FS_SeekFile(void *file,int pos,int origin) {
    if((unsigned)origin>2 || fseek(stream(file),pos,((int[]){SEEK_SET,SEEK_CUR,SEEK_END})[origin]))abort();
    return 1;
}
int File_Read(void *file,void *dst,int len) {
    if(len<0 || (dst==gTextReadBuffer && len>1024) || fread(dst,1,len,stream(file))!=(size_t)len)abort();
    return len;
}
int FS_CloseFile(void *file) {
    if(fclose(stream(file)))abort();
    FS_InitFile(file);
    return 1;
}
extern void GameText_Load(int),GameText_Free(void);
extern int Deck_GetCount(void),Deck_Load(void *,const char *);
extern const char *Deck_GetFile(int);
extern unsigned Deck_GetLevel(int);
extern char *Deck_GetName(int);
#define REQUIRE(x) do { if(!(x)) {fprintf(stderr,"deck failure line %d\n",__LINE__);return 0;} }while(0)
int check_decks(void) {
    int before=duel_live_bytes(0);
    REQUIRE(Deck_GetCount()==145 && Deck_GetFile(0)==NULL);
    FILE *f=fopen("build/deck-check.bin","rb");
    REQUIRE(f);
    char names[145][1024];
    int seen=0;
    for(int i=1;i<145;i++) {
        const char *path=Deck_GetFile(i);
        if(i==56 || i==99 || i==105) {
            REQUIRE(!strcmp(path,"deck/011.ydc"));
            continue;
        }
        unsigned entry[69];
        REQUIRE(fread(entry,sizeof entry,1,f)==1 && entry[0]==(unsigned)i);
        REQUIRE(Deck_GetLevel(i)==entry[1]);
        char *text=Deck_GetName(i);
        REQUIRE(text==(char *)gTextReadBuffer && strlen(text)<sizeof names[i]);
        strcpy(names[i],text);
        unsigned out[68];
        memset(out,255,sizeof out);
        REQUIRE(Deck_Load(out,path)==1 && !memcmp(out,entry+3,264));
        REQUIRE(out[66]==~0u && out[67]==~0u && duel_live_bytes(0)==before);
        if(i==123) {
            REQUIRE(out[0]==64 && !strcmp(path,"deck/SS6501.ydc"));
            REQUIRE(Deck_GetLevel(i)==3);
            /* Private output of the isolated loader, never an input to the game. */
            const char *capture=getenv("GX_CHECK_OPPONENT");
            if(capture && !strcmp(capture,"1")) {
                char label[26]={0};
                REQUIRE(strlen(text)<sizeof label);
                strcpy(label,text);
#ifdef _WIN32
                FILE *snapshot=fopen("build/loaded-deck-123.win","wb");
#else
                FILE *snapshot=fopen("build/loaded-deck-123.linux","wb");
#endif
                REQUIRE(snapshot && fwrite(out,1,264,snapshot)==264);
                REQUIRE(fwrite(label,1,sizeof label,snapshot)==sizeof label && !fclose(snapshot));
            }
        }
        seen++;
    }
    REQUIRE(seen==141 && fgetc(f)==EOF);
    rewind(f);
    GameText_Load(0);
    REQUIRE(gCardData->offsets && gCardData->text);
    for(int i=0;i<seen;i++) {
        unsigned entry[69];
        REQUIRE(fread(entry,sizeof entry,1,f)==1);
        const char *s=Deck_GetName(entry[0]);
        REQUIRE(s==gCardData->text+entry[2] && !strcmp(s,names[entry[0]]));
    }
    REQUIRE(!fclose(f));
    GameText_Free();
    REQUIRE(!gCardData->text && !gCardData->offsets && duel_live_bytes(0)==before);
    puts("141 EUR deck payloads and levels, French names on demand and resident, deck 123 OK");
    return 1;
}
