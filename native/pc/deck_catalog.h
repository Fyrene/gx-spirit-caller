#pragma once
#include "duel_setup.h"

int Deck_GetCount(void);
const char *Deck_GetFile(int id);
char *Deck_GetName(int id);
unsigned Deck_GetLevel(int id);
int Deck_GetDuelist(int id);
int Deck_Load(PcDuelDeck *out, const char *path);
int pc_decode_deck(PcDuelDeck *out, const uint8_t *bytes, size_t length);
int pc_load_catalog_deck(int id, PcDuelDeck *out, char name[26]);
