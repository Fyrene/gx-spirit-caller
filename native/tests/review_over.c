#include "over/game/ov022_core.h"
#include "quiz/storage.h"
#include "card.h"
#include "effect_audio.h"
#include "display_regs.h"
#include "duel_video.h"
#include "bg_banks.h"
#include "resources.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if(!(x)){fprintf(stderr,"%d %s\n",__LINE__,#x);return 1;} } while(0)
extern void *gSpriteQueues[2];
extern void Ov020_LoadSpriteGraphics(int,int,int,int);
static int mismatch;
static unsigned bits(const void *p){unsigned v;memcpy(&v,p,4);return v;}
static int image(const char *path,int sub){
    const u8 *f=File_Load(path,4,0);
    CHECK(f && card_length(f)>=48 && !memcmp(f+16,"RAHC",4));
    unsigned map=bits(f+32),bytes=bits(f+40),start=24+bits(f+44);
    CHECK(start+bytes<=card_length(f) && bytes && bytes<=0x20000);
    CHECK(!memcmp(host_obj_tiles[sub],f+start,bytes));
    unsigned actual=bits(host_io+4096*sub)&SPRITE_MAPPING_MASK;
    if(actual!=map) {
        printf("%s screen %d mapping %x vs NCGR %x\n",path,sub,actual,map);
        ++mismatch;
    }
    Memory_Free((void *)f);
    return 0;
}
extern unsigned char host_oam[2048];
extern int host_obj_shown[2];
static int parts;
static int display(int frame,const Message *m){
    GameOver *g=&gOv022_GameOver;
    int total=0;
    for(int i=0;i<m->length;i++){
        int id=m->letters[i];
        total+=id==SPACE?8:gOv022_LetterWidths[id];
    }
    CHECK(total==g->messageWidth);
    int left=256-total,slot=0,part=0;
    for(int i=0;i<m->length;i++){
        int id=m->letters[i];
        if(id==SPACE){left+=16;continue;}
        int width=gOv022_LetterWidths[id],x=(left+width)/2;
        left+=2*width;
        int remaining=g->arrivals[i]-frame*4096;
        if(remaining>=30*4096) continue;
        int a=4096,d=4096;
        if(remaining>=0){
            a=4096*30*4096/(30*4096-remaining);
            if(a>524287) a=524287;
            d-=(remaining*2048)/(30*4096);
        }
        unsigned short mat[4]={a/16,0,0,d/16};
        for(int j=0;j<4;j++) CHECK(!memcmp(host_oam+32*slot+8*j+6,mat+j,2));
        PcCellParts c=g->cells[i];
        for(unsigned j=0;j<c.count;j++,part++){
            unsigned short raw[3];
            memcpy(raw,c.data+6*j,6);
            raw[0]=(raw[0]&0xfc00)|0x300|((raw[0]+96)&255);
            raw[1]=(raw[1]&0xc000)|(slot<<9)|((raw[1]+x)&511);
            if(remaining>=0){
                raw[0]&=~0xc00;
                raw[2]=(raw[2]&0xfff)|((i+1)<<12);
            }
            CHECK(part<128 && !memcmp(host_oam+8*part,raw,6));
            parts++;
        }
        slot++;
    }
    CHECK(host_obj_shown[0]==part && !host_obj_shown[1]);
    return 0;
}
static int files(void){
    unsigned refs[FILES];
    CHECK(card_overlay_data(22,0x021ab9a0-0x021aa4a0,refs,sizeof refs));
    for(int i=0;i<FILES;i++){
        if(i==FILE_NONE){CHECK(!refs[i] && !gOv022_GameOverFilePaths[i]);continue;}
        char path[48];
        size_t n=strlen(gOv022_GameOverFilePaths[i])+1;
        CHECK(n<=sizeof path && refs[i]>=0x021aa4a0);
        CHECK(card_overlay_data(22,refs[i]-0x021aa4a0,path,n));
        CHECK(!memcmp(path,gOv022_GameOverFilePaths[i],n));
    }
    return 0;
}
/* With no matrix NNS_G2dMakeCellToOams only translates attr0/1.
 * AnimateGameOver installs the affine slot on the returned parts. */
static int clipped;
static int cell(PcCellParts c,int id){
    const u8 *f=gOv022_GameOver.cellFile;
    size_t bytes=card_length(f);
    CHECK(bytes>=32 && !memcmp(f+16,"KBEC",4));
    const u8 *bank=f+24;
    unsigned n=bits(bank)&65535, stride=bits(bank)&65536?16:8;
    size_t table=24u+bits(bank+4),start=table+n*stride;
    CHECK(id>=0 && (unsigned)id<n && start<=bytes);
    const u8 *entry=f+table+stride*id;
    size_t at=start+bits(entry+4);
    CHECK((bits(entry)&65535)==c.count && c.count>0 && c.count<=128);
    CHECK(at+6*c.count<=bytes && c.data==f+at);
    for(unsigned cap=0;cap<=c.count+1;cap++){
        SpriteManager manager={.last=127,.next=128-cap};
        Sprite out[130],expected[130],*cursor=out+1;
        memset(out,0xa7,sizeof out);
        memcpy(expected,out,sizeof out);
        unsigned want=cap<c.count?cap:c.count;
        for(unsigned j=0;j<want;j++){
            u16 raw[3];
            memcpy(raw,c.data+j*6,6);
            raw[0]=(raw[0]&0xff00)|((raw[0]+96)&255);
            raw[1]=(raw[1]&0xfe00)|((raw[1]+255)&511);
            memcpy(expected+j+1,raw,6);
        }
        CHECK(Ov022_AddCellSprites(&manager,&cursor,c,255,96)==(int)want);
        CHECK(cursor==out+1+want && !memcmp(out,expected,sizeof out));
        clipped++;
    }
    return 0;
}
#include "title/title_files.h"
#include "cell_set.h"
extern unsigned char host_palette[2048];
extern void Ov018_LoadSpriteGraphics(int,int,int,int);
static int colours(const char *path,int sub){
    void *f=File_Load(path,4,0);
    const u8 *b=f;
    CHECK(f && card_length(f)==552 && !memcmp(b+16,"TTLP",4));
    CHECK(bits(b+32)==512 && bits(b+36)==16);
    CHECK(!memcmp(host_palette+512+1024*sub,b+40,512));
    Memory_Free(f);
    return 0;
}
static int paths(int ov,unsigned address,const SpriteFiles *files){
    unsigned refs[4];
    unsigned base=ov==18?0x021aa4a0:0x021b2280;
    CHECK(card_overlay_data(ov,address-base,refs,sizeof refs));
    const char *path[]={files->ncgr,files->nclr,files->nanr,files->ncer};
    for(int i=0;i<4;i++){
        char name[48];
        size_t prefix=ov==18?1:0;
        size_t n=strlen(path[i])+1+prefix;
        CHECK(n<=sizeof name && refs[i]>=base);
        CHECK(card_overlay_data(ov,refs[i]-base,name,n));
        CHECK((!prefix || name[0]=='/') && !memcmp(path[i],name+prefix,n-prefix));
    }
    return 0;
}
static int siblings(void){
    for(int l=0;l<6;l++) for(int set=0;set<2;set++)
        CHECK(!paths(18,0x021ad798+(l*2+set)*16,pc_title_files(l,set)));
    for(int v=0;v<3;v++) for(int l=0;l<6;l++) for(int set=0;set<2;set++){
        gSharedState.version=v;
        gSave.language=l;
        const SpriteFiles *f=pc_title_files(set?v:l,set);
        REG_DISPCNT=0x200010;
        REG_DB_DISPCNT=0x100010;
        Ov018_LoadSpriteGraphics(set,VRAM_2D_SUB,0,0);
        CHECK(!image(f->ncgr,1) && !colours(f->nclr,1));
        CHECK(REG_DISPCNT==0x200010);
    }
    const SpriteFiles parts={.ncgr="/DataRoom/parts.LZncgr",.nclr="/DataRoom/parts.LZnclr",
                             .nanr="/DataRoom/parts.LZnanr",.ncer="/DataRoom/parts.LZncer"};
    CHECK(!paths(10,0x021b8a60,&parts) && !paths(15,0x021b5ba0,&parts));
    AnimationBank *anim=NULL;
    CellBank *cells=NULL;
    CellAnimation *seq[6]={0};
    void *loaded[2]={0};
    int before=duel_live_bytes(0);
    pc_load_list_parts(&anim,&cells,seq,loaded);
    CHECK(anim && cells && !image(parts.ncgr,1) && !colours(parts.nclr,1));
    SpriteSet_Free(anim,seq,loaded);
    CHECK(duel_live_bytes(0)==before);
    return 0;
}
static int game(int l,int stop){
    GameOver *g=&gOv022_GameOver;
    const Message *m=gOv022_Messages+l;
    gSave.language=l;
    CHECK(!gSpriteQueues[0] && !gSpriteQueues[1]);
    CHECK(Ov022_InitGameOver());
    CHECK(gSpriteQueues[0] && gSpriteQueues[1] && gSpriteQueues[0]!=gSpriteQueues[1]);
    CHECK((REG_DISPCNT&SPRITE_MAPPING_MASK)==0x200010 && (REG_DB_DISPCNT&SPRITE_MAPPING_MASK)==0x200010);
    for(int j=0;j<13;j++){
        CHECK(g->arrivals[j]==(140<<12)+(40<<12)/m->length*j);
        CHECK(g->growLengths[j]==(m->letters[j]==SPACE?0:30<<12));
    }
    if(stop){
        CHECK(Ov022_LoadGameOverGraphics());
        CHECK(g->animationFile && g->cellFile);
        CHECK(!colours(gOv022_GameOverFilePaths[FILE_NCLR],0));
        CHECK(!image(gOv022_GameOverFilePaths[FILE_NCGR],0));
        CHECK((REG_DB_DISPCNT&SPRITE_MAPPING_MASK)==0x200010);
        CHECK(g->timer==FRAMES(20) && g->fadeLength==g->timer);
        for(int j=0;j<13;j++) CHECK(!!g->cells[j].count==(m->letters[j]!=SPACE));
        for(int j=0;j<m->length;j++) if(m->letters[j]!=SPACE) CHECK(!cell(g->cells[j],m->letters[j]));
        for(int i=1;i<=20;i++){CHECK(Ov022_FadeInGameOver()==(i==20));pc_vblank();}
        for(int i=1;i<=stop;i++){
            gKeys.pressed=stop==380?KEY_B:0;
            CHECK(Ov022_AnimateGameOver()==(i==stop));
            CHECK(g->timer==FRAMES(i==stop?20:i));
            pc_vblank();
            CHECK(!display(i,m));
        }
        gKeys.pressed=0;
        for(int i=1;i<=20;i++){CHECK(Ov022_FadeOutGameOver()==(i==20));pc_vblank();}
    }
    CHECK(Ov022_FinishGameOver());
    CHECK(!g->animationFile && !g->cellFile && !gSpriteQueues[0] && !gSpriteQueues[1]);
    pc_vblank();
    return 0;
}
int main(int argc,char **argv){
    CHECK(argc==2 && card_open_eur(argv[1]) && pc_quiz_graphics());
    void *sounds=File_Load("sound/ds_data_hed.sdat",4,0);
    CHECK(sounds && pc_sound_open(sounds,card_length(sounds),pc_effect_driver()));
    CHECK(!files() && !siblings());
    unsigned char table[228];
    CHECK(card_overlay_data(22,0x021ab8a8-0x021aa4a0,table,sizeof table));
    CHECK(!memcmp(table,gOv022_LetterWidths,60) && !memcmp(table+60,gOv022_Messages,168));
    for(int k=0;k<2;k++) for(int sub=0;sub<2;sub++){
        REG_DISPCNT=0x100010;
        REG_DB_DISPCNT=0x100010;
        Ov020_LoadSpriteGraphics(k,sub?VRAM_2D_SUB:VRAM_2D_MAIN,0,0);
        CHECK(!colours(pc_quiz_sets[k].nclr,sub));
        CHECK(!image(pc_quiz_sets[k].ncgr,sub));
        CHECK(bits(host_io+4096*(1-sub))==0x100010);
    }
    for(int l=0;l<6;l++){
        CHECK(!game(l,0));
        int live=duel_live_bytes(0)+duel_live_bytes(1);
        CHECK(!game(l,380));
        CHECK(!game(l,900));
        CHECK(duel_live_bytes(0)+duel_live_bytes(1)==live);
    }
    printf("%d published letter parts, %d capacity checks\n",parts,clipped);
    printf("18 exits, 7680 animation ticks, 53 uploads, %d mapping differences\n",mismatch);
    pc_sound_close();
    Memory_Free(sounds);
    CHECK(!mismatch);
    return 0;
}
