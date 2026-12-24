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

typedef struct { s32 w[9]; } SongEntry;
extern void ovl0_func_800decc0(void);
extern s32 ovl0_D_800fdcd0;
extern SongEntry ovl0_D_800fdd30;
extern SongEntry ovl0_D_800fdd90;
extern SongEntry ovl0_D_800fdff0;
extern u8 ovl0_D_800fe014;
s32 ovl0_func_800e1674(void) {
    if (ovl0_D_800fe014 == 0) {
        return 0;
    }
    ovl0_D_800fdd30 = ovl0_D_800fdd90;
    ovl0_D_800fdff0 = ovl0_D_800fdd90;
    ovl0_func_800decc0();
    ovl0_D_800fdd90.w[0] = ovl0_D_800fdcd0;
    return 1;
}
