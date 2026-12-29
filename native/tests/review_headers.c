/* Export the observable script entry contracts for a private comparison. */
#include "script_data.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"%d %s\n",__LINE__,#x); return 1; } } while (0)
#include "duel_video.h"
#include "texture_queue.h"
static int script_slots(int credits) {
    PcScriptPlayer *p=&gScriptPlayer;
    int count=credits?32:8;
    CHECK(ScriptPlayer_Init() && ScriptPlayer_SetOption(0,1));
    CHECK(ScriptPlayer_SetObjectLimit(3,count));
    Object3d_Init(count);
    CHECK(TextureVram_Init(credits?9:3,16,0x18000,0,0x3000));
    PcScriptSlot *bg=NULL;
    if (!credits) {
        bg=Script_Open(duel_script_header(PC_SHOP_BACKGROUND));
        CHECK(bg==p->slots && Script_Start(bg));
    }
    for (unsigned i=0;i<24;i++) {
        unsigned index=credits?PC_CREDIT_ROLL:(i%2?PC_SHOP_CARD:PC_SHOP_PACK);
        unsigned *header=duel_script_header(index);
        PcScriptSlot *s=Script_Open(header);
        CHECK(s==&p->slots[!credits] && s->script==header && !s->flag0);
        CHECK(p->users==2-credits && Script_Start(s) && p->state==1 && !s->flag0);
        if (credits) CHECK(Script_FindObject(s,4,0));
        CHECK(Script_Close(s) && !s->script && p->users==1-credits);
        if (bg) CHECK(bg->script==duel_script_header(PC_SHOP_BACKGROUND));
    }
    if (bg) CHECK(Script_Close(bg));
    CHECK(!p->users && ScriptPlayer_Finish());
    Object3d_Finish();
    return 0;
}

int main(int argc,char **argv) {
    CHECK(argc==2 && duel_script_data_load(argv[1]));
    for (unsigned i=0;i<PC_SCRIPT_COUNT;i++) {
        unsigned *header=duel_script_header(i);
        unsigned n=0;
        const PcScriptPart *p=duel_script_parts(i,&n);
        int count=0;
        if (i>=2 && i<80) {
            PcEffectDefinition *def=&gOv002_SpriteEffectDefinitions[i-2];
            CHECK(def->resource==header);
            count=def->count;
        }
        CHECK(!!header==!!n && !!n==!!p && n<=128);
        for (unsigned j=0;header && j<i;j++) CHECK(header!=duel_script_header(j));
        printf("%u %u %d %u",i,header?*header:0,count,n);
        for (unsigned j=0;j<n;j++) {
            unsigned word;
            CHECK(p[j].commands && p[j].kind<7);
            memcpy(&word,p[j].commands,4);
            printf(" %u %u",p[j].kind,word);
        }
        puts("");
    }
    CHECK(!script_slots(0) && !script_slots(1));
    unsigned fake=0xf1000000;
    CHECK(!Script_Open(NULL) && !Script_Open(&fake));
    PcScriptPlayer *player=&gScriptPlayer;
    for (unsigned i=0;i<8;i++) player->slots[i].script=duel_script_header(i&1);
    PcScriptPlayer before;
    memcpy(&before,player,sizeof before);
    CHECK(!Script_Open(duel_script_header(0)) && !memcmp(player,&before,sizeof before));
    return 0;
}
