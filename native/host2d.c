#include <stdlib.h>
#include <stddef.h>
#include "nitro/mi.h"
#include "host2d.h"
#include "nitro/g2.h"
#include "nitro/gx_load.h"

u32 pixels[2*N];
static unsigned live_sub_maps;
extern int host_obj_queued[2];
#include "scroll_bg.h"
static u16 background[2][4][N],objects[2][N];
static u8 priority_at[2][N];
static struct { const u8 *tiles,*cells; } obj[2];

#ifdef GX_MAP_QUEUE
#include "../../../text_bg_upload.h"
#endif
void func_0200592c(void) {
#ifdef GX_MAP_QUEUE
    memset(text_banks,0,sizeof text_banks);
#endif
    host_release_scrolling();
    live_sub_maps=0;
    memset(host_io,0,sizeof host_io);
    memset(background,255,sizeof background);
}
int func_0201e5b8(GraphicsLoadRequest *load) {
#ifndef GX_PROTOTYPE
    extern int host_load_obj(GraphicsLoadRequest *);
#ifdef GX_MAP_QUEUE
    extern size_t duel_block_length(const void *);
    int owned=duel_block_length(load->file)!=0;
    if (owned && load->map==-1 && load->tileOffset==-1)
        return upload_palette_only(load);
#endif
    if (load->layer==4 || load->layer==9) return host_load_obj(load);
#ifdef GX_MAP_QUEUE
    if (owned) return upload_text_bg(load);
#endif
    if (load->layer==0 && load->useArea && load->width==64 && load->height==64 && !load->useExtendedPalette) return scroll_upload(load);
    if (load->layer<9 && load->useExtendedPalette && ((load->width==64 && load->height==64) ||
            ((load->layer==3 || load->layer==0) && load->width==32 && load->height==32 && load->paletteOffset==512)))
        return scroll_upload(load);
    if (load->layer==7 && load->useArea && load->useExtendedPalette &&
        load->extendedSlot==7 && load->tileOffset==0x40 && load->paletteOffset==0x600 &&
        load->map==0 && load->left==0 && load->right==32 && load->x==0)
        return host_bg_region(7,load->file,load->top,load->bottom-load->top,load->y);
    if (load->map==-1 && load->tileOffset==-1 && load->useExtendedPalette &&
        load->layer>=5 && load->layer<=8 && load->extendedSlot<4) {
        extern void Vram_BeginSubBgPaletteLoad(void),Vram_EndSubBgPaletteLoad(void);
        extern void GXS_LoadBGExtPltt(const void *,unsigned,unsigned);
        const u8 *file=load->file;
        if (!file || host_size(file)<28 || memcmp(file+16,"PALT",4)) return 0;
        unsigned count=word(file+24);
        if (!count || count>256 || host_size(file)<28+2*count ||
            (unsigned)load->paletteOffset>0x2000-2*count) return 0;
        Vram_BeginSubBgPaletteLoad();
        GXS_LoadBGExtPltt(file+28,load->extendedSlot*0x2000+load->paletteOffset,2*count);
        Vram_EndSubBgPaletteLoad();
        return 1;
    }
    if (load->map==-1) {
        const u8 *file=load->file;
        size_t n=host_size(file);
        if ((load->layer!=6 && load->layer!=7) || n<28 || memcmp(file+16,"PALT",4)) return 0;
        size_t pos=16u+(size_t)word(file+20);
        if (pos<28 || pos+28>n || memcmp(file+pos,"BGDT",4)) return 0;
        size_t bytes=word(file+pos+24);
        size_t start=pos+28+(((size_t)word(file+pos+12)+3)&~(size_t)3);
        if (start>n || bytes>n-start || (unsigned)load->tileOffset>0x4000u*8 ||
            bytes>0x20000u-(unsigned)load->tileOffset) return 0;
        unsigned colors=word(file+24);
        if (load->paletteOffset>=0) {
            if (colors>(pos-28)/2 || colors>256 || load->paletteOffset+2*colors>512) return 0;
            GXS_LoadBGPltt(file+28,load->paletteOffset,colors*2);
        }
        u8 *dest=load->layer==7?G2S_GetBG2CharPtr():Vram_GetBankBaseE();
        if ((size_t)(dest-host_vram)+load->tileOffset+bytes>0xa0000) return 0;
        memcpy(dest+load->tileOffset,file+start,bytes);
        live_sub_maps|=1u<<(load->layer-5);
        return 1;
    }
#endif
    return host_bg_region(load->layer,load->file,0,24,0);
}
int host_bg_region(int layer,const u8 *p,int row,int rows,int destination) {
    if ((unsigned)layer>8 || layer%5>=4 || row<0 || rows<=0 || rows>24 ||
        destination<0 || destination>24-rows) return 0;
    size_t size=host_size(p);
    if (size<44) return 0;
    size_t start=16u+(size_t)word(p+20);
    if (start+28>size || memcmp(p+start,"BGDT",4)) return 0;
    size_t length=word(p+start+12);
    if (start+28+length>size || (size_t)row+rows>length/64) return 0;
    int bpp=p[start+8]?8:4;
    const u8 *map=p+start+28+row*64;
    if (layer>=5) live_sub_maps&=~(1u<<(layer-5));
    u16 *out=background[layer/5][layer%5]+destination*8*W;
    for (int i=0;i<rows*32;i++) {
        int entry=half(map+i*2);
        size_t offset=start+28+length+(entry&1023)*8*bpp;
        if (offset+8*bpp>size) return 0;
        for (int y=0;y<8;y++) for (int x=0;x<8;x++) {
            int ink=texel(p+offset,entry&1024?7-x:x,entry&2048?7-y:y,bpp);
            if ((size_t)30+2*ink>size) return 0;
            out[(i/32*8+y)*W+i%32*8+x]=ink?half(p+28+2*ink):65535;
        }
    }
    return 1;
}
void host_text_plane(int layer,int x,int y,int width,int height,const u8 *tiles,const u16 *pal) {
    if ((unsigned)layer>8 || layer%5>=4 || x<0 || y<0 || x+width>32 || y+height>24) return;
    if (layer>=5) live_sub_maps&=~(1u<<(layer-5));
    u16 *out=background[layer/5][layer%5];
    for (int v=0;v<height*8;v++) for (int u=0;u<width*8;u++) {
        int ink=texel(tiles+32*(v/8*width+u/8),u%8,v%8,4);
        out[(8*y+v)*W+8*x+u]=ink?pal[ink]:65535;
    }
}

#define LOAD(name,type) void *name(type **out,char *path) { return *out=host_file(path,4,0); }
LOAD(func_0201edac,void)
LOAD(func_0201ede4,void)
LOAD(func_0201ed74,AnimationBank)
void *func_0201ed3c(CellBank **out,char *path) {
    *out=host_file(path,4,0);
    obj[1].cells=(u8 *)*out;
    return *out;
}

void NNS_G2dLoadImage1DMapping(void *p,int offset,int bank,void *proxy) {
    (void)proxy;
    size_t bytes=host_size(p);
    if (bank<1 || bank>2 || bytes<48 || offset<0 || (size_t)offset+bytes-48>0x20000) return;
    memcpy(host_obj_tiles[bank-1]+offset,(u8 *)p+48,bytes-48);
    obj[bank-1].tiles=p;
}
static int event_objects,dynamic_tiles,choice_planes,map_objects;
void host_choice_planes(int enabled) { choice_planes=enabled; }
void host_obj_palette(const void *p,int offset,int bank,int extended,int bytes) {
    if (extended) {
        if (bank>=1 && bank<=2 && bytes==512 && offset>=0 && offset<=7680 && host_size(p)>=552)
            memcpy(extended_obj[bank-1]+offset,(const u8 *)p+40,512);
        return;
    }
    if (bank<1 || bank>2 || offset<0 || offset>512 || bytes<0 ||
        bytes>512-offset || host_size(p)<40u+bytes) return;
    memcpy(host_palette+(bank-1)*1024+512+offset,(const u8 *)p+40,bytes);
}
void NNS_G2dLoadPalette(void *p,int offset,int bank,void *proxy) {
    (void)proxy;
    host_obj_palette(p,offset,bank,0,512);
}
void NNS_G2dInitAnimCtrl(AnimationControl *ctrl) { memset(ctrl,0,sizeof *ctrl); }
void NNS_G2dInitCellAnimation(CellAnimation *anim,AnimationBank *bank,CellBank *cells) {
    anim->control.sequenceIndex=0; anim->control.sequence=bank; anim->control.time=0; anim->cellBank=cells;
}
void NNS_G2dTickCellAnimation(CellAnimation *anim,int step) {
    const u8 *p=anim->control.sequence;
    size_t size=host_size(p);
    if (size<64 || !anim->control.active) return;
    anim->control.time+=step;
    int frame=anim->control.time/4096;
    unsigned sequence=(unsigned)anim->control.sequenceIndex;
    size_t record=24u+(size_t)word(p+28)+16u*sequence;
    if (sequence>=half(p+24) || record+16>size) return;
    size_t pos=24u+(size_t)word(p+32)+word(p+record+12);
    if (word(p+record+8)==2 && pos+8u*half(p+record)<=size) {
        int duration=0;
        for (int i=0;i<half(p+record);i++) duration+=half(p+pos+8*i+4);
        if (duration) frame%=duration;
    }
    for (int i=0;i<half(p+record) && pos+8<=size;i++,pos+=8) {
        size_t cell=24+(size_t)word(p+36)+word(p+pos);
        if (cell+2>size) return;
        anim->control.frame=(void *)(p+pos);
        anim->cell=half(p+cell);
        frame-=half(p+pos+4);
        if (frame<0) return;
    }
}

/* NANR offsets are relative to the beginning of the animation block. */
static const u8 *map_frames(CellAnimation *a,unsigned *count) {
    const u8 *p=a->control.sequence;
    size_t n=host_size(p);
    unsigned i=a->control.sequenceIndex;
    if (n<48 || i>=half(p+24)) abort();
    size_t seq=24u+(size_t)word(p+28)+16u*i;
    if (seq+16>n) abort();
    *count=half(p+seq);
    size_t off=24u+(size_t)word(p+32)+word(p+seq+12);
    if (!*count || off+8u*(*count)>n) abort();
    return p+off;
}
int map_frame(void *ptr,int count_only) {
    CellAnimation *a=ptr;
    unsigned count;
    const u8 *frames=map_frames(a,&count);
    if (count_only) return count;
    for (unsigned i=0;i<count;i++) if (frames+8*i==a->control.frame) return i;
    abort();
}
void map_set_frame(void *ptr,unsigned index) {
    CellAnimation *a=ptr;
    unsigned count,ticks=0;
    const u8 *frames=map_frames(a,&count);
    if (index>=count) abort();
    for (unsigned i=0;i<index;i++) ticks+=half(frames+8*i+4);
    if (ticks>0x7ffff) abort();
    int active=a->control.active;
    a->control.time=ticks*4096;
    a->control.active=1;
    NNS_G2dTickCellAnimation(a,0);
    a->control.active=active;
}

int NNS_G2dMakeCellToOams(Sprite *out,u16 free,int cell,void *matrix,int *pos,u16 affine,int twice) {
    (void)matrix;(void)affine;(void)twice;
    const u8 *p=obj[1].cells;
    size_t size=host_size(p);
    if (size<48 || (unsigned)cell>=half(p+24) || 56+8*(unsigned)cell>size) return 0;
    const u8 *entry=p+48+8*cell;
    size_t off=48+8*half(p+24)+(size_t)word(entry+4);
    int count=half(entry);
    if (off+6*count>size || count>free || count>128) return 0;
    for (int i=0;i<count;i++,off+=6) {
        int a=half(p+off),b=half(p+off+2);
        a=(a&~255)|((a+((pos[1]+2048)>>12))&255);
        b=(b&~511)|((b+((pos[0]+2048)>>12))&511);
        out[i]=(Sprite){a|((u32)b<<16),half(p+off+4),0};
    }
    return count;
}


/* DS OBJ matrices are stored in the fourth halfword of four OAM
 * entries. The inverse texture transform is signed 8.8 about the centre. */
static int sample_object(int screen,int a,int b,int w,int h,int x,int y,int *u,int *v) {
    if (!(a&256)) {
        *u=(b&4096)?w-1-x:x;
        *v=(b&8192)?h-1-y:y;
        return 1;
    }
    const u8 *m=host_oam+1024*screen+32*((b>>9)&31)+6;
    x-=(a&512)?w:w/2;
    y-=(a&512)?h:h/2;
    *u=(((short)half(m)*x+(short)half(m+8)*y)>>8)+w/2;
    *v=(((short)half(m+16)*x+(short)half(m+24)*y)>>8)+h/2;
    return (unsigned)*u<(unsigned)w && (unsigned)*v<(unsigned)h;
}
static void sprites(int s) {
    static const u8 shapes[3][4][2]={
        {{8,8},{16,16},{32,32},{64,64}},
        {{16,8},{32,8},{32,16},{64,32}},
        {{8,16},{8,32},{16,32},{32,64}}
    };
    memset(objects[s],255,sizeof objects[s]);
    /* Each engine owns a DISPCNT and its own OBJ bank. The boundary
     * scales the starting tile number only, never the intra-sprite pitch. */
    unsigned display=word(host_io+4096*s);
    int queued1d=host_obj_queued[s] && (display&16);
    int mapped=queued1d ||
        (event_objects && s==1) || dynamic_tiles || (!s && (choice_planes || map_objects));
    unsigned boundary=queued1d ? 32u<<((display>>20)&3) : mapped ? 128 : 32;
    const u8 *file=obj[s].tiles;
    size_t size=host_size(file);
    if (mapped) { file=host_obj_tiles[s]; size=sizeof host_obj_tiles[s]; }
    if (size<48) return;
    for (int i=host_obj_shown[s]-1;i>=0;i--) {
        const u8 *sprite=host_oam+1024*s+i*8;
        int a=half(sprite),b=half(sprite+2),c=half(sprite+4);
        if ((a>>14)>=3 || (a&768)==512) continue;
        const u8 *shape=shapes[a>>14][b>>14];
        int w=shape[0],h=shape[1],bpp=(a&8192)?8:4;
        int scale=(a&768)==768?2:1;
        for (int y=0;y<h*scale;y++) for (int x=0;x<w*scale;x++) {
            int dx=(b+x)&511,dy=(a+y)&255;
            if (dx>=W || dy>=H) continue;
            int u,v;
            if (!sample_object(s,a,b,w,h,x,y,&u,&v)) continue;
            size_t start=(mapped?0:48)+(c&1023)*boundary+(v/8*(w/8)+u/8)*8*bpp;
            if (start+8*bpp>size) continue;
            int ink=texel(file+start,u%8,v%8,bpp);
            // Lower OBJ priority number wins. Equal priorities keep the first OAM entry.
            if (ink && objects[s][dy*W+dx]!=0xffff && priority_at[s][dy*W+dx]<((c>>10)&3)) continue;
            if (ink) priority_at[s][dy*W+dx]=(c>>10)&3;
            if (ink && mapped && bpp==8)
                objects[s][dy*W+dx]=half(extended_obj[s]+(c>>12)*512+2*ink);
            else if (ink) objects[s][dy*W+dx]=half(host_palette+s*1024+512+
                2*(ink+(bpp==4?(c>>12)*16:0)));
        }
    }
}
static u32 colour(int s,int plane,u16 top,int under,u16 back) {
    int effect=half(host_io+4096*s+80);
    int master=half(host_io+4096*s+108);
    int level=host_master_level(master);
    int coeff=half(host_io+4096*s+82);
    int a=(effect&192)==64?coeff&31:half(host_io+4096*s+84)&31,b=(coeff>>8)&31;
    if (a>16) a=16;
    if (b>16) b=16;
    u32 rgb=0;
    for (int bit=0;bit<15;bit+=5) {
        int c=(top>>bit)&31;
        if (effect&plane) {
            if ((effect&192)==64 && ((effect>>8)&under)) c=(c*a+((back>>bit)&31)*b)/16;
            if ((effect&192)==128) c+=(31-c)*a/16;
            if ((effect&192)==192) c-=c*a/16;
        }
        if (c>31) c=31;
        if (level<0) c-=c*(-level)/16;
        else c+=(31-c)*level/16;
        rgb=(rgb<<8)|(c*255/31);
    }
    return rgb;
}
void host_set_tile_planes(int enabled) {
    dynamic_tiles=enabled;
    event_objects=enabled;
}
static u16 bg_pixel(int s,int layer,int x,int y,int control) {
    if (((!s && choice_planes && layer>=2) ||
            ((dynamic_tiles || (s && (live_sub_maps & (1u<<layer)))) && layer<3))
            && !(control&BG_256_COLOURS)) {
        const u8 *base=host_vram+(s?0x80000:0);
        unsigned map=((control>>8)&31)*0x800;
        int entry=half(base+map+2*(y/8*32+x/8));
        unsigned tile=((control>>2)&15)*0x4000+(entry&1023)*32;
        if (tile+32>(s?0x20000:0x80000)) return 65535;
        int ink=texel(base+tile,entry&1024?7-x%8:x%8,entry&2048?7-y%8:y%8,4);
        return ink?(half(host_palette+s*1024+2*(ink+(entry>>12)*16))&0x7fff):65535;
    }
    if (!s && !layer && !(control&BG_256_COLOURS)) {
        int entry=G2_GetBG0ScrPtr()[y/8*32+x/8];
        int ink=texel(host_vram+(entry&1023)*32,x%8,y%8,4);
        return ink?BG_PALETTE(entry>>12)[ink]:65535;
    }
    return background[s][layer][y*W+x];
}

static void present_engines(int first_engine,int end_engine) {
    int swap_displays=!(REG_POWCNT1&LCD_SWAP);
    for (int s=first_engine;s<end_engine;s++) {
        const u8 *io=host_io+4096*s;
        int planes=(word(io)>>8)&31;
        sprites(s);
        int order[4],count=0;
        for (int priority=0;priority<4;priority++) for (int i=0;i<4;i++)
            if ((planes&(1<<i)) && (half(io+8+2*i)&3)==priority) order[count++]=i;
        for (int j=0;j<N;j++) {
            int front=0,under=0,first=4,second=4;
            u16 top=0,back=0;
            for (int k=0;k<count;k++) {
                int i=order[k],control=half(io+8+2*i);
                int x=(j%W+half(io+16+4*i))&((control&BG_WIDTH_512)?511:255);
                int y=(j/W+half(io+18+4*i))&255;
                const ScrollBG *bg=&scrolling[s][i];
                u16 c;
                if (bg->map) {
                    if (i==3 && (word(io)&7)==3) {
                        /* Extended affine BG3, 8 fractional bits. */
                        int ax=(int32_t)(word(io+0x38)<<4)>>4;
                        int ay=(int32_t)(word(io+0x3c)<<4)>>4;
                        x=(ax+(int16_t)half(io+0x30)*(j%W)+(int16_t)half(io+0x32)*(j/W))>>8;
                        y=(ay+(int16_t)half(io+0x34)*(j%W)+(int16_t)half(io+0x36)*(j/W))>>8;
                        if (control&0x2000) {
                            x=(unsigned)x%(bg->width*8);
                            y=(unsigned)y%(bg->height*8);
                        }
                    } else {
                        x=(j%W+half(io+16+4*i))&511;
                        y=(j/W+half(io+18+4*i))&511;
                    }
                    if (!scroll_sample(bg,x,y,&c)) continue;
#ifdef GX_MAP_QUEUE
                } else if ((text_banks[s]&(1u<<i)) || (text_banks[s] && i==1)) {
                    c=sample_text_bg(s,i,x,y,control);
#endif
                } else {
                    if (x>=W || y>=H) continue;
                    c=bg_pixel(s,i,x,y,control);
                }
                if (c==65535) continue;
                if (!front) { front=1<<i; top=c; first=control&3; }
                else { under=1<<i; back=c; second=control&3; break; }
            }
            if ((planes&PLANE_OBJ) && objects[s][j]!=65535) {
                if (priority_at[s][j]<=first) {
                    under=front; back=top; front=PLANE_OBJ; top=objects[s][j];
                } else if (priority_at[s][j]<=second) {
                    under=PLANE_OBJ; back=objects[s][j];
                }
            }
            pixels[(s^swap_displays)*N+j]=colour(s,front,top,under,back);
        }
    }
}
/* BG1 on the map is written directly during the update. Scan it before
 * the next foreground write. The dialogue engine uses queued uploads. */
static int main_scanned;
void host_map_scanout(void) {
    if (!scrolling[0][1].map || !(REG_DISPCNT & (1<<9))) return;
    present_engines(0,1);
    main_scanned=1;
}
void host_present(void) {
    present_engines(main_scanned,2);
    main_scanned=0;
}
const u16 *host_layer(int screen,int layer) {
    return background[screen][layer];
}

// The OAM list submitted during an update becomes visible next VBlank.
// Same pool offsets as 02005dac/02005d54/02005e20. Only the final callback
// is a native pointer. Slot lists are submitted to the next display update.
typedef struct DrawPool {
    Sprite out[128];
    struct { Sprite sprite; short next,pad; } nodes[128];
    unsigned short head;
    short slots[32];
    char pad[6];
    void (*submit)(struct DrawPool *,int,int);
} DrawPool;
_Static_assert(offsetof(DrawPool,slots)==0xa02 && offsetof(DrawPool,submit)==0xa48,"OAM pool");
static DrawPool queues[2];
DrawPool *gSpriteQueues[2]={queues,queues+1};
#ifdef GX_MAP_QUEUE
char *SpriteList_GetAffine(int engine,int index) {
    if ((unsigned)(engine-1)>1 || (unsigned)index>=32) abort();
    return (char *)&queues[engine-1].out[index*4];
}
#endif
extern void func_02005ca0(int),func_02005e20(int);
extern Sprite *func_02005dac(int,int);
void func_02005d0c(int which) {
    MIi_CpuClearFast(0xc0,queues[which-1].out,0x400);
}
static void submit_objects(DrawPool *pool,int offset,int bytes) {
    int s=pool-queues;
    host_obj_queued[s]=1;
    host_obj_shown[s]=pool->head;
    memcpy(host_oam+1024*s+offset,pool->out,bytes);
}
void func_02005bfc(int engines) {
    for (int i=0;i<2;i++) if (engines&(1<<i)) {
        queues[i].submit=submit_objects;
        func_02005ca0(i+1);
    }
}
int func_02005c60(int engine) {
    if (engine<1 || engine>2) return 0;
    func_02005ca0(engine);
    host_obj_queued[engine-1]=0;
    host_obj_shown[engine-1]=0;
    queues[engine-1].submit=NULL;
    return 1;
}
void map_submit_people(void) {
    map_objects=1;
    func_02005e20(1);
    func_02005ca0(1);
}
void map_release_people(void) { map_objects=0; }
void host_obj_begin(void) {
    if (!event_objects) {
        queues[1].submit=submit_objects;
        func_02005ca0(2);
        event_objects=1;
    }
    func_02005e20(2);
    func_02005ca0(2);
}
Sprite *host_draw_cell(int engine,CellBank *bank,int cell,int *pos,int tile,int palette,int slot,int priority,int mode,int mosaic) {
    if ((unsigned)slot>=32 || (unsigned)(engine-1)>1) return NULL;
    obj[1].cells=(u8 *)bank;
    Sprite parts[128],*out=NULL;
    int count=NNS_G2dMakeCellToOams(parts,128,cell,NULL,pos,0,0);
    for (int i=count-1;i>=0;i--) {
        out=func_02005dac(engine,slot);
        if (!out) return NULL;
        Sprite part=parts[i];
        // 0201e964 overrides these fields for every piece. The 0201eaa0
        // path keeps the authored cell attributes.
        if (mode>=0) part.attr01=(part.attr01&~0x1c00u)|((mode&3)<<10)|((mosaic&1)<<12);
        int pal=palette>=0x200?palette>>9:palette>>5;
        part.attr2=((part.attr2+(tile>>7))&1023)|(priority<<10)|
                   ((((part.attr2>>12)+pal)&15)<<12);
        memcpy(out,&part,6);
    }
    return out;
}
void host_obj_cell(CellAnimation *anim,int x,int y,int tile,int palette,int slot,int priority) {
    if (!anim) return;
    int pos[]={x,y};
    host_draw_cell(2,anim->cellBank,anim->cell,pos,tile,palette,slot,priority,-1,0);
}

#ifdef GX_PLACEMENT_TEST
int match_scroll_layer(unsigned layer,const u16 *expected) {
    if (layer>=4) return 0;
    const ScrollBG *bg=&scrolling[0][layer];
    if (!bg->map || bg->width!=32 || bg->height!=24) return 0;
    for (unsigned i=0;i<256*192;i++) {
        u16 colour=65535;
        scroll_sample(bg,i%256,i/256,&colour);
        if (colour!=expected[i]) return 0;
    }
    return 1;
}
#endif


#ifdef GX_PLACEMENT_TEST
/* Run in a fresh process before loading graphics. Opposite bank modes
 * and different colours catch an engine selector shared by mistake. */
int check_obj_boundaries(void) {
    for (unsigned pass=0;pass<2;pass++) {
        for (unsigned s=0;s<2;s++) {
            u32 display=16u|((pass^s)<<21);
            memcpy(host_io+4096*s,&display,4);
            u16 attrs[4]={0x4000,0,1,0}; /* 16 x 8, 4bpp, tile number 1 */
            memcpy(host_oam+1024*s,attrs,sizeof attrs);
            host_obj_queued[s]=host_obj_shown[s]=1;
            for (int i=1;i<=4;i++) {
                u8 tile[32];
                memset(tile,17*i,32);
                (s?GXS_LoadOBJ:GX_LoadOBJ)(tile,i<3?32*i:128+32*(i-3),32);
                u16 colour=0x100*(s+1)+i;
                memcpy(host_palette+s*1024+512+2*i,&colour,2);
            }
        }
        for (unsigned s=0;s<2;s++) {
            sprites(s);
            for (unsigned y=0;y<8;y++) for (unsigned x=0;x<16;x++)
                if (objects[s][y*W+x]!=0x100*(s+1)+1+2*(pass^s)+x/8) return 0;
            if (objects[s][16]!=65535 || objects[s][8*W]!=65535) return 0;
        }
    }
    for(int s=0;s<2;s++) {
        memset(host_io+4096*s,0,4);
        memset(host_obj_tiles[s],0,192);
        memset(host_palette+s*1024+512,0,10);
        memset(host_oam+1024*s,0,8);
        host_obj_queued[s]=host_obj_shown[s]=0;
        sprites(s);
    }
    return 1;
}
int check_obj_affine(void) {
    extern char *SpriteList_SetAffine(int,int,int,int,int,int *);
    for (int s=0;s<2;s++) for (int i=0;i<32;i++) {
        int m[4],u,v;
        char *p=SpriteList_SetAffine(s+1,i,4096,4096,(i&1)*16384,m);
        if (p!=(char *)queues[s].out+32*i) return 0;
        unsigned char *dst=host_oam+1024*s+32*i;
        unsigned char original[32];
        memcpy(original,dst,32);
        memcpy(dst,p,32);
        for (int y=0;y<16;y++) for (int x=0;x<16;x++) {
            int ok=sample_object(s,256,512*i,16,16,x,y,&u,&v);
            if (i&1) {
                if (ok!=(x!=0) || u!=y || v!=16-x) return 0;
            } else if (!ok || u!=x || v!=y) return 0;
            int a,b;
            if (sample_object(s,768,512*i,16,16,x+8,y+8,&a,&b)!=ok || a!=u || b!=v) return 0;
        }
        memcpy(dst,original,32);
    }
    return 1;
}
#endif
