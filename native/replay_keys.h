#pragma once
/* The replay's sampler stores three halfwords after 0x52 bytes. The
 * newer Keys declaration adds repeatedFast. Do not expose that field. */
typedef struct {
    char pad00[0x52];
    unsigned short held, pressed, repeated;
} ReplayKeys;
extern ReplayKeys data_02104bac;
_Static_assert(sizeof(ReplayKeys)==0x58 &&
    __builtin_offsetof(Keys,pressed)==__builtin_offsetof(ReplayKeys,pressed) &&
    __builtin_offsetof(Keys,held)==__builtin_offsetof(ReplayKeys,held),"key prefix");
#define gKeys data_02104bac
