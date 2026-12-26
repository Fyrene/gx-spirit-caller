#pragma once
#include "game/scene2d.h"

/* Main's local duel scene. Only an existing single-duel handoff may
 * resume here. Earlier setup and the parent scene own their own state. */
SceneStep pc_request_duel_overlay(void);
int pc_commit_duel_result(void);
