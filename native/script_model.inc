/* The immutable archive must outlive the model. Check all seven source
 * spans and all nested pointers before the original loader allocates. */
static int span(size_t bytes,int offset,int count,unsigned stride) {
    return offset>=0 && !(offset&3) && (size_t)offset<=bytes && count>=0 &&
        (size_t)count<=(bytes-offset)/stride;
}
void *duel_model_open(const void *data,size_t bytes) {
    if (!data || ((uintptr_t)data&3) || bytes<sizeof(Source) || bytes>0x100000 ||
        memcmp(data,"YIMD",4)) return NULL;
    const char *p=data;
    const Source *s=data;
    if(!span(bytes,s->f24,s->f20,88) || !span(bytes,s->f2c,s->f28,8) ||
       !span(bytes,s->f34,s->f30,104) || !span(bytes,s->f3c,s->f38,4) ||
       !span(bytes,s->f44,s->f40,4) || !span(bytes,s->f4c,s->f48,32) ||
       !span(bytes,s->f54,s->f50,8)) return NULL;
    for(int i=0;i<s->f28;i++) if((unsigned)((const int *)(p+s->f2c))[i*2]>=bytes) return NULL;
    for(int i=0;i<s->f48;i++) {
        const Src_0200b250 *r=(const Src_0200b250 *)(p+s->f4c)+i;
        if((unsigned)r->w8>=bytes || (unsigned)r->w10>=bytes ||
           (unsigned)r->wc>bytes-r->w8 ||
           ((signed char)r->a==5 && (unsigned)r->w14>bytes-r->w10)) return NULL;
    }
    for(int i=0;i<s->f50;i++) {
        const int *entry=(const int *)(p+s->f54)+2*i;
        if((unsigned)entry[0]>=bytes || (unsigned)entry[1]>bytes-entry[0]) return NULL;
    }
    return Object3d_CreateModel((Source *)data);
}
void duel_model_close(void *model) {
    if(model) { Object3d_FreeModelArrays(model); Memory_FreeBlock(model); }
}
int duel_model_check(const void *data,size_t bytes) {
    const Source *s=data;
    const char *p=data;
    Result *d=duel_model_open(data,bytes);
    if(!d) return 0;
    int ok=d->f20==s->f38 && d->f24==s->f48 && d->f28==s->f50 &&
        d->f2c==s->f58 && d->f30==s->f5c &&
        !memcmp(d->f00,p+s->f24,s->f20*88) && !memcmp(d->f08,p+s->f34,s->f30*104) &&
        !memcmp(d->f0c,p+s->f3c,s->f38*4);
    for(int i=0;i<s->f28;i++) {
        const int *r=(const int *)(p+s->f2c)+2*i;
        E8 *e=(E8 *)d->f04+i;
        ok &= e->v==p+r[0] && e->hi==r[1];
    }
    for(int i=0;i<s->f40;i++)
        ok &= ((unsigned char *)d->f14)[i]==(unsigned char)((const unsigned *)(p+s->f44))[i];
    for(int i=0;i<s->f48;i++) {
        const Src_0200b250 *r=(const Src_0200b250 *)(p+s->f4c)+i;
        Dst_0200b250 *e=(Dst_0200b250 *)d->f18+i;
        ok &= e->w8==p+r->w8 && e->w10==p+r->w10 && e->w18==-1 && e->w1c==r->w18;
    }
    for(int i=0;i<s->f50;i++) {
        const int *r=(const int *)(p+s->f54)+2*i;
        DestEntry_0200b2f4 *e=(DestEntry_0200b2f4 *)d->f1c+i;
        ok &= e->f0==p+r[0] && e->f4==r[1] && e->f8==-1;
    }
    duel_model_close(d);
    return ok;
}
