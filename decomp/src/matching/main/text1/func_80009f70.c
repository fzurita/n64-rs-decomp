/* @rodata_f32 0x3f800000=D_80000550 0x447a0000=D_80000554 0x3a83126f=D_80000568,D_8000056c */
/* @rodata_f64 0x41f0000000000000=D_80000520,D_80000528,D_80000530,D_80000538,D_80000540,D_80000548,D_80000558,D_80000560,D_80000570,D_80000578 */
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
    s32 frameCur;
    s32 framePrev;
    u32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} TimingInfo;

typedef struct {
    u8 pad00[0x58];
    s32 frameCount;
    u8 pad5C[0x34];
    u8 f90;
    u8 f91;
} HalCtx;

typedef struct {
    u32 lastTime;
    f32 count;
    f32 sumA;
    f32 sumB;
    u32 f10;
} HalTimer;

typedef struct {
    u8 pad00[0x16];
    u8 f16;
    u8 f17;
} AudioState;

typedef struct {
    u32 clockRate;
} ClockBox;

extern f32 func_80002dd0(void);
extern void func_80016720(void);
extern void func_80016748(void);
extern void func_800168dc(u32 *, u32 *, u32 *);
extern u64 osGetTime(void);

extern ClockBox D_800300a4;
extern HalCtx D_8010c430;
extern HalTimer D_8010c4e8;
extern u32 D_8010c4fc;
extern AudioState D_8011aa98;
extern u32 D_8011aad8;

s32 func_80009f70(TimingInfo *out) {
    u32 tA;
    u32 tB;
    u32 now;
    f32 f20;

    func_80016720();
    now = osGetTime();
    if ((s32)D_8010c4e8.lastTime == -1) {
        out->f24 = 0.0f;
        out->framePrev = 0;
        out->frameCur = 0;
    } else {
        out->framePrev = D_8010c430.frameCount - 1;
        out->frameCur = D_8010c430.frameCount;
        out->f24 = (f32)(now - D_8010c4e8.lastTime) / (f32)D_800300a4.clockRate;
    }

    func_800168dc(&out->f08, &tA, &tB);
    D_8010c4e8.sumA += (out->f0C = (f32)tA / (f32)D_800300a4.clockRate);
    D_8010c4e8.sumB += (out->f10 = (f32)tB / (f32)D_800300a4.clockRate);
    D_8010c4e8.count += 1.0f;
    out->f14 = D_8010c4e8.sumA / D_8010c4e8.count;
    out->f18 = D_8010c4e8.sumB / D_8010c4e8.count;
    out->f1C = func_80002dd0() / 1000.0f;
    D_8010c4e8.lastTime = now;

    if (D_8010c430.f91 != 0 && D_8010c430.f90 != 0) {
        if ((s32)D_8010c4e8.f10 == -1) {
            f20 = 0.0f;
        } else {
            f32 dt = (f32)(D_8011aad8 - D_8010c4e8.f10) / (f32)D_800300a4.clockRate;
            if ((D_8011aa98.f17 - D_8011aa98.f16) >= 2) {
                dt += (func_80002dd0() * 0.001f) * (f32)(D_8011aa98.f17 - D_8011aa98.f16);
            } else {
                dt += func_80002dd0() * 0.001f;
            }
            f20 = dt;
        }
    } else {
        f20 = (f32)D_8010c4fc / (f32)D_800300a4.clockRate;
    }

    out->f20 = f20;
    func_80016748();
    return 1;
}
