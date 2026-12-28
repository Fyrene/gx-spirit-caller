#pragma once
#include <stddef.h>
void FX_InvAsync(unsigned);
void camera_select(int mode);
void camera_load(int mode,const int *values,ptrdiff_t count);
const int *camera_projection(void);
const int *camera_view(void);
void camera_identity(int mode);
const int *camera_texture(void);
int *camera_command_port(void);
unsigned *camera_status_port(void);
const int *camera_vectors(void);

typedef struct { int position[12], direction[9]; } ViewSlot;
void camera_snapshot_slots(ViewSlot out[32]);
/* Matrix state for the native geometry pass. */
void camera_push_projection(void);
void camera_restore_projection(void);
void camera_store_view(unsigned slot);
void camera_restore_view(unsigned slot);
void camera_push_view(void);
void camera_reset_stacks(int reset_projection);
