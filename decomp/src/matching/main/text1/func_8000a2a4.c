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
    u8 pad0[0x62];
    u8 f62;
    u8 pad63[2];
    volatile u8 f65;
    volatile u8 f66;
} StructC430;

typedef struct {
    u8 pad0[0x12];
    u8 status[3];
    u8 count;
} StructAA98;

extern void func_80016340(void);
extern void func_80016720(void);
extern void func_80016748(void);
extern void func_80016770(void);
extern void func_800167b8(void);
extern void osRecvMesg(void *, void *, s32);
extern void osYieldThread(void);
extern s32 D_8010c3e0;
extern s32 D_8010c410;
extern StructC430 D_8010c430;
extern StructAA98 D_8011aa98;

void func_8000a2a4(void) {
    u32 i;

    if (D_8010c430.f66 != 0) {
        osRecvMesg(&D_8010c410, NULL, 1);
        D_8010c430.f66 = 0;
        osYieldThread();
    }
    func_800167b8();
    if (D_8010c430.f65 != 0) {
        osRecvMesg(&D_8010c3e0, NULL, 1);
        D_8010c430.f65 = 0;
        osYieldThread();
    }
    D_8010c430.f62 = 0;
    func_80016340();
    do {
        func_80016770();
        func_80016720();
        for (i = 0; i < D_8011aa98.count; i++) {
            u8 st = D_8011aa98.status[i];
            if (st == 3) {
                break;
            }
            if (st == 4) {
                break;
            }
        }
        func_80016748();
    } while (i != D_8011aa98.count);
}
