/* Small private archive for the isolated SDK file calls. Names and lengths
 * come from the verified EUR dump. Every load owns a separate allocation. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static char names[11][48];
static unsigned hashes[11];
static unsigned lengths[11], live;
static long offsets[11];
char *gOv011_HitMapPaths[6];
int open_hits(void) {
    FILE *f = fopen("build/hit.bin","rb");
    if (!f) return 0;
    int ok = 1;
    for (int i=0;i<11;i++) {
        if (fread(names[i],1,48,f)!=48 || names[i][47] ||
            fread(&lengths[i],4,1,f)!=1 || lengths[i]>65536 || lengths[i]<32 ||
            (offsets[i]=ftell(f))<0 || fseek(f,lengths[i],SEEK_CUR) || fread(&hashes[i],4,1,f)!=1) {
            ok=0;
            break;
        }
        if (i<6) gOv011_HitMapPaths[i]=names[i];
    }
    fclose(f);
    return ok;
}
void *File_Load(const char *path, int align, int flags) {
    if (align!=4 || flags || !path) abort();
    for (int i=0;i<11;i++) if (!strcmp(names[i],path)) {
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

#include <time.h>
static clock_t search_epoch;
void OS_InitTick(void) {
    search_epoch=clock();
    if (search_epoch==(clock_t)-1) abort();
}
char *walk_path(unsigned area) { return area>=1 && area<=5 ? names[5+area] : NULL; }
int read_areas(void *dst) {
    FILE *f=fopen("build/areas.bin","rb");
    if (!f) return 0;
    int ok=fread(dst,570,1,f)==1 && fgetc(f)==EOF;
    fclose(f);
    return ok;
}
