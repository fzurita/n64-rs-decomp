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
    u8 pad0[2];
    u8 f02;
    u8 pad3[0x11];
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    u8 pad24[8];
} JpegComp;

typedef struct {
    u8 pad0[0x4B];
    u8 f4B;
    u8 f4C;
    u8 pad4D[0x6AB];
    JpegComp comps[3];
    s32 f77C[16];
    u8 f7BC[16];
    u16 f7CC;
    u16 f7CE;
    u16 f7D0;
    u16 f7D2;
    u16 f7D4;
    u8 pad7D6[0x16];
    u16 f7EC;
} JpegDec;

extern void ovl1_func_800a6b58(JpegDec *, u8, s32, s32, s32);
extern s32 ovl1_func_800a720c(JpegDec *, u8, s32);

s32 ovl1_func_800a6960(JpegDec *arg0) {
    u8 i;
    u8 j;
    u8 comp;
    u8 y;
    u8 x;
    u8 blk;
    s32 sy;
    s32 sx;

    for (i = 0; i < arg0->f7CC; i++) {
        for (j = 0; j < arg0->f7CE; j++) {
            ovl1_func_800a720c(arg0, arg0->f7BC[j], arg0->f77C[j]);
        }
        blk = 0;
        for (comp = 0; comp < arg0->f4C; comp++) {
            JpegComp *c = &arg0->comps[comp];
            sy = arg0->f7EC >> (arg0->f4B - c->f02);
            for (y = 0; y < c->f18; y++) {
                sx = i * c->f20;
                for (x = 0; x < c->f14; x++) {
                    ovl1_func_800a6b58(arg0, comp, arg0->f77C[blk + x], sx, sy);
                    sx += 8;
                }
                blk += (u8)c->f14;
                sy += 8;
            }
        }
    }
    arg0->f7D2 += 1;
    arg0->f7EC += arg0->f7D4;
    return arg0->f7D2 >= arg0->f7D0;
}
