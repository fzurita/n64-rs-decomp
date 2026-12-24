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
typedef struct {
    u8 f0;
    u8 f1;
    u8 pad[0x21A];
    Vec3 f21C;
    u8 f228;
} S_fe620;
extern S_fe620 ovl0_D_800fe620;
s32 ovl0_func_800f0a40(Vec3 *arg0) {
    if (ovl0_D_800fe620.f0 == 4 && ovl0_D_800fe620.f1 != 0 && ovl0_D_800fe620.f228 != 0) {
        *arg0 = ovl0_D_800fe620.f21C;
        return 1;
    }
    return 0;
}
