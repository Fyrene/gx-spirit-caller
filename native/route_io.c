#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#ifndef ISLAND_RUNTIME
#define ROUTE_PATH "build/routes.bin"
#else
#define ROUTE_PATH "routes.bin"
#endif
#ifdef ISLAND_RUNTIME
void Fill32(int value, void *dst, unsigned size) {
    if (size%4) abort();
    for (unsigned i=0;i<size;i+=4) memcpy((char *)dst+i,&value,4);
}
#endif
void MI_Copy48B(void *src, void *dst) { memmove(dst,src,48); }
char gOv011_PathYoubiNcer[48], gOv011_PathYoubiNanr[48];
char gOv011_PathYoubiNcgr[48], gOv011_PathYoubiNclr[48];
struct { int m[16]; } gOv000_HermiteMatrix;
int read_routes(void *points, void *routes, void *sections) {
    FILE *f=fopen(ROUTE_PATH,"rb");
    if (!f) return 0;
    int ok=fread(points,20,1,f) && fread(routes,125,1,f) && fread(sections,144,1,f)
        && fread(gOv011_PathYoubiNcer,48,1,f) && fread(gOv011_PathYoubiNanr,48,1,f)
        && fread(gOv011_PathYoubiNcgr,48,1,f) && fread(gOv011_PathYoubiNclr,48,1,f)
        && fread(&gOv000_HermiteMatrix,64,1,f) && fgetc(f)==EOF;
    fclose(f);
    return ok;
}
#ifndef ISLAND_RUNTIME
int read_people(void *dst, int size) {
    FILE *f=fopen("build/people.nanr","rb");
    if (!f) return 0;
    int n=(int)fread(dst,1,size,f);
    fclose(f);
    return n;
}
#endif
#ifdef ISLAND_RUNTIME
void Copy32(const void *src,void *dst,unsigned bytes) {
    if (bytes%4) abort();
    memmove(dst,src,bytes);
}
#endif
