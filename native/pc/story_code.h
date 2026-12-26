#pragma once
#include "game/ov000_story.h"
void pc_load_script_index(void);
void pc_load_story_rewards(void);
#include "story_pending.h"
int Story_LoadGoToScript(int flags, int sub);
int Story_LoadGoHomeScript(void);
void Story_StartChapterScript(void);
void *Story_LoadDuelistScript(int duelist, int kind);
