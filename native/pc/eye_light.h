#pragma once
#include <math.h>
#include <stdint.h>

typedef struct {
    int direction[3], half_vector[3]; /* signed, 12 fractional bits */
} PcEyeLight;

/* LIGHT_VECTOR uses the direction matrix at command time. Later model
 * transformations must not rotate an already submitted light. */
static inline PcEyeLight pc_eye_light(unsigned word, const int matrix[9]) {
    PcEyeLight light = {0};
    double squared = 0;
    for (int j = 0; j < 3; j++) {
        int64_t sum = 0;
        for (int k = 0; k < 3; k++) {
            int v = (int)(((word >> (10 * k)) & 1023) ^ 512) - 512;
            sum += (int64_t)(v * 8) * matrix[k * 3 + j];
        }
        light.direction[j] = (int)(sum >> 12);
        int h = light.direction[j] - (j == 2 ? 4096 : 0);
        light.half_vector[j] = h;
        squared += (double)h * h;
    }
    /* EUR quantizes the length to six fractional bits before division. */
    int length = (int)(sqrt(squared) / 64);
    for (int j = 0; j < 3; j++)
        light.half_vector[j] = length ? (int)((int64_t)light.half_vector[j] * 64 / length) : 0;
    return light;
}
extern PcEyeLight pc_eye_lights[4];
