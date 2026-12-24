/* @rodata_f32 0x3f800000=D_80033c8c,D_80033c90 */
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

typedef struct { f32 x, y, z; } Vec3_80067184;
typedef struct {
    Vec3_80067184 pos;
    Vec3_80067184 right;
    Vec3_80067184 up;
    Vec3_80067184 scale;
} Frame_80067184;
typedef struct {
    Frame_80067184 *frame;
    s32 f4;
    s32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
} Param_80067184;
extern u32 func_80002a48(void);
extern s32 func_80012b88(void);
extern u16 func_800373bc(void *, void *, s32, u8);
extern void func_80051770(Frame_80067184 *);
extern void func_80064770(void);
extern u8 D_80121733;
static inline void spawn_shockwave(s32 type, Frame_80067184 *fr, s32 color, f32 s0, f32 s1, f32 life) {
    Param_80067184 p;
    if (D_80121733 != 0 || (func_80002a48() >= 15000U && func_80012b88() >= 20000)) {
        p.fC = s0;
        p.f10 = s1;
        p.frame = fr;
        p.f4 = color;
        p.f8 = type;
        p.f14 = life;
        func_800373bc(&func_80064770, &p, 1, 15);
    }
}
void func_80067184(s32 arg0, Vec3_80067184 *arg1, Vec3_80067184 *arg2, s32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7) {
    Frame_80067184 frame;
    frame.pos = *arg1;
    if (arg2 != NULL) {
        frame.up = *arg2;
    } else {
        frame.up.x = 0.0f;
        frame.up.z = 0.0f;
        frame.up.y = 1.0f;
    }
    frame.right.x = 1.0f - frame.up.x;
    frame.right.y = 1.0f - frame.up.y;
    frame.right.z = 1.0f - frame.up.z;
    frame.scale.y = arg6;
    frame.scale.x = 1.0f;
    frame.scale.z = 1.0f;
    func_80051770(&frame);
    spawn_shockwave(arg0, &frame, arg3, arg4, arg5, arg7);
}
