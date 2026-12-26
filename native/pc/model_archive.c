#include <stdint.h>
#include <string.h>
#include "model_loader.h"
#include "../../src/main/IsValidArchiveBinary.c"
static uint32_t read32(const void *p) {
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}
typedef struct {
    unsigned int magic;
    int size;
} Block;
typedef struct {
    unsigned int magic;
    unsigned short ver, n;
    unsigned int size;
    unsigned short offset, count;
} Header;
typedef struct {
    Header *file;
    Block *fat, *fnt;
    const char *image;
    unsigned bytes;
} Archive;
static int func_0207dd20(Archive *self, const char *name, Header *file, size_t length) {
    Block *fat = 0;
    Block *fnt = 0;
    Block *img = 0;
    const char *image;
    int i;
    Block *block;
    if (!file || ((uintptr_t)file & 3) || !self || !name || strcmp(name, "ARC") ||
        length < sizeof *file || length != file->size || file->offset != 16 || file->count != 3)
        return 0;
    if (IsValidArchiveBinary((hdr_0207de6c_t *)file) == 0)
        return 0;
    block = (Block *)((char *)file + file->offset);
    for (i = 0; i < file->count; i++) {
        size_t pos = (char *)block - (char *)file;
        if (length - pos < sizeof *block || block->size < 8 || (block->size & 3) ||
            (unsigned)block->size > length - pos)
            return 0;
        switch (block->magic) {
        case 0x464e5442:
            fnt = block;
            break;
        case 0x46415442:
            fat = block;
            break;
        case 0x46494d47:
            img = block;
            break;
        }
        block = (Block *)((char *)block + block->size);
    }
    if ((char *)block != (char *)file + length || !fat || !img || !fnt || fat->size < 12 ||
        fnt->size < 16 || read32(fnt + 1) != 8 || read32((const char *)(fnt + 1) + 4) != 0x10000 ||
        read32(fat + 1) != (unsigned)(fat->size - 12) / 8 || (fat->size - 12) % 8)
        return 0;
    self->fnt = fnt;
    self->bytes = img->size - 8;
    self->file = file;
    self->fat = fat;
    image = (const char *)img + 8;
    self->image = (char *)image;
    return 1;
}

/* The effect namespace has a single directory. Never treat an offset
 * in the file name table or file allocation table as a host pointer. */
static const void *member(const Archive *a, const char *name, size_t *length) {
    const unsigned char *p = (const unsigned char *)a->fnt + 16;
    const unsigned char *end = (const unsigned char *)a->fnt + a->fnt->size;
    const unsigned char *fat = (const unsigned char *)a->fat + 12;
    size_t size = strlen(name);
    unsigned count = read32(a->fat + 1);
    for (unsigned i = 0; i < count; i++) {
        if (p >= end)
            return NULL;
        unsigned n = *p++;
        if (!n || n >= 128 || n > (unsigned)(end - p))
            return NULL;
        if (n == size && !memcmp(p, name, n)) {
            uint32_t lo = read32(fat + 8 * i), hi = read32(fat + 8 * i + 4);
            if (lo >= hi || hi > a->bytes)
                return NULL;
            *length = hi - lo;
            return a->image + lo;
        }
        p += n;
    }
    return NULL;
}

const void *duel_arc_member(void *file, size_t size, const char *path, size_t *length) {
    Archive a;
    if (!length || !path || strncmp(path, "ARC:/", 5))
        return NULL;
    *length = 0;
    return func_0207dd20(&a, "ARC", file, size) ? member(&a, path + 5, length) : NULL;
}
