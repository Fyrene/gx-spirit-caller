#pragma once
int Ov002_InitDuelGraphics(void);
void Ov002_ApplyDuelTransformsOnVBlank(void);
void pc_vblank(void);
void pc_reset_vblank_clock(void);
void pc_finish_vblank_wait(void);
void Object3d_Init(int count);
void Object3d_Finish(void);
void pc_bind_duel_tables(int language);
void pc_release_duel_tables(void);
int Ov002_StartDuelScene(void);
const char *Puzzle_GetFile(int id);
