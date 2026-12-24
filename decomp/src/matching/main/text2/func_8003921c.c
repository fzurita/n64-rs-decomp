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

typedef struct { f32 x, y, z; } Vec3_8003921c;
extern s32 func_80035cac(u16, s32, void **);
void func_8003921c(u16 arg0, Vec3_8003921c *arg1) {
    void *sp10 = NULL;
    if (arg0 != 0xFFFF) {
        func_80035cac(arg0, 0x1000, &sp10);
        if (sp10 != NULL) {
            *(Vec3_8003921c *)((s8 *)sp10 + 4) = *arg1;
        }
    }
}
