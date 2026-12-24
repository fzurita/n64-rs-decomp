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

typedef struct { f32 x, y, z; } Vec3;
typedef struct { u8 pad_0[0x198]; u16 f_0x198; u8 pad_1[0xD]; u8 f_0x1A7; } ArgE3;
typedef struct { u8 pad_0[0x10]; Vec3 f_0x10; Vec3 f_0x1C; } ArgE3_1;
extern Vec3 *func_8003752c(u16);
extern void func_80051660(Vec3 *, Vec3 *);
void ovl0_func_800e3ae0(ArgE3 *arg0, ArgE3_1 *arg1) {
    Vec3 sp10;
    Vec3 *temp_v0;
    if (arg0->f_0x1A7 == 0) {
        temp_v0 = func_8003752c(arg0->f_0x198);
        func_80051660(temp_v0, &sp10);
        arg1->f_0x10 = *temp_v0;
        arg1->f_0x1C = sp10;
    }
}
