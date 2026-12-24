#include <stdio.h>
int read_west(void *dst, unsigned size) {
    FILE *f = fopen("build/west.bin", "rb");
    if (!f) return 0;
    int ok = fread(dst, 1, size, f) == size && fgetc(f) == EOF;
    fclose(f);
    return ok;
}
