#pragma once
#include <stddef.h>
enum { PC_MAP_ENTRY_SIZE = 56 + 0xc24 };
int pc_read_map_entry(const unsigned char *, size_t);
int Ov011_RunMapScene(void);
void Ov011_FreeMap(void);
int Ov012_RunRoomScene(void);
int Ov013_RunAcademyScene(void);
int Ov008_RunPackShopScene(void);
void Ov013_FreeAcademy(void);
void Ov012_FreeRoom(void);
int pc_read_map_exit(const unsigned char *bytes, size_t length);
int pc_continue_test(const char *file);
int pc_scene_mode(void);
int pc_finish_map_exit(void);
void Scene_RecordCurrent(void);
void Scene_Push(void);
int Scene_Pop(void);
int Scene_ReturnToPrevious(void);
int Scene_ResumeSaved(void);
int Ov018_RunTitleScene(void);
int Ov014_RunCharaMakeScene(void);
void pc_init_creation(void);
void pc_release_creation(void);
int pc_finish_creation(void);
int pc_start_title(void);
int pc_copy_campaign(const char *source, const char *target);
int pc_finish_title(void);
void pc_release_title(void);
