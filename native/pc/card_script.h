#pragma once
#include "script_lifecycle.h"
enum { OBJECT_BACKGROUND = 4, OBJECT_3D = 3 };
enum { VALUE_FLAGS, VALUE_PICTURE = 2, VALUE_X, VALUE_Y, VALUE_Z,
       VALUE_ALPHA = 11, VALUE_DELAY, VALUE_LOOK };
void ScriptObject_SetValue(void *object, int index, int value);
int Script_SetPath(int index, void *path);
int Script_SetSharedValue(unsigned index, unsigned value);
int Script_GetSharedValue(int index);
typedef PcScriptSlot Script;
