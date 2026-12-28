/* The source may be released immediately after GraphicsLoad_Run. Store
 * text-mode cells and tiles in video memory, never in the scrolling cache. */
#ifdef GX_DIRECT
#include "pc/bg_banks.h"
#endif
static unsigned text_banks[2];
extern u8 host_sub_bg_ext[0x8000];
static u8 *ext_slot(int s,unsigned slot) {
    if(slot>=4) abort();
    if(s) return host_sub_bg_ext+8192*slot;
#ifdef GX_DIRECT
    return pc_main_bg_slot(slot);
#else
    static u8 main_ext[0x8000];
    return main_ext+8192*slot;
#endif
}

/* GraphicsLoad_Run dispatches PALT independently of the following block.
 * A BGDT palette can be routed to OBJ and conversely. */
static int upload_palette_only(const BackgroundLoad *b) {
    extern u8 extended_obj[2][8192];
    const u8 *p=b->file;
    size_t n=host_size(p);
    unsigned sub=b->layer/5,obj=b->layer%5==4;
    if (sub>1 || n<28 || half(p+12)!=16 || !half(p+14) ||
        memcmp(p+16,"PALT",4)) return 0;
    size_t block=word(p+20);
    if (block<12 || block>n-16 || word(p+24)>(block-12)/2) return 0;
    if (b->paletteOffset<0 || b->extendedSlot>=4) return 1;
    unsigned limit=b->useExtendedPalette?8192:512;
    size_t bytes=b->unk20?(unsigned)b->unk20:word(p+24)*2;
    unsigned offset=b->paletteOffset;
    if (bytes>block-12 || offset>limit || bytes>limit-offset) return 0;
    u8 *dst=host_palette+sub*1024+obj*512;
    if (b->useExtendedPalette)
        dst=obj?extended_obj[sub]:ext_slot(sub,b->extendedSlot);
    memcpy(dst+offset,p+28,bytes);
    return 1;
}

static int upload_text_cells(const BackgroundLoad *b,u16 *output,size_t cells,int queued) {
    const u8 *p=b->file;
    size_t n=host_size(p);
    unsigned s=b->layer/5,l=b->layer%5;
    if (s>1 || l>3 || b->map < -1 || (b->map >= 0 && (b->map & 1)) ||
        n<28 || memcmp(p+16,"PALT",4)) return 0;
    size_t pos=16u+(size_t)word(p+20);
    unsigned colors=word(p+24);
    if (!colors || colors>256 || pos<28+2*colors || pos+28>n || memcmp(p+pos,"BGDT",4)) return 0;
    const u8 *bg=p+pos,*io=host_io+s*4096;
    unsigned ctrl=half(io+8+2*l),width=half(bg+16),height=half(bg+18);
    unsigned stride=bg[8]?64:32,bytes=word(bg+24);
    /* GraphicsLoad_WriteMap selects a source rectangle without cropping
     * the character data. Source rows keep the pitch of the whole sheet. */
    unsigned left=b->useArea?b->left:0,top=b->useArea?b->top:0;
    unsigned right=b->useArea?b->right:width,bottom=b->useArea?b->bottom:height;
    if (left>right || right>width || top>bottom || bottom>height) return 0;
    unsigned mode=word(io)&7;
    /* The loader also stages 4-bit text menus before switching modes. */
    int extended=bg[8] && ((l>=2 && mode==5) || (l==3 && mode==3));
    /* GraphicsLoad_LoadBackground splits text rectangles at 32-cell
     * boundaries. A software destination still has its own 32-cell pitch. */
    unsigned columns=!output && !extended && (ctrl&0x4000)?2:1;
    unsigned rows=!output && !extended && (ctrl&0x8000)?2:1;
    /* A tiles-only transfer stages bytes for a later display mode. Only
     * a map write interprets them using the layer's current color depth. */
    if (bg[8]>1 || (b->map>=0 && (extended ? (ctrl&0x80) || !bg[8] :
                                 !!(ctrl&BG_256_COLOURS)!=bg[8])) || !width || !height ||
        width>127 || height>127 || width*height*2!=word(bg+12) ||
        /* A tiles-only sheet need not fit a 32x32 screen. */
        (!queued && b->map>=0 && (b->x+right-left>32*columns || b->y+bottom-top>32*rows)) ||
        b->tileOffset< -1 || (b->tileOffset!=-1 && b->tileOffset%stride) || bytes%stride ||
        b->paletteOffset< -1 || (b->useExtendedPalette && !bg[8])) return 0;
    size_t start=pos+28+((width*height*2+3)&~3u);
    size_t limit=s?0x20000:0x80000;
#ifdef GX_DIRECT
    limit=pc_bg_length(s);
#endif
    size_t tiles=((ctrl>>2)&15)*0x4000+(s?0:((word(io)>>24)&7)*65536);
    size_t map=((ctrl>>8)&31)*2048+(s?0:((word(io)>>27)&7)*65536);
    /* GraphicsLoad_LoadBackground replaces a VRAM destination with
     * func_0201ddac(x,y) before CopyMap. Only the first piece of a split
     * rectangle keeps the supplied displacement. It tests the original
     * rectangle fields even for a full sheet (normally all four are 0). */
    size_t addressSpace=s?0x20000:0x80000;
    if (b->map>=0 && (unsigned)b->map>=addressSpace) return 0;
    int split=(b->x<32 && b->x+b->right-b->left>=32) ||
              (b->y<32 && b->y+b->bottom-b->top>=32);
    unsigned first=split && b->map>0?(unsigned)b->map:0;
    unsigned pal=b->paletteOffset<0?0:b->paletteOffset,base=b->tileOffset/stride;
    unsigned paletteBytes=b->unk20?(unsigned)b->unk20:colors*2;
    /* A sign-extended negative slot selects a bank already in VRAM.
     * Still validate every referenced map index below. */
    unsigned paletteLimit=b->useExtendedPalette?8192u:512u;
    if (start>n || bytes>n-start || (b->tileOffset!=-1 && tiles+b->tileOffset+bytes>limit) ||
        (b->map>=0 && !output && (map+2048*columns*rows>addressSpace || map+first+2048>addressSpace)) ||
        paletteBytes>pos-28 || (b->paletteOffset>=0 && b->extendedSlot<4 &&
        (pal>paletteLimit || paletteBytes>paletteLimit-pal))) return 0;
    u8 *mem=host_vram+s*0x80000;
#ifdef GX_DIRECT
    mem=pc_bg_base(s);
#endif
    /* GraphicsLoad_WriteMap retains a 32-cell pitch even for narrow sheets. */
    if (output && (b->map || b->x || b->y || 32*(bottom-top)!=cells)) return 0;
    /* Script requests use the 32x32 default destination, no rectangle.
     * GraphicsLoad_LoadBackground subtracts 32 once per axis. WriteMap
     * ignores both coordinates for a complete 32-wide sheet and otherwise
     * copies rows with a linear 32-cell pitch, even across a block edge. */
    unsigned origin=0;
    if (queued) {
        if (output || b->map || b->useArea || b->width!=32 || b->height!=32) return 0;
        if (width!=32)
            origin=(b->x>=32?b->x-32:b->x)+32*(b->y>=32?b->y-32:b->y);
        if (map+2*(origin+32*(height-1)+width)>addressSpace) return 0;
    }
    if (b->map>=0) {
        /* WriteMap still adds the disabled offsets. The tile division
         * is unsigned and the palette shift is arithmetic. Narrow the
         * sum only once, when writing the complete 16-bit cell. */
        unsigned bank=pal/(bg[8]?512:32);
        unsigned bias=base+(b->paletteOffset==-1?0xf000u:bank<<12);
        for (unsigned y=top;y<bottom;y++) {
            for (unsigned x=left;x<right;x++) {
                unsigned cell=half(bg+28+2*(y*width+x));
                if ((b->tileOffset!=-1 && (cell&1023)+base>1023) || (cell>>12)+bank>15) return 0;
            }
        }
        for (unsigned y=top;y<bottom;y++) {
            for (unsigned x=left;x<right;x++) {
                u16 cell=half(bg+28+2*(y*width+x))+bias;
                unsigned dx=b->x+x-left,dy=b->y+y-top;
                unsigned block=(dy/32)*columns+dx/32;
                unsigned dst=(block ? block*1024 : first/2)+(dy%32)*32+dx%32;
                if (queued) dst=origin+y*32+x;
                if (output) output[dst]=cell;
                /* F+G cover only the first 32 KiB. Unmapped writes must
                 * neither wrap into the active screen nor alter textures. */
                else if (map+2*dst+2<=limit) memcpy(mem+map+2*dst,&cell,2);
            }
        }
    }
    if (b->tileOffset!=-1 && !b->keepTiles) memcpy(mem+tiles+b->tileOffset,p+start,bytes);
    /* The SDK sign-extends the three-bit slot before testing it. */
    if (b->paletteOffset>=0 && b->extendedSlot<4) {
        u8 *palette=b->useExtendedPalette?ext_slot(s,b->extendedSlot):host_palette+s*1024;
        memcpy(palette+pal,p+28,paletteBytes);
    }
    text_banks[s]|=1u<<l;
    return 1;
}

int upload_text_map(const BackgroundLoad *b,u16 *output,size_t cells) {
    return upload_text_cells(b,output,cells,0);
}

static int upload_text_bg(const BackgroundLoad *b) {
    return upload_text_map(b,NULL,0);
}

static inline u16 sample_text_bg(int s,int layer,int x,int y,unsigned control) {
    const u8 *io=host_io+s*4096,*mem=host_vram+s*0x80000;
    unsigned limit=s?0x20000:0x80000;
#ifdef GX_DIRECT
    mem=pc_bg_base(s);
    limit=pc_bg_length(s);
#endif
    unsigned map=((control>>8)&31)*2048+(s?0:((word(io)>>27)&7)*65536);
    unsigned pos=map+(x>>8)*2048+2*(y/8*32+(x&255)/8);
    if (pos+2>limit) return 65535;
    unsigned entry=half(mem+pos);
    unsigned bpp=(control&BG_256_COLOURS)?8:4;
    unsigned tile=((control>>2)&15)*16384+(s?0:((word(io)>>24)&7)*65536)+(entry&1023)*8*bpp;
    if (tile+8*bpp>limit) return 65535;
    unsigned ink=texel(mem+tile,entry&1024?7-x%8:x%8,entry&2048?7-y%8:y%8,bpp);
    if (!ink) return 65535;
    const u8 *palette=host_palette+s*1024;
    if (bpp==4) ink+=(entry>>12)*16;
    else if (word(io)&(1u<<30)) {
        int slot=layer<2 && (control&0x2000)?layer+2:layer;
        palette=ext_slot(s,slot);
        ink+=(entry>>12)*256;
    }
    return half(palette+2*ink)&0x7fff;
}
