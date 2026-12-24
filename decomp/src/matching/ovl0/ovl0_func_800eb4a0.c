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
extern void *func_8003752c(u16);
s32 ovl0_func_800eb4a0(void *arg0, s32 arg1, f32 arg2, f32 arg3) {
    f32 temp_f0;
    void *temp_s0;
    void *temp_v0;

    temp_s0 = (unsigned char *)(arg0) + 8;
    (*(s8 *)((s8 *)(arg0) + (0x112))) = 3;
    temp_v0 = func_8003752c((*(u16 *)((s8 *)(arg0) + (0x198))));
    *(Vec3 *)((s8 *)arg0 + 8) = *(Vec3 *)((s8 *)temp_v0 + 0xC);
    (*(f32 *)((s8 *)(temp_s0) + (0x18))) = 0.0f;
    temp_f0 = (*(f32 *)((s8 *)(temp_s0) + (0x18)));
    (*(f32 *)((s8 *)(temp_s0) + (0x10))) = arg3;
    (*(f32 *)((s8 *)(temp_s0) + (0xC))) = arg3;
    (*(f32 *)((s8 *)(temp_s0) + (0x14))) = arg2;
    (*(s32 *)((s8 *)(temp_s0) + (0x30))) = arg1;
    (*(s8 *)((s8 *)(temp_s0) + (0x35))) = 0;
    (*(s8 *)((s8 *)(temp_s0) + (0x34))) = 0;
    (*(f32 *)((s8 *)(temp_s0) + (0x28))) = temp_f0;
    (*(f32 *)((s8 *)(temp_s0) + (0x24))) = temp_f0;
    (*(f32 *)((s8 *)(temp_s0) + (0x20))) = temp_f0;
    (*(f32 *)((s8 *)(temp_s0) + (0x1C))) = temp_f0;
    (*(f32 *)((s8 *)(temp_s0) + (0x2C))) = temp_f0;
    return 1;
}
