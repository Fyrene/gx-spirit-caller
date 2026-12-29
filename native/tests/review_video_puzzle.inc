#include <stdio.h>
#define CardData_SetWork legacy_set_work
#include "pc/duel_video.c"
#undef CardData_SetWork
#include "duel_card_tables.h"
#include "card_pool.h"
#include "script_lifecycle.h"
#include "resources.h"
#include "records.h"
#include "card.h"
extern DuelCardTables duelCardWork;
extern void *duelPictureIndex;
extern void MonsterPicture_SetWork(void **),MonsterPicture_LoadIndex(void);
#define CHECK(x) do{if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);}}while(0)
/* EUR */
static const char *names[]={/* TABLE */};
int main(int argc,char **argv){
    CHECK(argc==4 && card_open_eur(argv[1]) && duel_records_load("duel-records.bin"));
    FILE *f=fopen(argv[3],"wb");
    CHECK(f);
    for(int id=0;id<50;id++){
        const char *path=Puzzle_GetFile(id);
        CHECK(!strcmp(path,names[id]) && path==Puzzle_GetFile(id));
        void *file=duel_try_load(path,4,0);
        static const int missing[]={/* MISSING */};
        if(missing[id]){CHECK(!file);continue;}
        CHECK(file && duel_block_length(file)>0);
        Memory_FreeBlock(file);
    }
    for(int lang=0;lang<6;lang++)for(int pass=0;pass<2;pass++){
        int live=duel_live_bytes(0),other=duel_live_bytes(2);
        gSave.language=lang;
        memset(host_io,pass?0x55:0xaa,sizeof host_io);
        memset(host_oam,0x55,sizeof host_oam);
        memset(host_palette,0x55,sizeof host_palette);
        memset(host_vram,0x55,sizeof host_vram);
        unsigned char *marks=(unsigned char *)&gSave+0xf6c;
        memset(marks,0xff,1460);
        CHECK((atoi(argv[2])?Ov002_InitDuelGraphics:eur_init)());
        CHECK(gObject3dState.count==112 && gScriptPlayer.sizes[3]==112 && gScriptPlayer.options[2]==1);
        CHECK(duelPictureIndex && duel_block_length(duelPictureIndex));
        CHECK(gCardData==&duelCardWork && gCardData->language==lang);
        for(int i=0;i<1460;i++)CHECK(marks[i]==0xf7);
        CHECK(fwrite(host_io,sizeof host_io,1,f)==1 && fwrite(host_oam,sizeof host_oam,1,f)==1);
        CHECK(fwrite(host_vram,sizeof host_vram,1,f)==1 && fwrite(host_palette,sizeof host_palette,1,f)==1);
        VBlank_ClearCallback();
        CHECK(ScriptPlayer_Finish());
        Object3d_Finish();pc_geometry_release();pc_release_duel_tables();Text_FreeFonts();
        CHECK(!duelPictureIndex && !gObject3dState.objects && duel_live_bytes(0)==live && duel_live_bytes(2)==other);
    }
    CHECK(!fclose(f));
    puts("50 puzzle paths and 12 video lifetimes");
}
