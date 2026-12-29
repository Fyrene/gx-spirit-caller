#include "script_providers.h"
#include "cell_set.h"
#include "script_sprite.h"
#include "quiz/storage.h"
#include "title/title_files.h"
#include "resources.h"
#include "card.h"
#include <stdio.h>
#include <string.h>
#define CHECK(x) do { if (!(x)) { fprintf(stderr,"tracks:%d %s\n",__LINE__,#x); return 1; } } while (0)
extern int CellAnimation_GetFrameCount(CellAnimation *);
extern int CellAnimation_GetFrame(CellAnimation *);
extern int CellAnimation_IsPlaying(CellAnimation *);

#include "sprite_list.h"
extern void *SpriteList_AddAnimation(int, CellAnimation *, int *, int, int, void *, int, int, int, int, int, int);
extern void *gSpriteQueues[2];
extern int gLayerSpriteMappings[2];
static unsigned frames, clipped, emitted, script_frames, shifted;
static unsigned le16(const u8 *p) { return p[0] + 256u*p[1]; }
static unsigned le32(const u8 *p) { return le16(p) + 65536u*le16(p+2); }

static int inspect_nodes(int engine, int order, const u8 *parts, unsigned n, int x, int y,
                         int dx, int dy, int blend, void *last, int script) {
    const u8 *pool = gSpriteQueues[engine-1];
    unsigned taken = 0;
    for (unsigned j = n < 32 ? n : 32; j; --j) {
        const u8 *part = parts + (j-1)*6;
        int sy = y + (part[0] >= 128 ? part[0] - 256 : part[0]);
        if (sy <= -64 || sy >= 192) {
            ++clipped;
            continue;
        }
        unsigned a = le16(part), b = le16(part+2), c = le16(part+4);
        const u8 *node = pool + 0x400 + 12*taken;
        /* Separate priority, palette and tile fields before adding. */
        unsigned tile = ((c & 1023) + 0x1f80/(engine == 1 ? 32 : 128)) % 1024;
        unsigned palette = ((c >> 12) + (engine == 1 ? 3 : 7)) % 16;
        CHECK(le16(node) == ((a & 0xe300) | (blend << 10) | ((sy+dy)&255)));
        CHECK(le16(node+2) == ((b & 0xfe00) | ((b+x+dx)&511)));
        CHECK(le16(node+4) == (tile | (2 << 10) | (palette << 12)));
        CHECK(le16(node+8) == ((taken-1) & 65535));
        ++taken;
    }
    emitted += taken;
    CHECK(le16(pool+0xa00) == taken && le16(pool+0xa02+order*2) == ((taken-1)&65535));
    if (!script && taken) CHECK(last == pool + 0x400 + (taken-1)*12);
    return 0;
}

/* Index the packed files directly, independently of the player's resolved
 * pointers. The game loader validated each frame span before this test. */
static int check_draws(CellAnimation **slots, unsigned count, void **files, SpriteFiles *paths) {
    const u8 *cells = (const u8 *)files[0]+24, *bank = (const u8 *)files[1]+24;
    unsigned stride = (le16(cells+2)&1) ? 16 : 8;
    const u8 *table = cells + le32(cells+4);
    PcScriptSprite o = {0};
    PcObjSet set = {.cells=paths->ncer,.animations=paths->nanr,.count=count,.flags=2};
    if (count <= 24) CHECK(Script_LoadAnimatedSprite(&o, &set, -1));
    for (unsigned i=0; i<count; i++) {
        const u8 *seq = bank + le32(bank+4) + 16*i;
        const u8 *first = bank + le32(bank+8) + le32(seq+12);
        CHECK(le16(seq) == (unsigned)CellAnimation_GetFrameCount(slots[i]));
        for (unsigned j=0; j<le16(seq); j++) {
            const u8 *element = bank + le32(bank+12) + le32(first+8*j);
            unsigned id = le16(element), type = seq[4], offset = type == 2 ? 4 : 12;
            int dx = type ? (short)le16(element+offset) : 0;
            int dy = type ? (short)le16(element+offset+2) : 0;
            const u8 *cell = table + stride*id;
            const u8 *parts = table + stride*le16(cells) + le32(cell+4);
            unsigned n = le16(cell);
            CellAnimation_SetFrame(slots[i],j);
            CHECK(slots[i]->cell == (int)id && slots[i]->x == dx && slots[i]->y == dy);
            frames++;
            shifted += !!(dx || dy);
            if (count <= 24) CHECK(Script_SetCellPlayback(&o,0,1,i,j));
            int row = n ? (signed char)parts[0] : 0;
            int levels[] = {-64-row,-63-row,30,191-row,192-row};
            for (int k=0;k<5;k++) for (int engine=1;engine<=2;engine++) {
                int x = -17, y = levels[k], blend = k&1, order = (i+j)%32;
                int xy[] = {x*4096 + 2047, y*4096 - 2048};
                int pal = engine == 1 ? 96 : 3584;
                SpriteList_Clear(engine);
                void *last = SpriteList_AddAnimation(engine,slots[i],xy,0,0,NULL,order,2,0x1f80,pal,blend,0);
                CHECK(!inspect_nodes(engine,order,parts,n,x,y,dx,dy,blend,last,0));
                if (count > 24) continue;
                o.mask = 1u << i;
                o.screen = engine-1;
                o.position.x = x*16+15;
                o.position.y = y*16+7;
                o.slot = order;
                o.priority = 2;
                o.blend = blend;
                o.set.tile = 0x1f80;
                o.set.palette = pal;
                SpriteList_Clear(engine);
                CHECK(Script_AddAnimatedSprites(&o));
                CHECK(!inspect_nodes(engine,order,parts,n,x,y,dx,dy,blend,NULL,1));
                SpriteList_Clear(engine);
                o.active=o.visible=1;
                CHECK(Script_DrawSprite(&o));
                CHECK(!inspect_nodes(engine,order,parts,n,x,y,dx,dy,blend,NULL,1));
                script_frames++;
            }
        }
    }
    if (count <= 24) CHECK(Script_UnloadAnimatedSprite(&o));
    return 0;
}

#include <nitro/gx.h>
extern unsigned char host_io[8192],host_obj_tiles[2][0x40000],extended_obj[2][8192],host_palette[2048];
static unsigned mapping_errors, mapping_cases;
/* Single image requests share the same two-engine pools as animated cells. */
static int check_requests(void) {
    extern int Script_InitShared(int);
    static const char name[]="1234567890123456789012345678901";
    unsigned words[4]={1,2,3,4};
    unsigned enqueued=0;
    for (unsigned i=0;i<128;i++) {
        int screen=i&1;
        unsigned mode=(i>>1)&1, has_name=(i>>2)&1, flags=i>>3;
        CHECK(Script_InitShared(1));
        PcScriptSprite o={.screen=screen, .motion.id=4, .blend=1, .busy=1};
        o.state.pc=words;
        o.state.stack[3]=words+3;
        o.state.values[31]=-19;
        PcObjInput image={.name=has_name ? name : NULL,.mode=mode,.tile=0x3400,
                          .palette=0x160,.flags=flags,.position.components={-128,19,401}};
        unsigned prior[2]={0x58412406,0x82136902};
        for(int e=0;e<2;e++) memcpy(host_io+e*4096,prior+e,4);
        CHECK(Script_ResetSprite(&o,&image));
        CHECK(o.screen==screen && o.state.pc==words && o.state.stack[3]==words+3 &&
              o.state.values[31]==-19 && !o.blend && o.single && o.visible && o.active);
        CHECK(o.motion.id==-1 && !memcmp(&o.position,&image.position,sizeof o.position));
        CHECK(le32(host_io+screen*4096)==(prior[screen]|0x1000));
        CHECK(le32(host_io+(1-screen)*4096)==prior[1-screen]);
        CHECK(o.target.a==((flags&4)?-1:0x3400) && o.target.b==((flags&8)?-1:0x160));
        CHECK(o.target.mode==(screen ? 9 : 4) && o.target.flag==mode);
        const Request *r=duel_pending(0);
        int pending=has_name && (flags&12)!=12;
        CHECK(!!r==pending && !duel_pending(1) && o.busy==pending);
        if (r) {
            CHECK(r->type==2 && !memcmp(r->name,name,sizeof name) && !r->data);
            CHECK(r->a==o.target.a && r->b==o.target.b && r->sub==&o.target);
            CHECK(r->callback==Script_FinishSpriteLoad && r->arg==&o);
            r->callback(r->arg);
            CHECK(!o.busy);
            enqueued++;
        }
    }
    for (int i=0;i<128;i++) {
        PcScriptSprite o={.active=i&1,.visible=(i>>1)&1,.single=(i>>2)&1,.blend=(i>>3)&1,
                          .animate=(i>>4)&1,.wait=(i>>5)&1,.busy=(i>>6)&1};
        PcScriptSprite expected;
        memcpy(&expected,&o,sizeof o);
        expected.busy=0;
        Script_FinishSpriteLoad(&o);
        CHECK(!memcmp(&expected,&o,sizeof o));
    }
    CHECK(enqueued==48 && Script_InitShared(1));
    puts("128 image requests, 48 queued, 128 callback masks");
    return 0;
}
static int draw_gate(void) {
    unsigned short src[16]={0};
    for (int engine=1;engine<=2;engine++) for (int i=0;i<256;i++) {
        PcScriptSprite o={.active=i&1,.visible=(i>>1)&1,.single=(i>>2)&1,.blend=(i>>3)&1,
                          .animate=(i>>4)&1,.wait=(i>>5)&1,.busy=(i>>6)&1,
                          .palette=(i&128)?src:NULL,.duration=4,.screen=engine-1,
                          .position={.x=32*16,.y=32*16}};
        SpriteList_Clear(engine);
        CHECK(Script_DrawSprite(&o)==1);
        unsigned enabled=(i&3)==3;
        CHECK(le16((const u8 *)gSpriteQueues[engine-1]+0xa00)==
              (enabled && (i&4) && (i&96)!=96));
        CHECK(o.counter==(enabled && (i&144)==144));
    }
    puts("512 sprite draw masks");
    return 0;
}

static int check_packing(void) {
    /* EUR interleaved width/height table at 020c68f8. */
    const int dim[][2]={{8,8},{16,16},{32,32},{64,64},{16,8},{32,8},
                        {32,16},{64,32},{8,16},{8,32},{16,32},{32,64}};
    unsigned checks=0;
    for (int engine=1;engine<=2;engine++)
    for (int shape=0;shape<12;shape++)
    for (int frame=0;frame<4;frame++)
    for (int bits=0;bits<16;bits++) {
        int mode=bits&1, blend=(bits>>1)&1, priority=bits>>2;
        int w=dim[shape][0],h=dim[shape][1],order=shape+frame;
        PcScriptSprite o={.screen=engine-1,.slot=order,.frame=frame,.blend=blend,.priority=priority,
                          .image={.size=shape,.mode=mode,.tile=0x200,.palette=mode ? 1536 : 256},
                          .position.components={-1,4099,0}};
        SpriteList_Clear(engine);
        CHECK(Script_AddSprite(&o));
        const u8 *pool=gSpriteQueues[engine-1], *node=pool+0x400;
        CHECK(le16(pool+0xa00)==1 && !le16(pool+0xa02+order*2));
        unsigned y=(256-h/2)&255, x=(-1-w/2)&511;
        unsigned tile=4+w*h*frame/(mode ? 128 : 256);
        CHECK(le16(node)==(y|(mode<<13)|(blend<<10)|((shape/4)<<14)));
        CHECK(le16(node+2)==(x|((shape%4)<<14)));
        CHECK(le16(node+4)==(tile|(priority<<10)|((mode ? 3 : 8)<<12)));
        checks++;
    }
    printf("%u packed single sprites\n",checks);
    return 0;
}

static int check_images(SpriteFiles paths) {
    char image[260], colours[260];
    int stem = (int)strlen(paths.ncer) - 4;
    CHECK(stem > 0 && stem < 256);
    snprintf(image,sizeof image,"%.*sncgr",stem,paths.ncer);
    snprintf(colours,sizeof colours,"%.*snclr",stem,paths.ncer);
    paths.ncgr=image;
    paths.nclr=colours;
    PcSpriteData tiles=pc_sprite_picture(image), pal=pc_sprite_colors(colours);
    CHECK(tiles.bytes<=0x1f000 && pal.bytes==512);
    CHECK(le32((const u8 *)tiles.file+32)==0x200010);
    for (int sub=0;sub<2;sub++) for (int extended=0;extended<2;extended++) {
        unsigned prior[2]={0x80e11008,0x80d11008};
        unsigned expected[2]={prior[0],prior[1]};
        expected[sub]=(expected[sub]&0xffcfffef)|0x200010;
        for(int i=0;i<2;i++) memcpy(host_io+4096*i,prior+i,4);
        memset(host_obj_tiles,0xa5,sizeof host_obj_tiles);
        memset(host_palette,0xa5,sizeof host_palette);
        memset(extended_obj,0xa5,sizeof extended_obj);
        int target=extended ? 0x600 : 0x60, size=extended ? 512 : 32;
        AnimationBank *bank;
        CellBank *cells;
        CellAnimation *slot=NULL;
        void *loaded[2];
        SpriteSet_Load(&bank,&cells,&slot,0x1000,target,sub+1,&paths,extended,size,loaded);
        CHECK(bank && cells && slot && loaded[0] && loaded[1]);
        mapping_cases++;
        mapping_errors+=le32(host_io+4096*sub)!=expected[sub];
        CHECK(le32(host_io+4096*(1-sub))==prior[1-sub]);
        CHECK(!memcmp(host_obj_tiles[sub]+0x1000,tiles.data,tiles.bytes));
        memset(host_obj_tiles[sub]+0x1000,0xa5,tiles.bytes);
        for (size_t j=0;j<sizeof host_obj_tiles;j++) CHECK(((u8 *)host_obj_tiles)[j]==0xa5);
        u8 *dest=extended ? extended_obj[sub] : host_palette+0x200+1024*sub;
        CHECK(!memcmp(dest+target,pal.data,size));
        memset(dest+target,0xa5,size);
        for (size_t j=0;j<sizeof host_palette;j++) CHECK(host_palette[j]==0xa5);
        for (size_t j=0;j<sizeof extended_obj;j++) CHECK(((u8 *)extended_obj)[j]==0xa5);
        SpriteSet_Free(bank,&slot,loaded);
        CHECK(!slot && !loaded[0] && !loaded[1]);
    }
    Memory_FreeBlock(tiles.file);
    Memory_FreeBlock(pal.file);
    return 0;
}
static int check_palette_modes(void) {
    unsigned short src[16];
    for(int i=0;i<16;i++) src[i]=0x1234+i;
    for(int bits=0;bits<16;bits++) {
        int sub=bits&1, single=(bits>>1)&1, image=(bits>>2)&1, set=(bits>>3)&1;
        PcScriptSprite o={.screen=sub,.single=single,.image.flags=image,.set.flags=set};
        u8 *dest=(single ? image : set) ? extended_obj[sub] : host_palette+0x200+1024*sub;
        memset(host_palette,0xa5,sizeof host_palette);
        memset(extended_obj,0xa5,sizeof extended_obj);
        CHECK(Script_UploadSpritePalette(&o,src,32,32) && !memcmp(dest+32,src,32));
        CHECK(dest[31]==0xa5 && dest[64]==0xa5 && host_io[0x245]==0x85 && host_io[0x249]==0x83);
    }
    return 0;
}

static int check_banks(const char *path) {
    FILE *f=fopen(path,"r");
    CHECK(f);
    unsigned count=0, total=0, n;
    char ncer[256],nanr[256];
    while (fscanf(f,"%u %255s %255s",&n,ncer,nanr)==3) {
        CHECK(n>0 && n<=29);
        int before=duel_live_bytes(0);
        SpriteFiles files={.ncer=ncer,.nanr=nanr};
        AnimationBank *bank=NULL;
        CellBank *cells=NULL;
        CellAnimation sentinel={0},*slots[31];
        for (int i=0;i<31;i++) slots[i]=&sentinel;
        void *loaded[2]={0};
        pc_load_cell_set(&bank,&cells,slots+1,n,0,0,ENGINE_SUB,&files,0,0,loaded);
        CHECK(bank && cells && loaded[0] && loaded[1]);
        for (unsigned i=1;i<=n;i++) {
            CHECK(slots[i] && slots[i]!=&sentinel && CellAnimation_GetFrameCount(slots[i])>0);
            for (unsigned j=1;j<i;j++) CHECK(slots[j]!=slots[i]);
        }
        CHECK(slots[0]==&sentinel && slots[n+1]==&sentinel);
        CHECK(!check_draws(slots+1,n,loaded,&files));
        SpriteSet_Free(bank,slots+1,loaded);
        CHECK(!loaded[0] && !loaded[1] && duel_live_bytes(0)==before);
        for (unsigned i=0;i<31;i++) CHECK(slots[i]==((i && i<=n)?NULL:&sentinel));
        if (n==1) CHECK(!check_images(files));
        CHECK(duel_live_bytes(0)==before);
        count++;
        total+=n;
    }
    CHECK(feof(f) && count==164);
    fclose(f);
    printf("%u EUR banks, %u sequence owners and releases OK\n",count,total);
    return 0;
}

/* Combining two non-adjacent slots preserves ascending request order.
 * Only enabled, present elements below the declared count participate. */
static int check_masked_draws(PcScriptSprite *group) {
    u8 expected[64][6];
    const u8 *pool=gSpriteQueues[0];
    group->position.x=30*16;
    group->position.y=65*16;
    group->slot=11;
    int total=0, first=-1, last=-1;
    /* Empty initial cells are legal. Choose two visible slots. */
    for (int i=0;i<24;i++) {
        SpriteList_Clear(1);
        group->mask=1u<<i;
        CHECK(Script_AddAnimatedSprites(group));
        if (le16(pool+0xa00)) {
            if (first<0) first=i;
            last=i;
        }
    }
    CHECK(first>=0 && last>first+1);
    printf("visible initial animation slots %d through %d\n",first,last);
    for (int i=0;i<2;i++) {
        SpriteList_Clear(1);
        group->mask=1u<<(i?last:first);
        CHECK(Script_AddAnimatedSprites(group));
        int n=le16(pool+0xa00);
        CHECK(n>0 && n<=32);
        for (int j=0;j<n;j++)
            memcpy(expected[total++],pool+0x400+j*12,6);
    }
    PcScriptSprite sparse=*group;
    sparse.animations[first+1]=NULL;
    sparse.mask=(1u<<last)|(3u<<first);
    SpriteList_Clear(1);
    CHECK(Script_AddAnimatedSprites(&sparse) && le16(pool+0xa00)==(unsigned)total);
    for (int j=0;j<total;j++) CHECK(!memcmp(pool+0x400+j*12,expected[j],6));
    sparse.set.count=last;
    sparse.mask=(1u<<last)|(2u<<first);
    SpriteList_Clear(1);
    CHECK(Script_AddAnimatedSprites(&sparse) && le16(pool+0xa00)==0);
    return 0;
}

int main(int argc,char **argv) {
    CHECK(argc==3 && card_open_eur(argv[1]));
    CHECK(pc_quiz_graphics());
    SpriteList_Create(3);
    gLayerSpriteMappings[0]=0;
    gLayerSpriteMappings[1]=2;
    GX_SetBankForOBJExtPltt(32);
    GX_SetBankForSubOBJExtPltt(256);
    CHECK(!check_palette_modes());
    CHECK(!check_requests());
    CHECK(!check_packing());
    CHECK(!draw_gate());
    CHECK(!check_banks(argv[2]));
    fprintf(stderr,"%u/%u image mapping mismatches\n",mapping_errors,mapping_cases);
    CHECK(mapping_cases==172 && !mapping_errors);
    SpriteList_Free(1);
    SpriteList_Free(2);
    printf("%u frames (%u translated) %u script draws %u emitted %u clipped\n",
           frames,shifted,script_frames,emitted,clipped);
    int before=duel_live_bytes(0);
    PcScriptSprite owners[24]={0}, group={0};
    AnimationBank *banks[24];
    CellBank *cells;
    CellAnimation *refs[24];
    void *loaded[24][2];
    int used=0;
    for (int i=0;i<24;) {
        SpriteFiles files={.ncer="map/Menu_Cursor.LZNCER",.nanr="map/Menu_Cursor.LZNANR"};
        int count=2;
        if (i%4>=2) {
            files=i%4==2 ? pc_quiz_sets[1] : *pc_title_files(2,1);
            files.nclr=files.ncgr=NULL;
            count=1;
        }
        PcObjSet set={.cells=files.ncer,.animations=files.nanr,.count=count,.flags=2};
        CHECK(Script_LoadAnimatedSprite(&owners[used],&set,-1));
        pc_load_cell_set(banks+used,&cells,refs+i,count,0,0,ENGINE_SUB,&files,0,0,loaded[used]);
        for (int j=0;j<count;j++) group.animations[i+j]=owners[used].animations[j];
        i+=count;
        ++used;
    }
    group.set.count=24;
    SpriteList_Create(1);
    CHECK(!check_masked_draws(&group));
    SpriteList_Free(1);
    for (int bit=-2;bit<32;bit++) for (int on=0;on<=1;on++) {
        group.mask=on ? 0 : ~0u;
        unsigned bits=bit<0 ? ~0u : (1u<<bit);
        CHECK(Script_SetAnimationMask(&group,bit,on) && group.mask==(on ? bits : ~bits));
    }
    unsigned stops=0, ticks=0;
    for (int round=0;round<4;round++) {
        unsigned mask=round==0 ? 0 : round==1 ? 0xaaaaaa : round==2 ? 0x555555 : ~0u;
        CHECK(Script_SetCellPlayback(&group,65537,-1,-1,65536));
        for (int i=0;i<24;i++) {
            CHECK(group.paused[i]==1 && group.repeat[i]==65535);
            CHECK(!pc_sprite_frame(group.animations[i]));
        }
        group.mask=mask;
        for (int i=0;i<24;i++) {
            int frame=CellAnimation_GetFrameCount(refs[i])-1;
            int pause=(i+round)%7==0, repeat=(i/4+round)%4;
            CHECK(Script_SetCellPlayback(&group,65536+pause,65536+repeat,i,65536+frame));
            CHECK(group.paused[i]==pause && group.repeat[i]==repeat);
            CellAnimation_SetFrame(refs[i],frame);
            CellAnimation_SetActive(refs[i],1);
        }
        for (int tick=0;tick<200;tick++) {
            CHECK(Script_TickCellAnimations(&group));
            for (int i=0;i<24;i++) {
                CellAnimation *v=refs[i];
                if ((mask&(1u<<i)) && (i+round)%7) {
                    NNS_G2dTickCellAnimation(v,4096);
                    if (!CellAnimation_IsPlaying(v)) {
                        unsigned repeat=(i/4+round)&1;
                        stops|=1u<<repeat;
                        CellAnimation_SetFrame(v,repeat ? 0 : CellAnimation_GetFrameCount(v)-1);
                        if (repeat) CellAnimation_SetActive(v,1);
                    }
                }
                CHECK(pc_sprite_frame(group.animations[i])==(unsigned)CellAnimation_GetFrame(v));
                ++ticks;
            }
        }
    }
    for (int i=0,k=0;i<used;i++) {
        SpriteSet_Free(banks[i],refs+k,loaded[i]);
        k+=owners[i].set.count;
        CHECK(Script_UnloadAnimatedSprite(&owners[i]));
    }
    CHECK(duel_live_bytes(0)==before);
    CHECK(stops==3 && ticks==19200);
    printf("%u track frames, 68 mask writes, stop coverage %u OK\n",ticks,stops);
    return 0;
}
