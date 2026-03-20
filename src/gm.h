#ifndef GM_H_
#define GM_H_

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

#define GM_PI 3.14159265358979323846f
#define GM_FLOAT_EPSILON 1e-6
#define GM_ARRAY_LEN(xs) (sizeof(xs)/sizeof(*(xs)))
#define GM_MAX(A, B) ((A) > (B) ? (A) : (B))
#define GM_MIN(A, B) ((A) < (B) ? (A) : (B))
#define GM_LERP(A, B, T) ((A) + (T)*((B) - (A)))
static float gm_radians(float deg) { return GM_PI/180.f * deg; }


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
static inline V2f v2f_sub(V2f a, V2f b) { return v2f(a.x - b.x, a.y - b.y); }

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
static inline V3f v3f_mul_scalar(V3f a, float v) { return v3f(a.x*v, a.y*v, a.z*v); }
static inline V3f v3f_normalize(V3f v)
{
    V3f result = v;
    float length = sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
    if(length > GM_FLOAT_EPSILON) {
        float ilength = 1.0f/length;
        result.x *= ilength;
        result.y *= ilength;
        result.z *= ilength;
    }

    return result;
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

typedef union {
    struct { float x, y, z, w; };
    struct { V3f xyz; float __xyz_pad; };
    float c[4];
} V4f;
#define v4f(X, Y, Z, W) (V4f){ .x=(X), .y=(Y), .z=(Z), .w=(W) }

typedef union M4f {
    float c[16];
} M4f;

M4f m4f_mul(M4f lhs, M4f rhs)
{
    M4f result = { 0 };
    result.c[0] = lhs.c[0]*rhs.c[0] + lhs.c[1]*rhs.c[4] + lhs.c[2]*rhs.c[8] + lhs.c[3]*rhs.c[12];
    result.c[1] = lhs.c[0]*rhs.c[1] + lhs.c[1]*rhs.c[5] + lhs.c[2]*rhs.c[9] + lhs.c[3]*rhs.c[13];
    result.c[2] = lhs.c[0]*rhs.c[2] + lhs.c[1]*rhs.c[6] + lhs.c[2]*rhs.c[10] + lhs.c[3]*rhs.c[14];
    result.c[3] = lhs.c[0]*rhs.c[3] + lhs.c[1]*rhs.c[7] + lhs.c[2]*rhs.c[11] + lhs.c[3]*rhs.c[15];
    result.c[4] = lhs.c[4]*rhs.c[0] + lhs.c[5]*rhs.c[4] + lhs.c[6]*rhs.c[8] + lhs.c[7]*rhs.c[12];
    result.c[5] = lhs.c[4]*rhs.c[1] + lhs.c[5]*rhs.c[5] + lhs.c[6]*rhs.c[9] + lhs.c[7]*rhs.c[13];
    result.c[6] = lhs.c[4]*rhs.c[2] + lhs.c[5]*rhs.c[6] + lhs.c[6]*rhs.c[10] + lhs.c[7]*rhs.c[14];
    result.c[7] = lhs.c[4]*rhs.c[3] + lhs.c[5]*rhs.c[7] + lhs.c[6]*rhs.c[11] + lhs.c[7]*rhs.c[15];
    result.c[8] = lhs.c[8]*rhs.c[0] + lhs.c[9]*rhs.c[4] + lhs.c[10]*rhs.c[8] + lhs.c[11]*rhs.c[12];
    result.c[9] = lhs.c[8]*rhs.c[1] + lhs.c[9]*rhs.c[5] + lhs.c[10]*rhs.c[9] + lhs.c[11]*rhs.c[13];
    result.c[10] = lhs.c[8]*rhs.c[2] + lhs.c[9]*rhs.c[6] + lhs.c[10]*rhs.c[10] + lhs.c[11]*rhs.c[14];
    result.c[11] = lhs.c[8]*rhs.c[3] + lhs.c[9]*rhs.c[7] + lhs.c[10]*rhs.c[11] + lhs.c[11]*rhs.c[15];
    result.c[12] = lhs.c[12]*rhs.c[0] + lhs.c[13]*rhs.c[4] + lhs.c[14]*rhs.c[8] + lhs.c[15]*rhs.c[12];
    result.c[13] = lhs.c[12]*rhs.c[1] + lhs.c[13]*rhs.c[5] + lhs.c[14]*rhs.c[9] + lhs.c[15]*rhs.c[13];
    result.c[14] = lhs.c[12]*rhs.c[2] + lhs.c[13]*rhs.c[6] + lhs.c[14]*rhs.c[10] + lhs.c[15]*rhs.c[14];
    result.c[15] = lhs.c[12]*rhs.c[3] + lhs.c[13]*rhs.c[7] + lhs.c[14]*rhs.c[11] + lhs.c[15]*rhs.c[15];
    return result;
}

M4f m4f_look_at(V3f eye, V3f target, V3f up)
{

    M4f result = { 0 };

    float length = 0.0f;
    float ilength = 0.0f;

    // Vector3Subtract(eye, target)
    V3f vz = v3f(eye.x - target.x, eye.y - target.y, eye.z - target.z);

    // Vector3Normalize(vz)
    V3f v = vz;
    length = sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
    if (length == 0.0f) length = 1.0f;
    ilength = 1.0f/length;
    vz.x *= ilength;
    vz.y *= ilength;
    vz.z *= ilength;

    // Vector3CrossProduct(up, vz)
    V3f vx = v3f(up.y*vz.z - up.z*vz.y, up.z*vz.x - up.x*vz.z, up.x*vz.y - up.y*vz.x);

    // Vector3Normalize(x)
    v = vx;
    length = sqrtf(v.x*v.x + v.y*v.y + v.z*v.z);
    if (length == 0.0f) length = 1.0f;
    ilength = 1.0f/length;
    vx.x *= ilength;
    vx.y *= ilength;
    vx.z *= ilength;

    // Vector3CrossProduct(vz, vx)
    V3f vy = v3f(vz.y*vx.z - vz.z*vx.y, vz.z*vx.x - vz.x*vx.z, vz.x*vx.y - vz.y*vx.x);

    result.c[0] = vx.x;
    result.c[1] = vy.x;
    result.c[2] = vz.x;
    result.c[3] = 0.0f;
    result.c[4] = vx.y;
    result.c[5] = vy.y;
    result.c[6] = vz.y;
    result.c[7] = 0.0f;
    result.c[8] = vx.z;
    result.c[9] = vy.z;
    result.c[10] = vz.z;
    result.c[11] = 0.0f;
    result.c[12] = -(vx.x*eye.x + vx.y*eye.y + vx.z*eye.z);   // Vector3DotProduct(vx, eye)
    result.c[13] = -(vy.x*eye.x + vy.y*eye.y + vy.z*eye.z);   // Vector3DotProduct(vy, eye)
    result.c[14] = -(vz.x*eye.x + vz.y*eye.y + vz.z*eye.z);   // Vector3DotProduct(vz, eye)
    result.c[15] = 1.0f;

    return result;
}

V4f v4f_dot_m4f(V4f v, M4f m)
{
    V4f r;
    r.x = v.x * m.c[0 * 4 + 0] + v.y * m.c[1 * 4 + 0] + v.z * m.c[2 * 4 + 0] + v.w * m.c[3 * 4 + 0];
    r.y = v.x * m.c[0 * 4 + 1] + v.y * m.c[1 * 4 + 1] + v.z * m.c[2 * 4 + 1] + v.w * m.c[3 * 4 + 1];
    r.z = v.x * m.c[0 * 4 + 2] + v.y * m.c[1 * 4 + 2] + v.z * m.c[2 * 4 + 2] + v.w * m.c[3 * 4 + 2];
    r.w = v.x * m.c[0 * 4 + 3] + v.y * m.c[1 * 4 + 3] + v.z * m.c[2 * 4 + 3] + v.w * m.c[3 * 4 + 3];
    return r;
}

#endif // GM_H_
