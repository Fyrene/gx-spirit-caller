#pragma once
#include <stddef.h>
#include <stdint.h>
typedef struct {
    int16_t kind, effect, sounds[3];
    const int16_t *lists[3];
} PcAttackEffect;
extern PcAttackEffect gOv002_AttackAnimations[18];
int pc_load_attacks(const unsigned char *, size_t);
