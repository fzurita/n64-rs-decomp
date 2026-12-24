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

typedef struct Slot {
    s32 a[0x40];
    s32 b[0x20];
} Slot;
extern s32 func_8000993c(void);
extern s32 D_80105f90;
extern s32 D_801097f0;
extern s32 D_8010c050;
extern s32 D_8010c098;
extern Slot D_8010f090[4];
extern s32 D_8011a864;
s32 func_800127ac(void) {
    s32 i, j;
    func_8000993c();
    D_8011a864 = 0;
    D_80105f90 = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x40; j++) {
            D_8010f090[i].a[j] = 0;
        }
        for (j = 0; j < 0x20; j++) {
            D_8010f090[i].b[j] = 0;
        }
    }
    D_8010c050 = 0;
    D_8010c098 = 0;
    D_801097f0 = 0;
    return 1;
}
