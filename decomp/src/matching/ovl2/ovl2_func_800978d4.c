/* @rodata_f32 0x3f800000=ovl2_D_80096178,ovl2_D_80096194 0x3851b717=ovl2_D_8009617c 0xbf000000=ovl2_D_80096180 0x3f000000=ovl2_D_80096184 0xc0200000=ovl2_D_80096188 0x3fc00000=ovl2_D_8009618c 0xbfc00000=ovl2_D_80096190 */
/* @rodata_f64 0x41f0000000000000=ovl2_D_80096150,ovl2_D_80096158,ovl2_D_80096160,ovl2_D_80096168,ovl2_D_80096170 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

typedef struct {
    f32 val;
    f32 slope;
    f32 time;
} CsKey;

typedef struct {
    u8 pad0[0x44];
    u32 numFrames;
} CsScript;

extern u16 ovl2_D_800a1b02;
extern CsScript *ovl2_D_800a28e4;

static inline u16 Cutscene_FindKeyframe(const CsKey *a, f32 *out, f32 t) {
    u16 i = 0;
    while (a[i].time <= t) {
        i++;
    }
    if (i != 0) {
        i--;
    }
    *out = (t - a[i].time) * a[i].slope + a[i].val;
    return i;
}

void ovl2_func_800978d4(const CsKey *a, f32 *out, f32 t, f32 c, u8 d) {
    u16 idxs[4];
    f32 v[4];
    f32 u[4];
    f32 w[4];
    f32 k[4];
    s32 idx;
    u16 j;
    f32 dt;

    idx = (s32)(t * ((f32)ovl2_D_800a28e4->numFrames / c));
    k[0] = (f32)(idx - 1) / ((f32)ovl2_D_800a28e4->numFrames / c);
    k[1] = (f32)idx / ((f32)ovl2_D_800a28e4->numFrames / c);
    k[2] = (f32)(idx + 1) / ((f32)ovl2_D_800a28e4->numFrames / c);
    k[3] = (f32)(idx + 2) / ((f32)ovl2_D_800a28e4->numFrames / c);
    if (k[0] < 0.0f || k[2] > 1.0f || k[3] > 1.0f || (ovl2_D_800a1b02 != 0 && d == 0)) {
        Cutscene_FindKeyframe(a, out, t);
        return;
    }
    for (j = 0; j < 4; j++) {
        idxs[j] = Cutscene_FindKeyframe(a, &v[j], k[j]);
    }
    dt = k[2] - k[1];
    if (dt < 5.0e-5f) {
        dt = 5.0e-5f;
    }
    u[1] = (t - k[1]) / dt;
    u[2] = u[1] * u[1];
    u[3] = u[2] * u[1];
    w[0] = (u[3] * -0.5f) + u[2] + (u[1] * -0.5f);
    w[1] = (u[3] * 1.5f) + (u[2] * -2.5f) + 1.0f;
    w[2] = (u[3] * -1.5f) + (u[2] + u[2]) + (u[1] * 0.5f);
    w[3] = (u[3] * 0.5f) + (u[2] * -0.5f);
    *out = (w[0] * v[0]) + (w[1] * v[1]) + (w[2] * v[2]) + (w[3] * v[3]);
}
