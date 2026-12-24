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
} GfxCmd;

typedef struct {
    GfxCmd *dl;
    u32 f4;
    u8 count;
} VtxBatch;

typedef struct {
    u32 *buf;
    u8 count;
} PatchList;

extern GfxCmd *func_80008338(void);
extern u32 func_80008418(void);
extern u32 *func_80008634(void);
extern u16 D_80105eb0;
extern GfxCmd *D_80107fc4;
extern VtxBatch D_8010c038;
extern PatchList D_8010ec88;

static __inline__ GfxCmd *start_batch(GfxCmd *dl, s32 arg1) {
    if (dl >= D_80107fc4) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = func_80008338();
    }
    if (arg1 & 0x40000000) {
        if (D_8010ec88.count >= 0x40) {
            D_8010ec88.buf = func_80008634();
            D_8010ec88.count = 0;
        }
        D_8010ec88.buf[D_8010ec88.count++] = (u32)dl & 0xFFFFFF;
    }
    D_8010c038.dl = dl;
    dl++;
    D_8010c038.count = 0;
    D_8010c038.f4 = func_80008418();
    return dl;
}

GfxCmd *func_800089b4(GfxCmd *arg0, s32 arg1) {
    GfxCmd *dl = D_8010c038.dl;
    u8 n = D_8010c038.count;

    dl->w0 = ((((n << 10) | (((n * 8) + 15) & 0xFFF0) - 1) & 0xFFFF) | 0x04000000);
    D_80105eb0++;
    dl->w1 = D_8010c038.f4;
    if (D_80105eb0 == 0) {
        D_80105eb0 = 1;
    }
    return start_batch(arg0, arg1);
}
