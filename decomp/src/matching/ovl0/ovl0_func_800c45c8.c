/* @rodata_f32 0x3f800000=ovl0_D_800984f0 */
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
    u32 pad[0x18];
    f32 speed;
} AtstVars;

extern s32 D_80128bdc;
extern void func_80047084(s32, f32, f32, void *, f32, f32);

static __inline__ void call_47084_c45c8(f32 d1, f32 z, f32 dt) {
    func_80047084(0, d1, d1, &D_80128bdc, z, dt);
}

void ovl0_func_800c45c8(AtstVars *vars, f32 dt) {
    f32 zoom = 1.0f;

    if (dt > 0.0f) {
        if (vars->speed > 2.296875f) {
            zoom = vars->speed * 0.5f;
        }
    }
    zoom = 1.0f;
    call_47084_c45c8(0.046875f, zoom, dt);
}
