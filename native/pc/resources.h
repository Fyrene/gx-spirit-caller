#pragma once
#include <stddef.h>
void *Memory_AllocForGroup(int size, int alignment, int group);
void Memory_FreeBlock(void *block);
void *duel_file_load(const char *path, int alignment, int group);
void duel_free(void *block);
int duel_live_bytes(unsigned group);
size_t duel_block_length(const void *block);
void *Card_LoadSmallPicture(int id);
void Card_SetMark(int id, int bit, int enabled);
int Card_HasMark(int id, int bit);
int duel_owns_transfer(const void *address,size_t length);
void *duel_try_allocate(int size,int alignment,int group);
void *duel_try_load(const char *path,int alignment,int group);
void duel_retain(void *address);
void duel_release_group(unsigned group);
