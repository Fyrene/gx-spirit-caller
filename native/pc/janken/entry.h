#pragma once
#include "game/scene2d.h"
#include <stddef.h>
int pc_read_duel_request(const unsigned char *bytes, size_t length);
int Duel_RunScene(void);
void Scene_SetFunction(SceneStep step);
SceneStep pc_current_scene(void);
int Ov003_RunJankenScene(void);
