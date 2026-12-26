#pragma once
#include <stddef.h>
#include <stdint.h>

/* The resource owner keeps the EUR buffer alive until unmount. */
int duel_mount_genre(const void *data, size_t size);
void Card_ReadGenres(int id, uint32_t out[2]);
int Card_HasGenre(int id, int bit);
