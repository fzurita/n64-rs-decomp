/* @rodata_f32 0x3f800000=D_80032320 0x40c00000=D_80032324 0x41a00000=D_80032328 */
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
    f32 x, y, z;
} Vec3f;

typedef struct {
    f32 x, y, z;
    f32 unkC;
    s16 unk10;
    s16 pad12;
    s32 unk14;
    s8 unk18;
    s8 unk19;
    s16 pad1A;
    f32 unk1C;
} SpawnParams;

extern void func_800373bc(void *, void *, s32, s32);
extern void func_80043a9c(void);
extern s32 D_8012a310;

void func_800564c0(Vec3f *arg0, s8 arg1) {
    SpawnParams sp;
    sp.x = arg0->x;
    sp.y = arg0->y - 1.0f;
    sp.z = arg0->z;
    sp.unk18 = arg1;
    sp.unk14 = D_8012a310;
    sp.unk19 = arg1 + 0x10;
    sp.unkC = 6.0f;
    sp.unk10 = 0x300;
    sp.unk1C = 20.0f;
    func_800373bc(&func_80043a9c, &sp, 2, 0xF);
}
