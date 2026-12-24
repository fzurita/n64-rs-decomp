typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 s;
    f32 c;
} SinCos;

extern f32 __cosf(f32);
extern f32 __sinf(f32);

void ovl0_func_8009b700(f32 *out, f32 rx, f32 ry, f32 rz) {
    SinCos a, b, c;
    f32 radx, rady, radz;
    f32 cxcz, cxsz, sxcz, sxsz;
    f32 m0, m1, m2, m3, m4, m5, m6, m7, m8;
    f32 t0, t6, t1, t7;

    radx = rx * 0.017453292f;
    a.c = __cosf(radx);
    a.s = __sinf(radx);

    rady = ry * 0.017453292f;
    b.c = __cosf(rady);
    b.s = __sinf(rady);

    radz = rz * 0.017453292f;
    c.c = __cosf(radz);
    c.s = __sinf(radz);

    cxcz = a.c * c.c;
    cxsz = a.c * c.s;
    sxcz = a.s * c.c;
    sxsz = a.s * c.s;

    m5 = b.s;
    t0 = sxsz * b.s;
    m3 = -c.s * b.c;
    t6 = cxsz * b.s;
    m2 = -a.s * b.c;
    m8 = a.c * b.c;
    t1 = sxcz * b.s;
    m4 = c.c * b.c;
    t7 = cxcz * b.s;
    m0 = cxcz - t0;
    m6 = sxcz + t6;
    m1 = cxsz + t1;
    m7 = sxsz - t7;

    out[5] = m5;
    out[3] = m3;
    out[2] = m2;
    out[8] = m8;
    out[4] = m4;
    out[0] = m0;
    out[6] = m6;
    out[1] = m1;
    out[7] = m7;
}
