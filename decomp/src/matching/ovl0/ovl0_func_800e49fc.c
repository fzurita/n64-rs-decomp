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
    f32 x;
    f32 y;
    f32 z;
    f32 vx;
    f32 vy;
    f32 vz;
    u8 pad[0x18];
} Obj48_800e49fc;

extern void c_memcpy(void *, void *, s32);
extern s32 ovl0_func_800e3340(s32, void *, s32, s32);

u8 ovl0_func_800e49fc(s32 arg0, void *arg1, f32 arg2, s32 arg3, s32 arg4) {
    Obj48_800e49fc sp10;

    c_memcpy(&sp10, arg1, sizeof(Obj48_800e49fc));
    sp10.x += sp10.vx * arg2;
    sp10.y += sp10.vy * arg2;
    sp10.z += sp10.vz * arg2;
    return ovl0_func_800e3340(arg0, &sp10, arg3, arg4);
}
