#pragma once
#include "input.h"

/* Host coordinates are measured in pixels on the lower screen. */
void pc_sample_controls(uint16_t held, int touched, int x, int y);
void duel_keys_update(unsigned short held);
void Keys_Update(void);
void Keys_SetFastRepeat(int delay, int interval);
void Touch_Init(void);
void Touch_Update(void);
void Touch_GetPoint(int *,int *);
void Touch_GetStartPoint(int *,int *);
void Touch_GetReleasePoint(int *,int *);
unsigned Touch_IsHeld(void);
int Touch_IsHeldRaw(void);
unsigned Touch_IsPressed(void);
unsigned Touch_IsReleased(void);
int Touch_IsPressedTwice(void);
PcKeys pc_read_keys(void);
