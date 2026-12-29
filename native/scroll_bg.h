#pragma once
// Scrolling extended-palette BGDT layers may be larger than the viewport.
// Their immutable resources are owned by the session's card cache.
typedef struct { const u8 *map,*tiles,*palette; unsigned width,height,bpp; } ScrollBG;
static ScrollBG scrolling[2][4];
void host_release_scrolling(void) { memset(scrolling,0,sizeof scrolling); }
static u16 half(const u8 *p) { u16 v; memcpy(&v,p,2); return v; }
static u32 word(const u8 *p) { u32 v; memcpy(&v,p,4); return v; }
int func_0201d47c(GraphicsLoadRequest *load) {
    *load=(GraphicsLoadRequest){.width=32,.height=32}; return 0;
}

static int texel(const u8 *tile,int x,int y,int bpp) {
    int pos=y*8+x;
    return bpp==8?tile[pos]:(tile[pos/2]>>((x&1)*4))&15;
}

static int scroll_upload(GraphicsLoadRequest *load) {
    if (load->layer>=9 || load->layer==4) return 0;
    const u8 *p=load->file;
    size_t size=host_size(p);
    if (size<60 || memcmp(p+16,"PALT",4)) return 0;
    unsigned colours=word(p+24);
    if (colours!=16 && colours!=256) return 0;
    size_t block=16u+(size_t)word(p+20);
    if (block<28+2*colours || block+28>size || memcmp(p+block,"BGDT",4)) return 0;
    unsigned bpp=p[block+8]==1 ? 8 : 4;
    if (p[block+8]>1 || (bpp==8 && colours!=256) || (bpp==4 && load->useExtendedPalette)) return 0;
    unsigned width=half(p+block+16),height=half(p+block+18);
    size_t length=word(p+block+12),bytes=word(p+block+24);
    if (!width || !height || width>64 || height>64 || length!=2*width*height ||
        block+28+length+bytes>size || load->x || load->y || load->tileOffset || (load->paletteOffset && !((load->layer==3 || load->layer==0) && load->paletteOffset==512))) return 0;
    const u8 *map=p+block+28;
    for (size_t i=0;i<length;i+=2) {
        unsigned entry=half(map+i);
        if ((entry>>12)>=(bpp==8?1:colours/16) || 8*bpp*((entry&1023)+1)>bytes) return 0;
    }
    if (load->useArea) {
        if (load->left || load->top || load->right>width || load->bottom>height) return 0;
    }
    scrolling[load->layer/5][load->layer%5]=(ScrollBG){map,map+length,p+28,width,height,bpp};
    return 1;
}

static int scroll_sample(const ScrollBG *bg,int x,int y,u16 *out) {
    if ((unsigned)x>=bg->width*8 || (unsigned)y>=bg->height*8) return 0;
    unsigned entry=half(bg->map+2*(y/8*bg->width+x/8));
    const u8 *tile=bg->tiles+8*bg->bpp*(entry&1023);
    unsigned ink=texel(tile,(x&7)^(entry&1024?7:0),(y&7)^(entry&2048?7:0),bg->bpp);
    if (!ink) return 0;
    *out=half(bg->palette+2*(ink+16*(entry>>12)));
    return 1;
}
