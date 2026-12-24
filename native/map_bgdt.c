/* The two DS wrappers pass file addresses as int. Preserve the full pointer
 * here. The block search and tile address computation compile separately. */
typedef struct Header Header;
typedef struct Block Block;
extern Block *GraphicsFile_FindBlock(Header *, unsigned);
static unsigned char *background(void *file) {
    return (unsigned char *)GraphicsFile_FindBlock(file, 0x42474454u);
}
void *GraphicsFile_GetMap(void *file) {
    unsigned char *p=background(file);
    return p ? p+28 : 0;
}
int GraphicsFile_GetMapEntrySize(void *file) {
    unsigned char *p=background(file);
    return p ? p[10] : 0;
}
