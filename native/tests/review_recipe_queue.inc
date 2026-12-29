#undef NDEBUG
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "card_model.h"
#include "script_request.h"
#include "script_sprite.h"
#include "script_data.h"
#include "script_providers.h"
extern int Script_InitShared(int);
/* SOURCE */
static PcScriptSprite *sprites[126];
static const PcScriptPart *cards;
static void populate(void){
    for(int i=0;i<126;i++){
        PcScriptSprite *s=Script_CreateSprite(cards[i].commands);
        assert(s);
        sprites[i]=s;
        const unsigned *site=(const unsigned *)cards[0].commands+4;
        const unsigned *r=duel_sprite_at(site,i!=0,0);
        assert(r && r[7]==(i?9u:5u));
        PcObjInput in={.mode=r[1],.size=r[1]>>8,.tile=r[2]+(i?1024*(i-1):0),
                       .palette=r[3],.flags=r[7],.name=duel_sprite_path(r)};
        assert(Script_ResetSprite(s,&in));
        if(i){
            s->image.name="/card/0001";
            assert(Script_QueueSpriteLoad(s));
        }
    }
}
static int pending(void){
    int i=0;
    while(duel_pending(i))i++;
    return i;
}
int main(void){
    assert(duel_script_data_load("pc-scripts.bin"));
    unsigned n;
    cards=duel_script_parts(PC_RECIPE_CARDS,&n);
    assert(cards && n==126);
    const PcScriptPart *popup=duel_script_parts(PC_CARD_POPUP,&n);
    assert(popup && n==36);
    for(int clear=0;clear<2;clear++)for(int pc=0;pc<2;pc++){
        assert(Script_InitShared(1) && Script_InitSpritePool(168));
        populate();
        int initial=pending();
        for(int i=0;i<126;i++)assert(Script_ReleaseSprite(sprites[i]));
        assert(pending()==initial);
        for(unsigned j=0;j<n;j++)assert(Script_CreateSprite(popup[j].commands));
        if(clear)assert(LoadQueue_Reset() && !pending());
        populate();
        int after=pending();
        PcCardObject o={.shape={.texture="/card/0001",.texture_address=0x17000,.palette=0}};
        assert(initial==126 && after==(clear?126:143));
        int status=pc?Script_QueueModelLoad(&o):eur(&o);
        assert(status==1);
        assert(o.flags==1024);
        assert(pending()==(clear?127:143));
        printf("reset %d pending %d pc %d status %d flags %d\n",
               clear,after,pc,status,o.flags);
        unsigned program[]={0x6e000000,0xf0000000};
        o.flags|=4;
        o.state.pc=program;
        assert(pc_update_card(&o,&pc_script_pools) && o.state.pc==program);
        if(!clear){
            assert(LoadQueue_Reset() && !pending());
            assert(pc_update_card(&o,&pc_script_pools) && o.state.pc==program);
            assert((pc?Script_QueueModelLoad(&o):eur(&o)) && pending()==1);
        }
        const Request *last=duel_pending(pending()-1);
        assert(last && last->arg==&o && last->callback);
        last->callback(last->arg);
        assert(o.flags==4 && pc_update_card(&o,&pc_script_pools) && o.state.pc==program+1);
        assert(LoadQueue_Reset());
        Script_FreeSpritePool();
    }
}
