#pragma once
#include <stdint.h>
/* Suffixes document EUR fields, not byte offsets on the host. */
typedef struct {
    int language;
    char *names;
    int *name_offsets;
    uint16_t *sort;
    int *dialog_offsets;
    char *dialog;
    int *offsets;
    char *text;
    unsigned reserved[3];
    void *pictures;
    uint32_t (*properties)[2];
    uint16_t *indices;
    void *extra;
} DuelCardTables;
void pc_bind_card_tables(DuelCardTables *work);

typedef struct {
    int *offsets;
    char *names;
    char *descriptions;
} PcPackTables;
