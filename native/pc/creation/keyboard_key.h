#pragma once
#include "game/ov005_local.h"

/* One EUR table, read both by the hit test and by the cursor palette. */
typedef struct {
    u16 colours[4];
    Button key;
    u16 pad12;
} KeyboardKey;
_Static_assert(sizeof(KeyboardKey) == 20, "EUR keyboard key");
extern const KeyboardKey gOv005_KeyboardColours;
