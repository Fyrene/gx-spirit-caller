#pragma once
#include "game/ov018_core.h"
enum { W = 256, H = 192, N = W * H };
int host_open(void);
typedef struct { int pressed, touch, x, y, letter; } Input;
extern u32 pixels[2*N];
int tick(Input input);
void music(int play);
int typing(void);
int game_tick(Input);
int host_wait_transfer(void);
void host_begin_frame(Input);
void host_end_frame(void);
void host_scanout(void);
int title_dispatch(Input);
int dispatched_overlay(void);
void host_controls(Input);
void host_touch(int touch,int x,int y);
int map_load_objects(void);
int map_open(void);
void map_report(void);
int event_open(void);
int event_step(Input input);
int map_advance(Input);
