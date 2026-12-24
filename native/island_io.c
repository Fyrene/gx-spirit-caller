#include <stdio.h>
int read_island_points(void *points) {
    FILE *f=fopen("map.bin","rb");
    if(!f) return 0;
    int ok=fread(points,1,20,f)==20;
    fclose(f);
    return ok;
}
void island_report(int area,int x,int y,int sx,int sy,int mask) {
    fprintf(stderr,"island opened area=%d player=%d,%d scroll=%d,%d mask=%d\n",
            area,x,y,sx,sy,mask);
}
