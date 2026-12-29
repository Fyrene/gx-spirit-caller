#include <stdio.h>
#define GetSystemWork work_address
#define Story_GetDuelEffectVariant variant
#define Script_SetPath bind_path
#define Script_SetSharedValue shared_value
#define Script_Open open_script
#define Script_Start start_script
#define duel_script_header header
#define Texture_Load texture
#define File_Load file_load
#define Memory_Free release
#include "pc/board_start.c"
#include "records.h"
#include "card.h"
#include "resources.h"
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
static unsigned headers[2][4],work[600];
static PcScriptSlot scripts[2];
static short pairs[65][2];
static int next,started,paths,writes,values[8],kind;
static unsigned char *first;
static void *asset;
static int loaded;
char *work_address(void){return (char *)work;}
unsigned SysWork_GetBackgroundVariant(void){return (work[0x8f8/4]<<10)>>29;}
int variant(void){return 21;}
unsigned *header(unsigned i){CHECK(i<2);return headers[i];}
void *open_script(unsigned *p){CHECK(next==started && next<2 && p==headers[next]);return scripts+next++;}
int start_script(PcScriptSlot *s){CHECK(s==scripts+started && next==started+1);started++;return 1;}
int shared_value(unsigned i,unsigned v){
    CHECK(started==2 && writes<3 && i==((unsigned[]){6,7,4})[writes]);
    writes++;values[i]=(int)v;return 1;
}
int bind_path(int i,void *p){
    CHECK(writes==3 && i==paths && (unsigned char *)p==first+40*i);
    paths++;return 1;
}
void *file_load(const char *p,int alignment,int group){
    CHECK(p==gOv002_MiniMonsterPalettePath && alignment==4 && !group && !loaded && !asset);
    asset=duel_try_load(p,4,0);CHECK(asset);return asset;
}
int texture(void *p,int id,int size){
    CHECK(p==asset && id==-1 && size==11264 && !loaded);loaded=1;return 1;
}
void release(void *p){CHECK(p==asset && loaded==1);Memory_FreeBlock(p);asset=NULL;loaded=2;}
/* EUR */
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    _Static_assert(offsetof(Object,d10)==0xd10+8 && offsetof(Object,entries)==offsetof(BoardMessage,paths),"owners");
    memcpy(pairs,gOv002_DuelEffectSetByField,sizeof pairs);
    CHECK((uintptr_t)gOv002_DuelEffectSetByField+2==(uintptr_t)gOv002_DuelPlaceEffectSets);
    int live=duel_live_bytes(0),runs=0;
    for(kind=0;kind<=65;kind++)for(int lang=0;lang<6;lang++)for(int j=0;j<8;j++){
        gSave.language=lang;
        work[0x8f8/4]=0xffc7ffffu|((unsigned)j<<19);
        gSharedState.unkb84=kind<65?pairs[kind][0]:99999;
        Object e;
        BoardMessage p;
        int ref[8];
        for(int pc=0;pc<2;pc++){
            next=started=paths=writes=loaded=0;
            memset(values,0,sizeof values);
            first=pc?(unsigned char *)p.paths:(unsigned char *)e.entries;
            memset(host_io,(unsigned char)kind,4);host_io[1]&=0xfe;
            if(pc){memset(&p,0xa5,sizeof p);Ov002_InitDuelEffects(&p);}
            else{eur_start(&e);memcpy(ref,values,sizeof ref);}
            CHECK(started==2 && paths==69 && loaded==2 && !asset && duel_live_bytes(0)==live);
            CHECK(host_io[0]==kind && host_io[1]==(kind|1) && host_io[2]==kind && host_io[3]==kind);
        }
        CHECK(!memcmp(&e,&p,offsetof(Object,d10)+4) && !memcmp(ref,values,sizeof ref));runs++;
    }
    printf("%d board openings\n",runs);
}
