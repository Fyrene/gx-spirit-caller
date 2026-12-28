#pragma once
struct Vec {
    int x, y, z;
};
extern void G3i_LookAt_(struct Vec *, struct Vec *, struct Vec *, int, int *);
void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right,
                 int scale, int load, int *out);
void G3i_PerspectiveW_(int a, int b, int aspect, int nearz, int farz, int scale, int load, int *out);
