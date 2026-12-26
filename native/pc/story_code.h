#pragma once
#include "game/ov000_story.h"
void pc_load_script_index(void);
void pc_load_story_rewards(void);
void pc_queue_story_code(void *code);
Instruction *pc_take_story_code(void);
int Story_LoadGoToScript(int flags, int sub);
int Story_LoadGoHomeScript(void);
void Story_StartChapterScript(void);
void *Story_LoadDuelistScript(int duelist, int kind);
