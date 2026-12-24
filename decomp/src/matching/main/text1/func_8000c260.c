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
    u32 flags;
    u16 off;
} PrimHdr;

typedef struct {
    u16 vtx;
    u16 stamp;
} VtxCacheEntry;

extern VtxCacheEntry D_80104e30[32];
extern u8 D_80104eb0[0x1000];
extern u16 D_80105eb0;

s32 func_8000c260(PrimHdr *prim, u8 *mask, u8 cachePos) {
    unsigned int _hti0;
    u8 nVerts = (prim->flags & 8) ? 4 : 3;
    u8 *indices = (u8 *)prim + (prim->off & 0xFC);
    u8 slots[4];
    u8 *sp_arr = slots;
    u8 misses = 0;
    s16 m;
    u8 i;
    u8 j;

    for (i = 0; i < nVerts; i++) {
        s32 v = *(u16 *)((u8 *)indices + (i << 1));
        u8 s = D_80104eb0[v];
        if (D_80104e30[s].stamp == D_80105eb0 && D_80104e30[s].vtx == v) {
            sp_arr[i] = s;
        } else {
            sp_arr[i] = 0xFF;
            misses++;
        }
    }

    _hti0 = misses;
    m = _hti0;
    if (misses == 0) {
        return 0;
    }

    if (cachePos + misses > 32) {
        D_80105eb0++;
        if (D_80105eb0 == 0) {
            D_80105eb0 = 1;
        }
        for (j = 0; j < nVerts; j++) {
            D_80104eb0[*(u16 *)((u8 *)indices + (j << 1))] = j;
            D_80104e30[j].vtx = *(u16 *)((u8 *)indices + (j << 1));
            D_80104e30[j].stamp = D_80105eb0;
        }
        *mask = 0xF;
        return nVerts;
    } else {
        u32 bit;
        *mask = 0;
        for (j = 0, bit = 1; j < nVerts; j++) {
            if (slots[j] == 0xFF) {
                D_80104eb0[*(u16 *)((u8 *)indices + (j << 1))] = cachePos;
                D_80104e30[cachePos].vtx = *(u16 *)((u8 *)indices + (j << 1));
                D_80104e30[cachePos++].stamp = D_80105eb0;
                *mask |= bit;
            }
            bit <<= 1;
        }
        return m;
    }
}
