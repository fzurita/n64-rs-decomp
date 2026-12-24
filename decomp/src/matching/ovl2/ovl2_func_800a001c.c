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
    u16 key;
    u16 val;
} Pair16;

extern Pair16 ovl2_D_800a0794[];

u16 ovl2_func_800a001c(u32 arg0) {
    u16 ret = 0xFFFF;
    u16 i;

    for (i = 0; i < 94; i++) {
        if (ovl2_D_800a0794[i].key == arg0) {
            ret = ovl2_D_800a0794[i].val;
            break;
        }
    }
    return ret;
}
