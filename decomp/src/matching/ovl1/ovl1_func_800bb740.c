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

extern s32 sprintf(s32, void *, void *, void *);
extern void *func_8004d09c(s32);
extern s32 ovl1_D_80099708;

typedef struct {
    u8 pad[5];
    u8 f05;
    u8 f06;
} Unk80121710;

extern Unk80121710 D_80121710;

void ovl1_func_800bb740(s32 arg0) {
    if (D_80121710.f06 == 2) {
        sprintf(arg0, &ovl1_D_80099708, func_8004d09c(0xC7), func_8004d09c(D_80121710.f05 + 0x93));
    } else {
        sprintf(arg0, &ovl1_D_80099708, func_8004d09c(D_80121710.f05 + 0x93), func_8004d09c(0xC7));
    }
}
