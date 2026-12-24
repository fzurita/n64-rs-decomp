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
    u8 pad[0x7C];
    u16 count;
} HalCtx;
typedef struct TexSlot {
    u16 flags;
    u16 idx;
} TexSlot;
extern s32 func_80018a80(u16, u16);
extern s32 func_8001c4cc(void);
extern TexSlot *D_8010c034;
extern HalCtx D_8010c430;
extern u16 D_8011aaf0;
extern u16 D_8011ab04;
s32 func_8001d394(void) {
    s32 i;
    func_80018a80(D_8011aaf0, D_8011ab04);
    func_8001c4cc();
    for (i = 1; i < D_8010c430.count; i++) {
        D_8010c034[i].flags = 0;
    }
    return 1;
}
