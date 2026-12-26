#include "camera_ports.h"
#include "game/ov000_core.h"
#include "camera_math.h"
extern void VEC_Normalize(const Vec3 *, Vec3 *);
static void normalize(struct Vec *v) {
    Vec3 t = {v->x, v->y, v->z};
    VEC_Normalize(&t, &t);
    *v = (struct Vec){t.x, t.y, t.z};
}
extern void VEC_CrossProduct(struct Vec *a, struct Vec *b, struct Vec *out);
extern int VEC_DotProduct(struct Vec *a, struct Vec *b);
void G3i_LookAt_(struct Vec *eye, struct Vec *up, struct Vec *target, int load, int *out) {
    struct Vec f, s, u;
    int tx, ty, tz;
    int words[12], *port;
    f.x = eye->x - target->x;
    f.y = eye->y - target->y;
    f.z = eye->z - target->z;
    normalize(&f);
    VEC_CrossProduct(up, &f, &s);
    normalize(&s);
    VEC_CrossProduct(&f, &s, &u);
    if (load) {
        port = words;
        *port++ = s.x;
        *port++ = u.x;
        *port++ = f.x;
        *port++ = s.y;
        *port++ = u.y;
        *port++ = f.y;
        *port++ = s.z;
        *port++ = u.z;
        *port++ = f.z;
    }
    tx = -VEC_DotProduct(eye, &s);
    ty = -VEC_DotProduct(eye, &u);
    tz = -VEC_DotProduct(eye, &f);
    if (load) {
        *port++ = tx;
        *port++ = ty;
        *port++ = tz;
    }
    if (out) {
        out[0] = s.x;
        out[1] = u.x;
        out[2] = f.x;
        out[3] = s.y;
        out[4] = u.y;
        out[5] = f.y;
        out[6] = s.z;
        out[7] = u.z;
        out[8] = f.z;
        out[9] = tx;
        out[10] = ty;
        out[11] = tz;
    }
    if (load)
        camera_load(2, words, port - words);
}
