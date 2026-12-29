/* The effect namespace has a single directory. Never treat an offset
 * in the file name table or file allocation table as a host pointer. */
static const void *member(const Archive *a,const char *name,size_t *length) {
    const unsigned char *p=(const unsigned char *)a->fnt+16;
    const unsigned char *end=(const unsigned char *)a->fnt+a->fnt->size;
    const unsigned char *fat=(const unsigned char *)a->fat+12;
    size_t size=strlen(name);
    unsigned count=read32(a->fat+1);
    for(unsigned i=0;i<count;i++) {
        if(p>=end) return NULL;
        unsigned n=*p++;
        if(!n || n>=128 || n>(unsigned)(end-p)) return NULL;
        if(n==size && !memcmp(p,name,n)) {
            uint32_t lo=read32(fat+8*i),hi=read32(fat+8*i+4);
            if(lo>=hi || hi>a->bytes) return NULL;
            *length=hi-lo;
            return a->image+lo;
        }
        p+=n;
    }
    return NULL;
}

const void *duel_arc_member(void *file,size_t size,const char *path,size_t *length) {
    Archive a;
    if(!length || !path || strncmp(path,"ARC:/",5)) return NULL;
    *length=0;
    return Archive_MountImage(&a,"ARC",file,size)?member(&a,path+5,length):NULL;
}
