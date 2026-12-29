// Host file ranges retain the ROM offsets used by 02038ad4. They are not
// mapped to host addresses. A SystemWork handle is the one-based file index.
#include "card.h"
#include "nitro/fs.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct { char name[64]; int start,size; size_t decoded; uint8_t *data,*cache; unsigned epoch, file_id; } Entry;
#ifdef GX_DIRECT
enum { EUR_SIZE = 128*1024*1024, EUR_FOLDERS=47, EUR_FILES=5152, EUR_OVERLAYS=24 };
static const unsigned char *eur_rom;
static Entry entries[EUR_FILES];
#else
static Entry entries[4096];
#endif
static uint32_t count;
static unsigned epoch=1;
// Immutable decoded buffers can remain pinned by x64 sprite references.
// A new overlay still issues the first NitroFS read of each resource.
void card_next_overlay(void) { epoch++; }
#if defined(GX_MAP_QUEUE) || defined(GX_DIRECT)
/* Invalidate the NitroFS request, retaining the pinned host address until
 * the next read has been checked byte for byte by card_reload. */
void card_release_file(void *file) {
    if (!file) return;
    for (unsigned i=0;i<count;i++) if (entries[i].cache==file) {
        entries[i].epoch=0;
        return;
    }
    fprintf(stderr,"Unowned NitroFS release\n");
    abort();
}
#endif
extern const char *const gLanguageSuffixes[8];
#ifdef GX_DIRECT
#include "game/scene2d.h"
#else
extern unsigned char data_02104f4c[];
#endif
static int same_name(const char *a,const char *b) {
    while (*a && *b) {
        unsigned x=(unsigned char)*a++,y=(unsigned char)*b++;
        if (x>='A' && x<='Z') x+='a'-'A';
        if (y>='A' && y<='Z') y+='a'-'A';
        if (x!=y) return 0;
    }
    return *a==*b;
}
static int find(const char *path) {
    if (!path) return -1;
    if (*path=='/') path++;
    char local[64];
    if (strchr(path,'#')) {
#ifdef GX_DIRECT
        unsigned lang=gSave.language;
#else
        unsigned lang=data_02104f4c[4]&7;
#endif
        if (!gLanguageSuffixes[lang] || strlen(path)>=sizeof local) return -1;
        strcpy(local,path);
        *strchr(local,'#')=*gLanguageSuffixes[lang];
        path=local;
    }
    for (unsigned i=0;i<count;i++) if (same_name(entries[i].name,path)) return (int)i;
    return -1;
}
/* File_OpenForLanguage (02006b4c) retries with data_020c3e70, "e".
 * Raw FS_OpenFile and explicit language paths do not get this retry. */
static int find_load(const char *path) {
    int index = find(path);
#ifdef GX_DIRECT
    if (index < 0 && path && gSave.language < 6 && strchr(path, '#')) {
        char english[sizeof entries[0].name];
        if (*path == '/') ++path;
        if (strlen(path) >= sizeof english) return -1;
        strcpy(english, path);
        *strchr(english, '#') = 'e';
        index = find(english);
    }
#endif
    return index;
}
int story_file_exists(const char *path) { return find(path)>=0; }
// SDAT single-instrument requests. Only model the read, not playback.
static unsigned effects[256];
void card_effect(unsigned id) {
    if (id>=256 || !effects[id]) return;
    card_open_cost(effects[id]);
    for (unsigned pos=0;pos<effects[id];pos+=512) card_sector_cost();
}
static int read_effect_sizes(void) {
    FILE *snd=fopen("sfx.bin","rb");
    if (!snd) return 0;
    unsigned n;
    int valid=fread(&n,4,1,snd)==1 && n && n<=256 &&
        fread(effects,4,n,snd)==n && fgetc(snd)==EOF;
    fclose(snd);
    if (!valid) return 0;
    for (unsigned i=0;i<n;i++) if (effects[i]>0x100000) return 0;
    return 1;
}
static int validate_game_text(void);
int card_open(void) {
    if (!read_effect_sizes()) return 0;
#if defined(GX_MAP_QUEUE) || defined(GX_DIRECT)
    FILE *f=fopen("story-card.bin","rb");
#else
    FILE *f=fopen("card.bin","rb");
#endif
    if (!f) return 0;
    char tag[4];
    int ok=fread(tag,4,1,f)==1 && !memcmp(tag,"NFS2",4) &&
        fread(&count,4,1,f)==1 && count>0 && count<=sizeof entries/sizeof *entries;
    size_t total=0;
    for (unsigned i=0;ok && i<count;i++) {
        Entry *e=entries+i;
        e->file_id=i;
        ok=fread(e->name,64,1,f)==1 && !e->name[63] && fread(&e->start,4,1,f)==1 &&
           fread(&e->size,4,1,f)==1 && e->size>0 &&
           (e->size<=0x100000 || (same_name(e->name,"card/CARD_5bg26.bin") &&
             e->size==0x640+1459*0x434 && e->start==34646016)) &&
           e->start>0 && e->start<=0x8000000-e->size && (total+=e->size)<=0x2000000 &&
           (e->data=malloc(e->size)) && fread(e->data,1,e->size,f)==(unsigned)e->size;
    }
    ok=ok && fgetc(f)==EOF;
    fclose(f);
    // The original 0202c0c0 scratch buffer has a fixed size.
    if (!ok || !validate_game_text()) return 0;
    card_init_read_services();
    return 1;
}
static int validate_game_text(void) {
    int idx=find("bin/GAME_Indx_F.bin"),txt=find("bin/GAME_Text_F.bin");
    if (idx<0 || txt<0 || entries[idx].size!=9640) return 0;
    const unsigned *off=(const unsigned *)entries[idx].data;
    for (int i=0;i<2409;i++) {
        unsigned a=off[i],b=off[i+1];
        if (b<a || b>(unsigned)entries[txt].size || b-a>1024 ||
            (b>a && !memchr(entries[txt].data+a,0,b-a))) return 0;
    }
    return 1;
}
/* Shared SDK handle prefix. Keep the opaque byte buffers used by callers
 * valid at any alignment. No host address is stored in this layout. */
typedef struct {
    uint32_t links[2], archive, flags, command, result, sync[2];
    uint32_t handle;
    int start, end, position;
} FilePrefix;
_Static_assert(offsetof(FilePrefix,start)==0x24 && sizeof(FilePrefix)==0x30,
               "File_Read requires position at 0x2c");
#ifdef GX_DIRECT
int card_file_position(const void *file) {
    int pos;
    memcpy(&pos,(const char *)file+offsetof(FilePrefix,position),sizeof pos);
    return pos;
}
#endif
static void file_flags(void *file, unsigned set) {
    unsigned flags;
    unsigned char *p=(unsigned char *)file+offsetof(FilePrefix,flags);
    memcpy(&flags,p,sizeof flags);
    flags=(flags & ~0x30u) | set;
    memcpy(p,&flags,sizeof flags);
}
void FS_InitFile(void *file) {
    unsigned char *bytes=file;
    const FilePrefix empty={.command=14};
    memcpy(bytes,&empty,offsetof(FilePrefix,result));
    memset(bytes+offsetof(FilePrefix,sync),0,sizeof empty.sync);
    /* Keep an empty range for callers that seek after a failed open. */
    memset(bytes+offsetof(FilePrefix,start),0,3*sizeof(int));
}
#ifdef GX_DIRECT
/* FSi_FindPath and command 4. The solo mount has one archive, rom,
 * rooted at directory zero. Every EUR directory contains a file. */
static int rom_file(const char *path) {
    if (!path) return -1;
    if (strcspn(path,":/\\")==3 && path[3]==':') {
        char archive[4]={path[0],path[1],path[2],0};
        if (!same_name(archive,"rom")) return -1;
        path+=4;
    }
    if (*path=='/' || *path=='\\') path++;
    char name[sizeof entries[0].name];
    size_t used=0;
    while (*path) {
        size_t n=strcspn(path,"/\\");
        if (!n) return -1;
        int last=!path[n];
        if (n==1 && *path=='.') {
            if (last) return -1;
        } else if (n==2 && !memcmp(path,"..",2)) {
            if (last) return -1;
            if (used) {
                /* Do not let a missing directory disappear through '..'. */
                unsigned i;
                for (i=0;i<count;i++) {
                    if (strlen(entries[i].name)<used) continue;
                    char prefix[sizeof name];
                    memcpy(prefix,entries[i].name,used);
                    prefix[used]=0;
                    if (same_name(name,prefix)) break;
                }
                if (i==count) return -1;
                used--;
                while (used && name[used-1]!='/') used--;
                name[used]=0;
            }
        } else {
            if (n>=sizeof name-used) return -1;
            memcpy(name+used,path,n);
            used+=n;
            name[used]=0;
            if (last) {
                for (unsigned i=0;i<count;i++)
                    if (same_name(entries[i].name,name)) return (int)i;
                return -1;
            }
            if (used+1>=sizeof name) return -1;
            name[used++]='/';
            name[used]=0;
        }
        path+=n+1;
    }
    return -1;
}

/* The mounted table replaces commands 6 and 7. Preserve the 32-bit
 * handle and command scratch words, never a native archive pointer. */
static int open_rom_file(void *file,const Entry *e) {
    enum { ROM_HANDLE=1 };
    unsigned char *p=file;
    FilePrefix h;
    memcpy(&h,p,sizeof h);
    h.links[0]=h.links[1]=0;
    h.archive=ROM_HANDLE;
    h.command=6;
    h.flags&=~0x4fu;
    uint32_t args[3]={ROM_HANDLE,e->file_id,0};
    if (e->file_id>=EUR_FILES+EUR_OVERLAYS || e->size<=0 ||
        !card_has_span(e->start,0,e->size)) {
        h.result=1;
        memcpy(p,&h,sizeof h);
        memcpy(p+sizeof h,args,2*sizeof *args);
        return 0;
    }
    h.result=0;
    h.flags=(h.flags & ~0x20u)|0x10;
    h.handle=e->file_id;
    h.start=h.position=e->start;
    h.end=e->start+e->size;
    args[0]=h.start;args[1]=h.end;args[2]=h.handle;
    memcpy(p,&h,sizeof h);
    memcpy(p+sizeof h,args,sizeof args);
    return 1;
}
#endif

int FS_OpenFile(void *file,const void *name) {
#ifdef GX_DIRECT
    int i=rom_file(name);
    if (i<0 || !open_rom_file(file,&entries[i])) return 0;
#else
    int i=find(name);
    if (i<0) return 0;
    file_flags(file,0x10);
    int range[]={entries[i].start,entries[i].start+entries[i].size,entries[i].start};
    memcpy((char *)file+offsetof(FilePrefix,start),range,sizeof range);
#endif
    if (getenv("GX_READ_TRACE"))
        fprintf(stderr,"read-open %u %d %s\n",epoch,entries[i].size,entries[i].name);
    card_open_cost(entries[i].size);
    return 1;
}
int card_open_localized(void *file,const char *path) {
#ifdef GX_DIRECT
    if (!path || strlen(path)>=32 || gSave.language>=6) return 0;
    return LocalizedFile_Open(file,path);
#else
    return FS_OpenFile(file,path);
#endif
}
int FS_CloseFile(void *file) {
    unsigned char *bytes=file;
    const uint32_t idle=14;
    memset(bytes+offsetof(FilePrefix,archive),0,sizeof idle);
    memcpy(bytes+offsetof(FilePrefix,command),&idle,sizeof idle);
    file_flags(file,0);
    return 1;
}
int FS_SeekFile(void *file,int offset,int origin) {
    int range[3];
    memcpy(range,(char *)file+offsetof(FilePrefix,start),sizeof range);
    if ((unsigned)origin>2) return 0;
    int64_t pos=(int64_t)range[origin==1?2:origin==2?1:0]+offset;
    if (pos<range[0]) pos=range[0];
    if (pos>range[1]) pos=range[1];
    range[2]=(int)pos;
    memcpy((char *)file+offsetof(FilePrefix,start),range,sizeof range);
    return 1;
}
/* 02090b54 initializes the two free words to ffffffff and ffff0000.
 * Reads share the foreground thread and can yield while holding an ID.
 * The card image itself is immutable, so no DMA cache flush is needed. */
static uint32_t free_ids[2]={UINT32_MAX,0xffff0000u};
static int take_card_id(void) {
    for (unsigned bank=0;bank<2;bank++) {
        if (!free_ids[bank]) continue;
        unsigned bit=0;
        while (!(free_ids[bank] & (0x80000000u>>bit))) bit++;
        free_ids[bank]&=~(0x80000000u>>bit);
        return 0x40+32*bank+bit;
    }
    return -3;
}
static void release_card_id(unsigned id) {
    unsigned index=id-0x40;
    free_ids[index/32]|=0x80000000u>>(index%32);
}

/* Prepared packs can store adjacent ROM spans in separate allocations.
 * Check the whole interval before copying so gaps leave the buffer intact. */
static int packed_span(int64_t at,int len,unsigned char *dst) {
    while (len>0) {
        unsigned i;
        for (i=0;i<count;i++) {
            const Entry *e=&entries[i];
            int64_t delta=at-e->start;
            if (delta<0 || delta>=e->size) continue;
            int n=e->size-(int)delta;
            if (n>len) n=len;
            if (dst) {
                memcpy(dst,e->data+delta,n);
                dst+=n;
            }
            at+=n;
            len-=n;
            break;
        }
        if (i==count) return 0;
    }
    return 1;
}

int card_has_span(int position,int offset,int len) {
    int64_t at=(int64_t)position+offset;
    if (len<0 || at<0 || at+len>0x8000000) return 0;
#ifdef GX_DIRECT
    if (eur_rom) return 1;
#endif
    return packed_span(at,len,NULL);
}

int File_ReadRomLocked(int *pos,int offset,void *buf,int len) {
    if (!pos || (!buf && len) || !card_has_span(*pos,offset,len)) return 0;
    int64_t at=(int64_t)*pos+offset;
    int id=take_card_id();
    if (id<0) return 0;
    card_sector_cost();
    if (len) {
#ifdef GX_DIRECT
        if (eur_rom) memcpy(buf,eur_rom+at,len);
        else
#endif
        packed_span(at,len,buf);
    }
    release_card_id(id);
    return 1;
}
#ifdef GX_DIRECT
#define func_02038ad4 File_Read
#endif
extern int func_02038ad4(void *,void *,int);
void *func_02006c0c(const char *path,int alignment,int flags) {
    (void)flags;
    int i=find_load(path);
    if (i<0 || alignment!=4) return NULL;
    Entry *e=entries+i;
    if (e->cache) {
        if (e->epoch==epoch && getenv("GX_READ_TRACE"))
            fprintf(stderr,"read-hit %u %d %s\n",epoch,e->size,e->name);
        if (e->epoch!=epoch && !card_reload(e->name)) return NULL;
        return e->cache;
    }
    _Alignas(4) char file[0x48];
    FS_InitFile(file);
    if (!FS_OpenFile(file,e->name)) return NULL;
    if (strstr(e->name,".LZ")) {
        uint32_t header;
        if (e->size<4 || func_02038ad4(file,&header,4)!=4 || (header&255)!=16 ||
            !FS_SeekFile(file,0,0)) return NULL;
    }
    uint8_t *data=malloc(e->size);
    int ok=data && func_02038ad4(file,data,e->size)==e->size;
    FS_CloseFile(file);
    if (!ok) { free(data); return NULL; }
    e->decoded=e->size;
    if (strstr(e->name,".LZ")) {
        extern int host_lz8(const uint8_t *,size_t,uint8_t *,size_t);
        if (e->size<4) { free(data); return NULL; }
        size_t size=data[1]+256u*data[2]+65536u*data[3];
        uint8_t *dst=size && size<=0x100000?malloc(size):NULL;
        ok=dst && host_lz8(data,e->size,dst,size);
        free(data);
        if (!ok) { free(dst); return NULL; }
        data=dst;
        card_expand_cost(size);
        e->decoded=size;
    }
    e->epoch=epoch;
    return e->cache=data;
}
// A new request after a group release still reads and decodes the file.
// Retain addresses of immutable resources shared by other animation banks.
int card_reload(const char *path) {
    int i=find_load(path);
    if (i<0) return 0;
    Entry *e=entries+i;
    if (!e->cache) return func_02006c0c(path,4,0)!=NULL;
    void *saved=e->cache;
    size_t n=e->decoded;
    e->cache=NULL;
    void *fresh=func_02006c0c(path,4,0);
    int ok=fresh && n==e->decoded && !memcmp(fresh,saved,n);
    free(fresh);
    e->cache=saved;
    e->decoded=n;
    return ok;
}
size_t card_length(const void *ptr) {
    if (ptr) for (unsigned i=0;i<count;i++) if (entries[i].cache==ptr) return entries[i].decoded;
#if defined(GX_MAP_QUEUE) || defined(GX_DIRECT)
    extern size_t duel_block_length(const void *);
    return duel_block_length(ptr);
#else
    return 0;
#endif
}
unsigned script_file(const char *path,int align,int flags) {
    if (!func_02006c0c(path,align,flags)) return 0;
    fprintf(stderr,"BYSC selected %s\n",path);
    return find_load(path)+1;
}
void *card_handle(unsigned id) { return id && id<=count?entries[id-1].cache:NULL; }
#ifndef GX_DIRECT
void Memory_FreeBlock(void *p) { (void)p; } // cache lifetime is the process
// 021b31f4 clears the pair as a 16-byte pointer array on x64.
_Alignas(16) struct MessageTable data_ov000_021c9d58;
#endif
const char *const gLanguageSuffixes[8]={"JPN","ENG","GER","FRA","ITA","SPA"};
#ifndef GX_DIRECT
const char data_ov000_021c739c[]="BSC/SCR_Indx%s.bin";
char data_ov000_021c73b0[]="BSC/SCR_Text%s.LZ.bin";
const char data_ov000_021c73c8[]="BSC/SCR_Text%s.bin";

// The game text has two access paths. The title seeks to individual strings.
// Map initialization requests the full table using the same file names.
#include "card_context.h"
int gTextReadBuffer[256];
extern void func_0202c070(int);
int card_load_game_text(void) {
    func_0202c070(3);
    return data_0219a93c->offsets && data_0219a93c->text;
}
int card_bind_properties(uint16_t *ids) {
    int n=find("bin/CARD_Prop.bin");
    if (n<0 || entries[n].size!=1460*8) return 0;
    card_bind_tables(ids,(uint32_t (*)[2])entries[n].data);
    return 1;
}
#endif

#ifdef GX_DIRECT
/* Native AYXP mount. Keep the original file offsets for the sector clock.
 * A file's raw span belongs to the one read-only image for the entire
 * process. Decompression and writable copies use the normal file API. */
typedef struct {
    unsigned char *image;
    unsigned fnt, names, fat, ranges;
    unsigned char visited[EUR_FOLDERS], seen[EUR_FILES];
} PcNitroFs;
static unsigned get16(const unsigned char *p){return p[0]|((unsigned)p[1]<<8);}
static unsigned get32(const unsigned char *p){return get16(p)|(get16(p+2)<<16);}
static int mount_directory(PcNitroFs *fs,unsigned id,const char *prefix){
    if (id >= EUR_FOLDERS || fs->visited[id])
        return 0;
    fs->visited[id] = 1;
    const unsigned char *names = fs->image + fs->fnt;
    const unsigned char *dir = names + 8 * id;
    unsigned pos = get32(dir), file = get16(dir + 4);
    size_t length = strlen(prefix);
    while (pos < fs->names) {
        unsigned tag = names[pos++], n = tag & 127;
        if (!tag)
            return 1;
        char path[64];
        if (!n || length + n + 2 > sizeof path || n > fs->names - pos || memchr(names + pos, 0, n) ||
            memchr(names + pos, '/', n))
            return 0;
        memcpy(path, prefix, length);
        memcpy(path + length, names + pos, n);
        pos += n;
        if (tag & 128) {
            if (fs->names - pos < 2)
                return 0;
            unsigned child = get16(names + pos);
            pos += 2;
            path[length + n] = '/';
            path[length + n + 1] = 0;
            if (child < 0xf000 || !mount_directory(fs, child - 0xf000, path))
                return 0;
        } else {
            if (file < EUR_OVERLAYS || file >= EUR_FILES + EUR_OVERLAYS ||
                fs->seen[file - EUR_OVERLAYS])
                return 0;
            fs->seen[file - EUR_OVERLAYS] = 1;
            const unsigned char *range = fs->image + fs->fat + 8 * file++;
            unsigned start = get32(range), end = get32(range + 4);
            if (start >= end || end > EUR_SIZE)
                return 0;
            path[length + n] = 0;
            Entry *e = entries + count++;
            e->file_id=file-1;
            memcpy(e->name, path, length + n + 1);
            e->start = start;
            e->size = end - start;
            e->data = fs->image + start;
        }
    }
    return 0;
}
/* AYXP overlay data access. The decompressed bytes are temporary. Only
 * the requested data interval is returned, never an executable mapping. */
static int unpack_overlay(const unsigned char *src, size_t packed, unsigned char *out, size_t size) {
    if (packed < 8 || packed > size || get32(src + packed - 4) != size - packed)
        return 0;
    unsigned trailer = get32(src + packed - 8);
    size_t header = trailer >> 24, compressed = trailer & 0xffffff;
    if (header < 8 || header > compressed || compressed > packed)
        return 0;
    size_t prefix = packed - compressed, pos = packed - header, dst = size;
    memcpy(out, src, prefix);
    while (pos > prefix) {
        unsigned mask = src[--pos];
        for (unsigned bit = 128; bit && pos > prefix; bit >>= 1) {
            if (mask & bit) {
                if (pos - prefix < 2)
                    return 0;
                pos -= 2;
                unsigned pair = get16(src + pos);
                size_t length = (pair >> 12) + 3, distance = (pair & 4095) + 3;
                if (length > dst - prefix || distance > size - dst)
                    return 0;
                while (length--) {
                    --dst;
                    out[dst] = out[dst + distance];
                }
            } else {
                if (dst == prefix)
                    return 0;
                out[--dst] = src[--pos];
            }
        }
    }
    return dst == prefix;
}

/* Data-only reads for tables linked into the compressed EUR main image.
 * The caller receives a copy. No instruction or function pointer is mapped. */
int card_main_data(unsigned address, void *data, size_t bytes) {
    if (!eur_rom || !data || !bytes)
        return 0;
    unsigned start = get32(eur_rom + 32), base = get32(eur_rom + 40);
    unsigned packed = get32(eur_rom + 44);
    if (packed < 8 || start > EUR_SIZE || packed > EUR_SIZE - start || address < base)
        return 0;
    size_t size = (size_t)packed + get32(eur_rom + start + packed - 4);
    size_t offset = address - base;
    if (size > 4 * 1024 * 1024 || offset > size || bytes > size - offset)
        return 0;
    unsigned char *image = malloc(size);
    int ok = image && unpack_overlay(eur_rom + start, packed, image, size);
    if (ok)
        memcpy(data, image + offset, bytes);
    free(image);
    return ok;
}

int card_overlay_data(unsigned id, unsigned offset, void *data, size_t bytes) {
    if (!eur_rom || id >= EUR_OVERLAYS || !data || !bytes)
        return 0;
    unsigned table = get32(eur_rom + 80);
    if (table > EUR_SIZE - EUR_OVERLAYS * 32 || get32(eur_rom + 84) < (id + 1) * 32)
        return 0;
    const unsigned char *record = eur_rom + table + id * 32;
    unsigned size = get32(record + 8), file = get32(record + 24), flags = get32(record + 28);
    if (get32(record) != id || file >= EUR_OVERLAYS || size > 0x400000 ||
        offset > size || bytes > size - offset)
        return 0;
    const unsigned char *range = eur_rom + get32(eur_rom + 72) + 8 * file;
    unsigned start = get32(range), end = get32(range + 4);
    if (end > EUR_SIZE || end <= start)
        return 0;
    if (!(flags & 0x1000000)) {
        if (size != end - start)
            return 0;
        memcpy(data, eur_rom + start + offset, bytes);
        return 1;
    }
    if ((flags & 0xffffff) != end - start)
        return 0;
    unsigned char *decoded = malloc(size);
    int ok = decoded && unpack_overlay(eur_rom + start, end - start, decoded, size);
    if (ok)
        memcpy(data, decoded + offset, bytes);
    free(decoded);
    return ok;
}
int card_open_eur(const char *path) {
    if (!path || count || !read_effect_sizes())
        return 0;
    FILE *f = fopen(path, "rb");
    if (!f)
        return 0;
    PcNitroFs fs = {0};
    if (fseek(f, 0, SEEK_END) || ftell(f) != EUR_SIZE || fseek(f, 0, SEEK_SET)) {
        fclose(f);
        return 0;
    }
    unsigned char *image = fs.image = malloc(EUR_SIZE);
    int ok = image && fread(image, 1, EUR_SIZE, f) == EUR_SIZE && !memcmp(image + 12, "AYXP", 4);
    fclose(f);
    if (ok) {
        fs.fnt = get32(image + 64);
        fs.names = get32(image + 68);
        fs.fat = get32(image + 72);
        fs.ranges = get32(image + 76);
        ok = fs.names >= 8 * EUR_FOLDERS && fs.names <= EUR_SIZE && fs.fnt <= EUR_SIZE - fs.names &&
             fs.ranges == 8 * (EUR_FILES + EUR_OVERLAYS) && fs.fat <= EUR_SIZE - fs.ranges &&
             get16(image + fs.fnt + 6) == EUR_FOLDERS && mount_directory(&fs, 0, "") &&
             count == EUR_FILES;
        for (int i = 0; ok && i < EUR_FOLDERS; i++)
            ok = fs.visited[i] != 0;
        if (ok)
            ok = validate_game_text();
    }
    if (!ok) {
        memset(entries, 0, sizeof entries);
        count = 0;
        free(image);
    }
    if (ok) {
        eur_rom = image;
        card_init_read_services();
    }
    return ok;
}
#endif
