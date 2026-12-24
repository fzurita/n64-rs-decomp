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

typedef struct { f32 x, y, z; } Vec3_8003915c;
extern s32 func_80035cac(u16, s32, void **);
extern u16 func_80037558(u16, u16);
void func_8003915c(u16 arg0, u16 arg1, Vec3_8003915c *arg2, f32 arg3) {
    void *sp10 = NULL;
    if (arg0 != 0xFFFF && arg1 != 0xFFFF) {
        func_80035cac(arg0, 0x1000, &sp10);
        if (sp10 != NULL) {
            if (*(u16 *)((s8 *)sp10 + 0x140) == 0xFFFF) {
                *(u16 *)((s8 *)sp10 + 0x140) = func_80037558(arg0, arg1);
            }
            if (arg2 != NULL) {
                *(Vec3_8003915c *)((s8 *)sp10 + 0x144) = *arg2;
            }
            *(f32 *)((s8 *)sp10 + 0x15C) = arg3;
        }
    }
}
