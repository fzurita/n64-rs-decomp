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

typedef struct HalCtx {
    u8 pad[0x61];
    volatile u8 parity;
} HalCtx;
extern s32 D_80107fb8[2];
extern s32 *D_80107fec;
extern s32 D_8010c048[2];
extern s32 D_8010c058[2];
extern s32 D_8010c090[2];
extern s32 *D_8010c09c;
extern s32 D_8010c0a0[2];
extern s32 *D_8010c0a8;
extern s32 *D_8010c0ac;
extern s32 *D_8010c0b4;
extern s32 *D_8010c3d4;
extern s32 D_8010c3d8[2];
extern HalCtx D_8010c430;
void func_80008020(void) {
    HalCtx *c = &D_8010c430;
    D_80107fec = &D_80107fb8[c->parity];
    D_8010c3d4 = &D_8010c3d8[c->parity];
    D_8010c0b4 = &D_8010c0a0[c->parity];
    D_8010c09c = &D_8010c048[c->parity];
    D_8010c0ac = &D_8010c090[c->parity];
    D_8010c0a8 = &D_8010c058[c->parity];
}
