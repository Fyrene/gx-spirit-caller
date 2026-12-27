#include "card_genre.h"
#include "../duel_card_tables.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef GX_DIRECT
#include <nitro/fs.h>
extern int File_Read(void *, void *, int);
#endif

enum { GENRE_ROWS = 1460, GENRE_BYTES = 8 };
static const unsigned char *genre;

int duel_mount_genre(const void *data, size_t size)
{
    genre = data && size == GENRE_ROWS * GENRE_BYTES ? data : NULL;
    return genre != NULL;
}

void Card_ReadGenres(int id, uint32_t out[2])
{
    if (id < 0 || id >= 7040) {
        fprintf(stderr, "CARD_Genre unavailable or invalid id %d\n", id);
        abort();
    }
    unsigned index = Card_GetIndex(id);
    if (index >= GENRE_ROWS) abort();
    if (genre) {
        memcpy(out, genre + index * GENRE_BYTES, GENRE_BYTES);
        return;
    }
#ifdef GX_DIRECT
    /* Outside the duel, main reads one row from NitroFS for the card
     * details panel. No overlay owns a pinned genre table here. */
    _Alignas(8) uint8_t file[0x48];
    FS_InitFile(file);
    if (FS_OpenFile(file, "bin/CARD_Genre.bin")) {
        int ok = FS_SeekFile(file, (int)index * GENRE_BYTES, 0) &&
                 File_Read(file, out, GENRE_BYTES) == GENRE_BYTES;
        if (FS_CloseFile(file) && ok)
            return;
    }
#endif
    fprintf(stderr, "Cannot read CARD_Genre row %u for id %d\n", index, id);
    abort();
}

int Card_HasGenre(int id, int bit)
{
    uint32_t local[2];
    if ((unsigned)bit >= 64) abort();
    Card_ReadGenres(id, local);
    return (local[bit / 32] >> (bit & 31)) & 1;
}
