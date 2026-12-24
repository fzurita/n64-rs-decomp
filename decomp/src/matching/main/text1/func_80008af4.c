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
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    Gfx *dl;
    u32 f4;
    u8 count;
} VtxBatch;

typedef struct {
    u16 idx;
    u16 stamp;
} VtxCacheSlot;

extern Gfx *func_800089b4(Gfx *, s32);
extern VtxCacheSlot D_80104e30[32];
extern u8 D_80104eb0[];
extern u16 D_80105eb0;
extern VtxBatch D_8010c038;

Gfx *func_80008af4(Gfx *dl, u32 *outOffs, u8 *outIdx, u8 count, u16 *vtxIds, s32 flags) {
    u8 cached[4];
    u8 miss = 0;
    u8 i;
    u8 *cp = cached;

    for (i = 0; i < count; i++) {
        u16 *vp = &vtxIds[i];
        u32 vid = *vp;
        u8 slot = D_80104eb0[vid];
        if (D_80104e30[slot].stamp == D_80105eb0 && D_80104e30[slot].idx == vid) {
            cp[i] = slot;
        } else {
            cp[i] = 0xFF;
            miss++;
        }
    }

    if (miss != 0) {
        if ((32 - D_8010c038.count) < miss) {
            dl = func_800089b4(dl, flags);
            for (i = 0; i < count; i++) {
                u16 *vp = &vtxIds[i];
                D_80104eb0[*vp] = D_8010c038.count;
                D_80104e30[D_8010c038.count].idx = *vp;
                D_80104e30[D_8010c038.count].stamp = D_80105eb0;
                outOffs[i] = D_8010c038.f4 + D_8010c038.count * 8;
                outIdx[i] = D_8010c038.count;
                D_8010c038.count++;
            }
            return dl;
        } else {
            for (i = 0; i < count; i++) {
                if (cached[i] == 0xFF) {
                    u16 *vp = &vtxIds[i];
                    D_80104eb0[*vp] = D_8010c038.count;
                    D_80104e30[D_8010c038.count].idx = *vp;
                    D_80104e30[D_8010c038.count].stamp = D_80105eb0;
                    outOffs[i] = D_8010c038.f4 + D_8010c038.count * 8;
                    outIdx[i] = D_8010c038.count;
                    D_8010c038.count++;
                } else {
                    outIdx[i] = cached[i];
                    outOffs[i] = D_8010c038.f4 + cached[i] * 8;
                }
            }
            return dl;
        }
    } else {
        for (i = 0; i < count; i++) {
            outIdx[i] = cached[i];
            outOffs[i] = D_8010c038.f4 + cached[i] * 8;
        }
    }
    return dl;
}
