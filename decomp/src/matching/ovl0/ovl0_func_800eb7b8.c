/* @rodata_f32 0x42652ee1=ovl0_D_8009a1fc 0x42340000=ovl0_D_8009a200 0x3f000000=ovl0_D_8009a204 */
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
typedef struct { f32 m[3][4]; } Mat34;
extern void func_80013ef4(Mat34 *, void *, Vec3 *);
extern f32 func_80016e8c(f32, f32);
extern void func_8001700c(Mat34 *, Mat34 *);
extern f32 func_800188a4(void *);
extern void func_800188d0(Vec3 *);
extern f32 func_8002b2e0(f32);
extern void *func_8003752c(u16);
extern void func_800513b0(Mat34 *, void *, f32);
void ovl0_func_800eb7b8(u8 *arg0, void *arg1) {
    if (*(u8 *)(arg0 + 0x112) == 1) {
        u8 *sub = arg0 + 8;
        if (*(f32 *)(sub + 0xE8) == 0.0f) {
            Mat34 m1, m2;
            Vec3 v;
            func_800513b0(&m1, func_8003752c(*(u16 *)(arg0 + 0x198)), 1.0f);
            func_8001700c(&m2, &m1);
            func_80013ef4(&m2, arg1, &v);
            if (v.x != 0.0f || v.y != 0.0f) {
                f32 ang, s;
                func_800188d0(&v);
                ang = func_80016e8c(v.x, v.y);
                s = func_8002b2e0(ang + ang) * 45.0f;
                *(f32 *)(sub + 0xE4) = ang * 57.29578f;
                *(f32 *)(sub + 0xE8) = func_800188a4(arg1);
                *(f32 *)(sub + 0xEC) = 0.0f;
                *(f32 *)(sub + 0xF0) = 0.5f;
                *(f32 *)(sub + 0x14) += s;
            }
        }
    }
}
