#pragma once
#include "script-model.h"
unsigned pc_texture_generation(void);
unsigned pc_texture_writes(void);
unsigned pc_texture_reset_id(void);
int TextureVram_Init(unsigned short, unsigned short, unsigned, unsigned, unsigned);
int TextureVram_QueueUpload(void *, Context *, int, int);
int Object3d_PrepareTextures(Context *);
int Object3d_ReleaseTextures(Context *);
int TextureVram_CancelObjectUploads(Context *);
int TextureVram_ProcessUpload(void);
/* Add only actual texture and palette copies, excluding cancellation and reuse. */
int pc_process_upload(unsigned *bytes);
int Object3d_MovePendingTexture(void);
int Object3d_MovePendingPalette(void);
int Object3d_UploadAdjustedPalette(void);
void pc_move_resident_textures(void);
unsigned pc_pending_uploads(void);
