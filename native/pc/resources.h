#pragma once
#include <stddef.h>
void *Task_PostLocked(int size, int alignment, int group);
void Task_InvokeLocked(void *block);
void *duel_file_load(const char *path, int alignment, int group);
void duel_free(void *block);
int duel_live_bytes(unsigned group);
size_t duel_block_length(const void *block);
void *Card_LoadSmallPicture(int id);
