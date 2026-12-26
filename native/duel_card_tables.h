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
extern DuelCardTables *gCardData;
void CardData_SetWork(DuelCardTables *);
void CardData_Load(int);
void CardData_Free(void);
char *Card_GetName(int);
#include "pc/dialog_text.h"
unsigned short Card_GetIndex(int);
void *Card_GetData(int id);
unsigned int Card_GetId(int index);
unsigned short Card_GetSortOrder(int id);
