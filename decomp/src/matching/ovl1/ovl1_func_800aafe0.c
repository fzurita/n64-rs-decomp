/* @rodata_f32 0x4f000000=ovl1_D_800972ac 0x42700000=ovl1_D_800972b0 */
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
    f32 time;
    u16 f04;
    u8 pad6;
    u8 f07;
    u8 pad8;
    u8 f09;
    u8 padA;
    u8 f0B;
} MedalReq;

typedef struct {
    u32 time;
    u16 f04;
    u8 f06;
    u8 f07;
    u8 f08;
} MedalCheck;

extern u8 ovl1_func_800ab220(MedalCheck *, void *);
extern MedalCheck ovl1_D_800bfe80;
extern MedalReq *ovl1_D_800bfe8c;

u8 ovl1_func_800aafe0(u8 arg0, u8 *arg1) {
    s32 i;

    if (arg0 == 16) {
        return arg1[0xE];
    }
    for (i = 3; i > 0; i--) {
        MedalReq *req = &ovl1_D_800bfe8c[arg0 * 3 + (u8)i - 1];
        ovl1_D_800bfe80.time = (u32)(req->time * 60.0f);
        ovl1_D_800bfe80.f04 = req->f04;
        ovl1_D_800bfe80.f06 = req->f07;
        ovl1_D_800bfe80.f07 = req->f09;
        ovl1_D_800bfe80.f08 = req->f0B;
        if (ovl1_func_800ab220(&ovl1_D_800bfe80, arg1) == 0x1F) {
            return i;
        }
    }
    return i;
}
