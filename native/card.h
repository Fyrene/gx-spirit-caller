#pragma once
#include <stddef.h>
int card_open(void);
void card_next_overlay(void);
int card_reload(const char *path);
void *func_02006c0c(const char *path,int alignment,int flags);
size_t card_length(const void *ptr);
int func_02006b10(const char *path);
void *card_handle(unsigned handle);
unsigned script_file(const char *path,int align,int flags);
extern struct MessageTable { unsigned *offsets; char *base; } data_ov000_021c9d58;
extern char *func_ov000_021b32f4(int index);
int card_load_game_text(void);
void card_init_read_services(void);
void card_begin_batch(void);
void card_submit(void);
int card_complete(void);
void card_open_cost(unsigned size);
void card_effect(unsigned id);
void card_sector_cost(void);
int card_has_span(int position,int offset,int len);
void card_expand_cost(unsigned bytes);
void card_finish_frame(void);
int card_frame_stalled(void);
#ifdef GX_DIRECT
int card_open_eur(const char *path);
int card_overlay_data(unsigned id, unsigned offset, void *data, size_t bytes);
int card_main_data(unsigned address, void *data, size_t bytes);
#endif
