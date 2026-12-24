#pragma once
#include <stdint.h>
// One active keyboard per overlay. Keep the two native addresses outside
// the DS state that the game clears on entry.
uint32_t keyboard_bind_name(char *name);
uint32_t keyboard_bind_font(char *font);
char *keyboard_name(uint32_t ref);
char *keyboard_font(uint32_t ref);
extern unsigned char host_io[0x2000];
void keyboard_release(int *state);
int keyboard_resources(int *state);
void *keyboard_obj(unsigned offset);
void keyboard_cell(unsigned ref,int cell,int *position,int slot,int priority);
