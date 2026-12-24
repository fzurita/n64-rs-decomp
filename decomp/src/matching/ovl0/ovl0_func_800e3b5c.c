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
    u8 pad0[0x190];
    s32 f190;
    s32 f194;
    u8 pad198[0xF];
    u8 f1A7;
} AiRec;
typedef struct {
    u8 pad0[0x54];
    s32 f54;
} Actor58;
extern s32 D_801288b4;
s32 ovl0_func_800e3b5c(AiRec *arg0, s32 *arg1, void *arg2) {
    Actor58 *a = (Actor58 *)arg2;
    if (arg0->f1A7 == 0) {
        arg0->f190 = (s32)arg1;
        if (((Actor58 *)arg2)->f54 == (s32)0x80000000) {
            ((Actor58 *)arg2)->f54 = arg1[D_801288b4];
        }
        arg0->f194 = a->f54;
    } else {
        arg0->f190 = arg1[D_801288b4];
        arg0->f194 = arg1[D_801288b4];
    }
    return arg1[D_801288b4];
}
