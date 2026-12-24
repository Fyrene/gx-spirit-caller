/* Small private archive for the isolated SDK file calls. Names and lengths
 * come from the verified EUR dump. Every load owns a separate allocation. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static char names[6][48];
static unsigned hashes[6];
static unsigned lengths[6], live;
static long offsets[6];
char *gOv011_HitMapPaths[6];
int open_hits(void) {
    FILE *f = fopen("build/hit.bin","rb");
    if (!f) return 0;
    int ok = 1;
    for (int i=0;i<6;i++) {
        if (fread(names[i],1,48,f)!=48 || names[i][47] ||
            fread(&lengths[i],4,1,f)!=1 || lengths[i]>65536 || lengths[i]<32 ||
            (offsets[i]=ftell(f))<0 || fseek(f,lengths[i],SEEK_CUR) || fread(&hashes[i],4,1,f)!=1) {
            ok=0;
            break;
        }
        gOv011_HitMapPaths[i]=names[i];
    }
    fclose(f);
    return ok;
}
void *File_Load(const char *path, int align, int flags) {
    if (align!=4 || flags || !path) abort();
    for (int i=0;i<6;i++) if (!strcmp(names[i],path)) {
        void *p = malloc(lengths[i]);
        FILE *f = fopen("build/hit.bin","rb");
        if (!p || !f || fseek(f,offsets[i],SEEK_SET) ||
            fread(p,1,lengths[i],f)!=lengths[i]) abort();
        fclose(f);
        live++;
        return p;
    }
    abort();
}
void Task_InvokeLocked(void *p) {
    if (!live || !p) abort();
    free(p);
    live--;
}
unsigned live_hits(void) { return live; }
unsigned hit_hash(int area) { return hashes[area]; }
void *Task_PostLocked(int size, int align, int flags) {
    if (size<=0 || align!=4 || flags) abort();
    void *p=malloc(size);
    if (!p) abort();
    live++;
    return p;
}
void Fill32(int value, void *dst, unsigned size) {
    if (size%4) abort();
    for (unsigned i=0;i<size;i+=4) memcpy((char *)dst+i,&value,4);
}
void MI_Copy48B(void *src, void *dst) { memmove(dst,src,48); }
char gOv011_PathYoubiNcer[48], gOv011_PathYoubiNanr[48];
char gOv011_PathYoubiNcgr[48], gOv011_PathYoubiNclr[48];
struct { int m[16]; } gOv000_HermiteMatrix;
int read_routes(void *points, void *routes, void *sections) {
    FILE *f=fopen("build/routes.bin","rb");
    if (!f) return 0;
    int ok=fread(points,20,1,f) && fread(routes,125,1,f) && fread(sections,144,1,f)
        && fread(gOv011_PathYoubiNcer,48,1,f) && fread(gOv011_PathYoubiNanr,48,1,f)
        && fread(gOv011_PathYoubiNcgr,48,1,f) && fread(gOv011_PathYoubiNclr,48,1,f)
        && fread(&gOv000_HermiteMatrix,64,1,f) && fgetc(f)==EOF;
    fclose(f);
    return ok;
}
int read_people(void *dst, int size) {
    FILE *f=fopen("build/people.nanr","rb");
    if (!f) return 0;
    int n=(int)fread(dst,1,size,f);
    fclose(f);
    return n;
}
