#pragma once
typedef struct {
    unsigned long long state, multiplier, increment;
} MapRandom;
extern MapRandom gRandom;
