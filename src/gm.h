#ifndef GM_H_
#define GM_H_

#include <stdint.h>
#include <stdbool.h>

#define GM_FLOAT_EPSILON 1e-6
#define GM_ARRAY_LEN(xs) (sizeof(xs)/sizeof(*(xs)))
#define GM_MAX(A, B) ((A) > (B) ? (A) : (B))
#define GM_MIN(A, B) ((A) < (B) ? (A) : (B))
#define GM_LERP(A, B, T) ((A) + (T)*((B) - (A)))

typedef union V2i {
    struct { int x, y; };
    int c[2];
} V2i;
#define v2i(X, Y) (V2i){ .x=(X), .y=(Y) }
#define v2i_static(X, Y) { .x=(X), .y=(Y) }
#define v2ii(V) v2i((V), (V))

typedef union V3i {
    struct { int x, y, z; };
    int c[3];
} V3i;
#define v3i(X, Y, Z) (V3i){ .x=(X), .y=(Y), .z=(Z) }
#define v3i_static(X, Y, Z) { .x=(X), .y=(Y), .z=(Z) }
#define v3ii(V) v2i((V), (V), (V))


typedef union V2f {
    struct { float x, y; };
    float c[2];
} V2f;
#define v2f(X, Y) (V2f){ .x=(X), .y=(Y) }
#define v2f_static(X, Y) { .x=(X), .y=(Y) }
#define v2ff(V) v2f((V), (V))

typedef union V3f {
    struct { float x, y, z; };
    float c[3];
} V3f;
#define v3f(X, Y, Z) (V3f){ .x=(X), .y=(Y), .z=(Z) }
#define v3f_static(X, Y, Z) { .x=(X), .y=(Y), .z=(Z) }
#define v3ff(V) v2f((V), (V), (V))

static inline V3f v3f_add(V3f a, V3f b) { return v3f(a.x + b.x, a.y + b.y, a.z + b.z); }
static inline V3f v3f_sub(V3f a, V3f b) { return v3f(a.x - b.x, a.y - b.y, a.z - b.z); }
static inline float v3f_dot(V3f a, V3f b) { return (a.x*b.x + a.y*b.y + a.z*b.z); }
static inline V3f v3f_cross(V3f a, V3f b) {
    return v3f(a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x);
}

// Stolen from https://github.com/tsoding/olive.c
#define GM_SIGN(T, x) ((T)((x) > 0) - (T)((x) < 0))
static bool barycentric(V2i v1, V2i v2, V2i v3, V2i vp, V3i *u)
{
    int det = ((v1.x - v3.x)*(v2.y - v3.y) - (v2.x - v3.x)*(v1.y - v3.y));
    int u1  = ((v2.y - v3.y)*(vp.x - v3.x) + (v3.x - v2.x)*(vp.y - v3.y));
    int u2  = ((v3.y - v1.y)*(vp.x - v3.x) + (v1.x - v3.x)*(vp.y - v3.y));
    int u3 = det - u1 - u2;
    if(u) {
        u->x = u1;
        u->y = u2;
        u->z = u3;
    }
    return (
               (GM_SIGN(int, u1) == GM_SIGN(int, det) || u1 == 0) &&
               (GM_SIGN(int, u2) == GM_SIGN(int, det) || u2 == 0) &&
               (GM_SIGN(int, u3) == GM_SIGN(int, det) || u3 == 0)
           );
}


#endif // GM_H_
