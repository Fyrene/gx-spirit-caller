#pragma once
#include "sound.h"
#include "raster.h"
#include "scanout.h"

int pc_read_handoff(const char *path);
int pc_begin_duel(PcSoundDriver sound);
unsigned pc_duel_stage(void);
int pc_board_loading_tick(void);
int pc_duel_step(unsigned buttons, int touched, int x, int y);
int pc_present_duel(PcSurface *main_screen, PcScreen *sub_screen, size_t *bad_word);
int pc_finish_tick(void);
int pc_finish_transfers(void);
int pc_end_duel(void);
int pc_resume_campaign(void);
int pc_result_ready(void);
int pc_handoff_due(void);
