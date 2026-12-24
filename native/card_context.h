#pragma once
#include <stdint.h>
#include <stddef.h>
struct GameText {
    size_t dialog_count;
    const uint32_t *table_10;
    char *base_14;
    unsigned *offsets;
    char *text;
    unsigned char gap[8];
    uint32_t (*properties)[2];
    uint16_t *ids;
};
extern struct GameText *data_0219a93c;
void card_bind_tables(uint16_t *ids,uint32_t (*properties)[2]);
uint16_t func_0202b0b4(int id);
int card_bind_names(const uint32_t *offsets,size_t length,const char *names,size_t bytes);
const char *func_0202b100(int id);
void card_clear_names(void);
int card_bind_dialog(const uint32_t *index,size_t length,char *text,size_t bytes);
