#include "script_sprite.h"
#include "game/scene2d.h"
#include "display_regs.h"
#include "resources.h"
#include "card_storage.h"
#include "card.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);exit(1);} }while(0)

extern unsigned char host_obj_tiles[2][0x40000];
static int transfers;
static void fade(const char *path,int single,int mode,int screen,const unsigned char *data){
    int before=duel_live_bytes(0), size=mode?512:32;
    PcScriptSprite o={.single=single,.screen=screen,.motion.id=-1,
                      .image={.name=path,.mode=mode},.set={.colors=path,.mode=mode}};
    CHECK(Script_SetSpritePaletteTransition(&o,-3,6)==1 && o.animate && o.duration==6 && o.value==-3 && !o.counter);
    u16 *owner=o.palette;
    CHECK(duel_block_length(owner)==(unsigned)size && !memcmp(data,owner,size));
    CHECK(duel_live_bytes(0)==before+size);
    CHECK(Script_SetSpritePaletteTransition(&o,7,9) && o.palette==owner && o.animate && o.value==7 && o.duration==9);
    unsigned char expected[2048];
    memset(expected,0x55,sizeof expected);
    memset(host_palette,0x55,sizeof expected);
    memcpy(expected+512+1024*screen,data,size);
    CHECK(Script_SetSpritePaletteTransition(&o,0,0) && !o.animate && !o.counter && !o.duration && o.palette==owner);
    CHECK(!memcmp(expected,host_palette,sizeof expected));
    CHECK(Script_SetSpritePaletteTransition(&o,1,-1) && !o.palette && !o.animate);
    CHECK(Script_SetSpritePaletteTransition(&o,1,-1) && duel_live_bytes(0)==before);
    transfers++;
}
static void palettes(FILE *f){
    int count=0;
    char path[96];
    unsigned char expected[512];
    while(fread(path,1,sizeof path,f)==sizeof path){
        CHECK(fread(expected,sizeof expected,1,f)==1);
        int before=duel_live_bytes(0);
        void *info=NULL;
        unsigned char *file=SpriteFile_LoadPalette(&info,path);
        CHECK(file && info==file+24 && duel_block_length(file)>=552);
        unsigned rel;
        memcpy(&rel,file+36,4);
        CHECK(rel==16 && !memcmp(file+24+rel,expected,512));
        Memory_FreeBlock(file);
        CHECK(duel_live_bytes(0)==before);
        for(int mode=0;mode<2;mode++)for(int screen=0;screen<2;screen++)
            fade(path,0,mode,screen,expected);
        count++;
    }
    CHECK(feof(f) && count==146);
    for(int mode=0;mode<2;mode++){
        const char *name=mode?"Getpack/bg_background.LZ5bg":"Getpack/obj_num_ue.LZ5bg";
        unsigned char *raw=File_Load(name,4,0);
        CHECK(!memcmp(raw+16,"PALT",4));
        for(int screen=0;screen<2;screen++)fade(name,1,mode,screen,raw+28);
        Memory_FreeBlock(raw);
    }
    static DuelCardTables cards;
    pc_bind_card_tables(&cards);
    gSave.language=1;
    CardData_Load(1);
    const unsigned char *all=func_02006c0c("card/CARD_5bg26.bin",4,0);
    CHECK(all && card_length(all)>=0x20c+1460*0x434);
    CHECK(!memcmp(all+16,"PALT",4));
    for(int screen=0;screen<2;screen++)fade("/card24/0000.5bg",1,1,screen,all+28);
    /* Only the index-zero entry carries a PALT. Do not feed an absent
       palette to the production animation or to an EUR pointer copy. */
    for(int index=1;index<1460;index++){
        const unsigned char *raw=all+0x20c+index*0x434;
        CHECK(raw[12]==16 && !raw[13] && raw[14]==1 && !raw[15]);
        CHECK(!memcmp(raw+16,"OBJD",4));
    }
    CardData_Free();
    printf("%d palette headers, %d fade lifetimes\n",count,transfers);
}
static void owners(void){
    int count=0;
    const char *name="Getpack/rare.LZncgr";
    const unsigned char *image=func_02006c0c(name,4,0);
    CHECK(image && card_length(image)==10160 && !memcmp(image+16,"RAHC",4));
    PcScriptSlot *slot=Script_GetCurrent();
    for(int screen=0;screen<2;screen++)for(int skip=0;skip<2;skip++)
    for(int planes=0;planes<32;planes++)for(int release=0;release<2;release++){
        int before=duel_live_bytes(0);
        PcObjSet set={.picture=name,.tile=128,.cells="Getpack/rare.LZncer",.animations="Getpack/rare.LZnanr",
            .colors="Getpack/rare.LZnclr",.count=4,.flags=skip*2,
            .position={.x=-4096,.y=planes*65536,.z=42}};
        PcScriptSprite obj[2]={0};
        unsigned char io[8192];
        memset(host_io,0x23,sizeof io);
        REG_DISPCNT=REG_DB_DISPCNT=(0x12340075u|(planes<<8));
        memcpy(io,host_io,sizeof io);
        io[screen*4096+1]|=16;
        memset(host_palette,0x55,2048);
        static unsigned char objBytes[2][0x40000];
        memset(host_obj_tiles,0xa5,sizeof host_obj_tiles);
        memset(objBytes,0xa5,sizeof objBytes);
        if(!skip)memcpy(objBytes[screen]+128,image+48,10112);
        slot->count=2;
        slot->entries[0]=(PcScriptEntry){.type=4};
        slot->entries[1]=(PcScriptEntry){.type=5,.ptr=obj};
        for(int i=0;i<2;i++){
            PcScriptSprite *o=obj+i;
            o->screen=screen;
            o->state.timer=44+i;
            o->state.values[31]=-22;
            o->priority=7;
            o->single=o->busy=1;
            CHECK(Script_LoadAnimatedSprite(o,&set,i-1));
            CHECK(o->state.timer==44+i && o->state.values[31]==-22 && o->screen==screen);
            CHECK(!o->priority && !o->single && !o->busy && o->motion.id==-1);
            CHECK(o->active && o->visible && o->mask==~0u && !memcmp(&o->position,&set.position,sizeof set.position));
            CHECK(!memcmp(io,host_io,sizeof io));
            CHECK(!memcmp(objBytes,host_obj_tiles,sizeof objBytes));
            /* A child borrows the files without re-uploading the image. */
            host_obj_tiles[screen][128]=objBytes[screen][128]=0x66;
            CHECK(o->files[0] && o->files[1] && o->files[0]==obj->files[0] && o->files[1]==obj->files[1]);
        }
        unsigned char palette[2048];
        memset(palette,0x55,sizeof palette);
        if(!skip){
            unsigned char *raw=File_Load(set.colors,4,0);
            memcpy(palette+512+1024*screen,raw+40,32);
            Memory_FreeBlock(raw);
        }
        CHECK(!memcmp(host_palette,palette,sizeof palette));
        for(int j=0;j<4;j++)CHECK(obj[0].animations[j] && obj[0].animations[j]!=obj[1].animations[j]);
        CHECK(Script_UnloadAnimatedSprite(obj+release));
        PcScriptSprite *other=obj+(1-release);
        CHECK(duel_block_length(other->files[0]) && duel_block_length(other->files[1]));
        CHECK(Script_TickCellAnimations(other) && Script_UnloadAnimatedSprite(other));
        CHECK(duel_live_bytes(0)==before);
        count++;
    }
    *slot=(PcScriptSlot){0};
    printf("%d sprite owner pairs\n",count);
}
int main(int argc,char **argv){
    CHECK(argc==3 && card_open_eur(argv[1]));
    FILE *f=fopen(argv[2],"rb");
    CHECK(f);
    owners();
    palettes(f);
    fclose(f);
}
