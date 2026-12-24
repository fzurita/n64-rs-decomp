/* @rodata_f32 0x42700000=ovl1_D_800972b4 0x4f000000=ovl1_D_800972b8 */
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
    u8 pad06;
    u8 f07;
    u8 pad08;
    u8 f09;
    u8 pad0A;
    u8 f0B;
} MedalReq;

typedef struct {
    u32 time;
    u16 f04;
    u8 f06;
    u8 f07;
    u8 f08;
} MedalCur;

extern MedalCur ovl1_D_800bfe80;
extern MedalReq *ovl1_D_800bfe8c;

void ovl1_func_800ab170(u8 arg0, u8 arg1) {
    MedalReq *req = &ovl1_D_800bfe8c[(arg0 * 3) + arg1 - 1];
    u8 t;
    ovl1_D_800bfe80.time = (u32)(req->time * 60.0f);
    ovl1_D_800bfe80.f04 = req->f04;
    t = req->f07; ovl1_D_800bfe80.f06 = t;
    t = req->f09; ovl1_D_800bfe80.f07 = t;
    t = req->f0B; ovl1_D_800bfe80.f08 = t;
}
