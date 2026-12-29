/* Verify actual bank bytes before releasing the model or its archive. */
extern unsigned char host_vram[],host_tex_palette[];
static int loaded(const Context *o) {
    if(o->active || o->refs) return 0;
    for(int i=0;i<o->model.f24;i++) {
        Query *q=(Query *)o->model.f18+i;
        unsigned a=q->w18;
        if(a>=0x40000 || (unsigned)q->wc>0x40000-a ||
           memcmp(q->w8,host_vram+a,q->wc)) return 0;
        if(q->a==5 && (a>=0x20000 || (unsigned)q->w14>0x20000-a/2 ||
            memcmp(q->w10,host_vram+0x20000+a/2,q->w14))) return 0;
    }
    for(int i=0;i<o->model.f28;i++) {
        Other *p=(Other *)o->model.f1c+i;
        unsigned a=p->f8;
        if(a>=0x10000 || (unsigned)p->f4>0x10000-a ||
           memcmp(p->f0,host_tex_palette+a,p->f4)) return 0;
    }
    return 1;
}
int duel_check_transfers(Result *first,Result *reuse) {
    Context a={.model=*first},b={.model=*reuse};
    State *g=&gTextureVram;
    if(g->countQ || !Object3d_PrepareTextures(&a) || !a.active) return 0;
    int pending=g->countQ;
    if(a.refs!=pending) return 0;
    for(int i=0;i<pending;i++) if(!TextureVram_ProcessUpload()) return 0;
    if(g->countQ || !loaded(&a) || !Object3d_PrepareTextures(&b) || g->countQ || !loaded(&b)) return 0;
    if(!Object3d_ReleaseTextures(&a) || !loaded(&b) || !Object3d_ReleaseTextures(&b)) return 0;
    if(g->other || g->special || g->head!=g->tail) return 0;
    for(int i=0;i<3;i++) if(g->heads[i]) return 0;
    for(int i=0;i<5;i++) for(int j=0;j<64;j++) if(g->pools[i][j].used) return 0;
    return pending;
}
