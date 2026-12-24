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

typedef struct { s32 w[12]; } Mat34;
typedef struct { u8 pad[0x28]; Mat34 f28; } Obj58;
typedef struct { Obj58 *f0; } Holder_fdc80;
extern Holder_fdc80 *ovl0_D_800fdc80;
void ovl0_func_800b8b30(Mat34 *arg0) {
    *arg0 = ovl0_D_800fdc80->f0->f28;
}
