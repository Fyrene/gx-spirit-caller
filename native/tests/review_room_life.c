#include "effect_audio.h"
#include "game/ov012_core.h"
#include "scene_allocator.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)) {fprintf(stderr,"room:%d %s\n",__LINE__,#x);return 1;} } while(0)
int main(int argc,char **argv)
{
    CHECK(argc==2 && card_open_eur(argv[1]));
    void *sdat=func_02006c0c("sound/sound_data.sdat",4,0);
    CHECK(sdat && pc_effect_attach(sdat,card_length(sdat)));
    void *sounds=func_02006c0c("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    int baseline=duel_live_bytes(0);
    Room *r=&gOv012_Room;
    for(int i=0;i<6;i++){
        gSave.language=i;
        gSharedState.result=OBJECT_NONE;
        CHECK(Ov012_InitRoom());
        void *block=scene_allocate(&r->allocator,73);
        CHECK(block && !((uintptr_t)block&3));
        memset(block,0xa5,73);
        scene_release(&r->allocator,block);
        CHECK(Ov012_StartRoom());
        CHECK(r->hitMap && r->hitMapTiles);
        for(int j=0;j<6;j++){
            r->view=VIEW_MAP;
            r->object=j;
            Ov012_LoadHitMap();
            void *ref=File_Load(gOv012_HitMapPaths.paths[j],4,0);
            CHECK(ref && card_length(ref)>0 && card_length(ref)==card_length(r->hitMap));
            CHECK(!memcmp(ref,r->hitMap,card_length(ref)));
            CHECK(r->hitMapTiles==GraphicsFile_GetBackgroundTiles(r->hitMap));
            Task_InvokeLocked(ref);
        }
        r->view=VIEW_ROOM;
        Ov012_LoadHitMap();
        Ov000_LoadPortrait(gOv000_Portraits,i+1,512);
        CHECK(gOv000_Portraits[0].coloursWaiting);
        Ov012_FreeRoom();
        CHECK(!gOv000_Portraits[0].coloursWaiting);
        fprintf(stderr,"lang=%d left=%d\n",i,duel_live_bytes(0)-baseline);
        CHECK(duel_live_bytes(0)==baseline);
    }
    puts("6 room lifecycles with pending portraits and 36 map path probes");
}
