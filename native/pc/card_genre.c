#include "card_genre.h"
#include "../duel_card_tables.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { GENRE_ROWS = 1460, GENRE_BYTES = 8 };
static const unsigned char *genre;

int duel_mount_genre(const void *data, size_t size)
{
    genre = data && size == GENRE_ROWS * GENRE_BYTES ? data : NULL;
    return genre != NULL;
}

void Card_ReadGenres(int id, uint32_t out[2])
{
    if (!genre || id < 0 || id >= 7040) {
        fprintf(stderr, "CARD_Genre unavailable or invalid id %d\n", id);
        abort();
    }
    unsigned index = Card_GetIndex(id);
    if (index >= GENRE_ROWS) abort();
    memcpy(out, genre + index * GENRE_BYTES, GENRE_BYTES);
}

int Card_HasGenre(int id, int bit)
{
    uint32_t local[2];
    if ((unsigned)bit >= 64) abort();
    Card_ReadGenres(id, local);
    return (local[bit / 32] >> (bit & 31)) & 1;
}
