#include "story_code.h"
#include "scene_random.h"
#include "card.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern void Story_LoadResultScript(ScriptWork *),Duelist_GiveCard(ScriptWork *,int);
extern unsigned char Card_GetOwnedCount(int);
static int baseline,found,absent;
static int take(const char *path){
    Instruction *actual=pc_take_story_code();
    CHECK(!pc_take_story_code() && !SCRIPT_WORK()->scriptRef);
    if(!path || !File_Exists(path)){
        CHECK(!actual);
        puts("-");
        absent++;
    }else{
        CHECK(actual);
        void *reference=File_Load(path,4,0);
        CHECK(reference && duel_block_length(actual)==duel_block_length(reference));
        CHECK(!memcmp(reference,actual,duel_block_length(actual)));
        unsigned hash=2166136261u;
        size_t bytes=duel_block_length(actual);
        for(size_t i=0;i<bytes;i++)hash=(hash^((unsigned char *)actual)[i])*16777619u;
        printf("%s %zu %08x\n",path+5,bytes,hash);
        Memory_FreeBlock(reference);
        Memory_FreeBlock(actual);
        found++;
    }
    CHECK(duel_live_bytes(0)==baseline);
    return 0;
}
static int outcomes(void){
    static const char *names[]={"WIN","LOSE","DRAW"};
    unsigned short index[94][16];
    CHECK(card_overlay_data(0,0xb35c,index,sizeof index));
    ScriptWork *e=SCRIPT_WORK();
    CHECK((char *)e==GetSystemWork()+0x810);
    for(int id=1;id<=94;id++)for(int mode=0;mode<3;mode++){
        for(int j=-1;j<16;j++){
            int current=j<0?0:index[id-1][j];
            if(j>=0 && !current)break;
            gSave.chapter=current/100;
            gSave.part=current%100;
            SYSTEM_WORK()->duelResult=mode;
            memset(e,0x55,sizeof *e);
            e->scriptRef=0;
            e->duelist=id;
            ScriptWork before=*e;
            Story_LoadResultScript(e);
            CHECK(!memcmp(e,&before,sizeof *e));
            char path[80];
            snprintf(path,sizeof path,"/BSC/U%02d_S%04d_%s.bysc",id,current,names[mode]);
            CHECK(!take(current?path:NULL));
        }
    }
    CHECK(found && absent);
    fprintf(stderr,"%d outcome scripts, %d missing or pre-chapter\n",found,absent);
    return 0;
}
static int rewards(void){
    static const int ids[]={1,47};
    int old=found;
    for(int i=0;i<2;i++)for(int met=0;met<2;met++)for(int k=0;k<8;k++){
        int id=ids[i];
        memset(&gSave,0,sizeof gSave);
        gSave.chapter=1;
        gSave.part=1;
        gSave.language=2;
        gRandom=(MapRandom){k,0x5d588b656c078965ULL,0x269ec3};
        ScriptWork *e=SCRIPT_WORK();
        e->nextScene=0x12345678;
        e->yourPack=0x5a;
        e->duelist=id;
        ((char *)GetSystemWork())[(id-1)*24+12]=met;
        ScriptWork before=*e;
        Duelist_GiveCard(e,id);
        before.yourCard=e->yourCard;
        CHECK(e->yourCard && !memcmp(e,&before,sizeof *e));
        CardData_Load(gSave.language);
        CHECK(Card_GetOwnedCount(e->yourCard)==1);
        CardData_Free();
        char path[64];
        snprintf(path,sizeof path,"/BSC/U%02d_S0000_PLZCARD%s.bysc",id,id==47&&!met?"2":"");
        CHECK(!take(path));
    }
    fprintf(stderr,"%d/32 gift scripts\n",found-old);
    CHECK(found-old==32);
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]));
    DuelCardTables cards={0};
    pc_bind_card_tables(&cards);
    pc_load_script_index();
    baseline=duel_live_bytes(0);
    CHECK(!outcomes() && !rewards());
    for(int i=0;i<2;i++){
        gSave=(Save){.language=1,.chapter=1,.part=1};
        ScriptWork *e=SCRIPT_WORK();
        e->nextScene=0x12345678;
        CHECK(Story_LoadGoHomeScript() && !take("/BSC/SYSMSG_GOHOME.bysc"));
        e->chapterScript=i?0xffffff:0x010300;
        Story_StartChapterScript();
        CHECK(e->nextScene==0x12345678 && gSave.part==2);
        CHECK(!take(i?"/BSC/SYSMSG_ACDM_NO_EVENT.bysc":"/BSC/CH01_3_0.bysc"));
    }
    fprintf(stderr,"%d loaded and released, %d empty\n",found,absent);
    return 0;
}
