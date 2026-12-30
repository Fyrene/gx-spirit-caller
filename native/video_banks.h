/* Included once alongside video_transfer.h and the selected MI implementation. */
// Track the bank selections used by the 2D profiles. BG and OBJ pixels
// remain separate allocations. Live reinterpretation of banks is pending.
static unsigned char *control(unsigned bank) {
    return host_io+0x240+bank+(bank>=7);
}
static void banks(unsigned mask,unsigned allowed,unsigned mode,int sequential) {
    if (mask&~allowed) abort();
    unsigned index=0;
    for (unsigned i=0;i<9;i++) if (mask&(1u<<i)) {
        unsigned offset=sequential?index++:0;
        /* F and G have 16 KiB slots. When E is also selected, their
         * offset encoding starts at 2 (64 KiB), not at 1 (16 KiB). */
        if (sequential && (mask&16) && (i==5 || i==6)) ++offset;
        if (offset>=4) abort();
        *control(i)=0x80|mode|(offset<<3);
    }
}
void GX_SetBankForLCDC(int n) { banks(n,511,0,0); }
void GX_SetBankForBG(int n) { banks(n,127,1,1); }
void GX_SetBankForBGExtPltt(int n) {
#ifdef GX_DIRECT
    if (n!=0 && n!=16 && n!=32 && n!=64 && n!=96) abort();
    for (unsigned i=4;i<=6;i++)
        if ((*control(i)&0x87)==0x84 && !(n&(1u<<i)))
            *control(i)=0x80;
    if (n) host_io[3]|=64;
    else host_io[3]&=~64u;
    // G always represents slots 2 and 3 even when F belongs to another owner.
    banks(n&48,48,4,0);
    if (n&64) *control(6)=0x8c;
#else
    banks(n,112,4,1);
#endif
}
void GX_SetBankForOBJ(int n) { banks(n,115,2,1); }
void GX_SetBankForOBJExtPltt(int n) {
#ifdef GX_DIRECT
    if (n && n!=32 && n!=64) abort();
    for (unsigned i=5;i<=6;++i)
        if (*control(i)==0x85 && !(n&(1u<<i)))
            GX_SetBankForLCDC(1u<<i);
    if (n) host_io[3]|=128;
    else host_io[3]&=~128u;
#endif
    banks(n,96,5,0);
}
void GX_SetBankForSubBG(int n) { banks(n&4,4,4,0); banks(n&~4,384,1,0); }
void GX_SetBankForSubBGExtPltt(int n) {
    banks(n,128,2,0);
#ifdef GX_DIRECT
    if (n) host_io[0x1003]|=64;
    else {
        host_io[0x1003]&=~64u;
        if (*control(7)==0x82) GX_SetBankForLCDC(128);
    }
#endif
}
void GX_SetBankForSubOBJ(int n) { banks(n&8,8,4,0); banks(n&~8,256,2,0); }
void GX_SetBankForSubOBJExtPltt(int n) {
    banks(n,256,3,0);
#ifdef GX_DIRECT
    if (n) host_io[0x1003]|=128;
    else {
        host_io[0x1003]&=~128u;
        if (*control(8)==0x83) GX_SetBankForLCDC(256);
    }
#endif
}
void GX_SetBankForTex(int n) {
    banks(n,15,3,1);
    /* DISP3DCNT texture enable and acknowledgement bits. */
    host_io[0x60]=(host_io[0x60]&~1u)|(n!=0);
    host_io[0x61]&=~0x30u;
}
void GX_SetBankForTexPltt(int n) { banks(n,112,3,1); }

#if defined(GX_MAP_QUEUE) || defined(GX_DIRECT)
/* Two contiguous logical texture slots, backed by A+B or A+D.
 * Preserve banks belonging to other engines during the transfer. */
static unsigned tex_mask,tex_pal_mask;
void GX_BeginLoadTex(void) {
    if (tex_mask || *control(0)!=0x83) abort();
    unsigned mask=1;
    for (unsigned bank=1; bank<=3; ++bank) {
        if ((*control(bank)&0x87)!=0x83) continue;
        if (*control(bank)!=0x8b) abort();
        mask|=1u<<bank;
    }
    if (mask!=3 && mask!=9) abort();
    GX_SetBankForLCDC(tex_mask=mask);
}
/* A released allocation leaves its bytes readable until a GX write. */
static unsigned texture_writes;
unsigned pc_texture_writes(void) { return texture_writes; }
void GX_LoadTex(const void *src,unsigned offset,unsigned size) {
    if (!tex_mask) abort();
    MIi_CpuCopyFast(src,range(host_vram,0x40000,offset,size),size);
    if (size) ++texture_writes;
}
void GX_EndLoadTex(void) {
    if (!tex_mask) abort();
    GX_SetBankForTex(tex_mask);
    tex_mask=0;
}
void GX_BeginLoadTexPltt(void) {
    if (tex_pal_mask) abort();
    unsigned mask=0;
    for (unsigned i=4; i<=6; ++i)
        if ((*control(i)&0x87)==0x83) mask|=1u<<i;
    if (!((mask==16 && *control(4)==0x83) ||
          (mask==32 && *control(5)==0x83) ||
          (mask==64 && *control(6)==0x83) ||
          (mask==96 && *control(5)==0x83 && *control(6)==0x8b)))
        abort();
    GX_SetBankForLCDC(tex_pal_mask=mask);
}
void GX_LoadTexPltt(const void *src,unsigned offset,unsigned size) {
    if (!tex_pal_mask) abort();
    unsigned capacity=tex_pal_mask==16 ? sizeof host_tex_palette :
                      tex_pal_mask==96 ? 0x8000 : 0x4000;
    MIi_CpuCopyFast(src,range(host_tex_palette,capacity,offset,size),size);
    if (size) ++texture_writes;
}
void GX_EndLoadTexPltt(void) {
    if (!tex_pal_mask) abort();
    GX_SetBankForTexPltt(tex_pal_mask);
    tex_pal_mask=0;
}
#endif
