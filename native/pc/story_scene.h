#pragma once
#include <stddef.h>
int pc_read_map_exit(const unsigned char *bytes, size_t length);
int pc_scene_mode(void);
int pc_finish_map_exit(void);
void Scene_Push(void);
int Scene_Pop(void);
