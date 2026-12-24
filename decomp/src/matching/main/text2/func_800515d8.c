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
    f32 m[3][4];
} Mtx3x4;

typedef struct {
    u8 pad0[0xC];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} OutObj;

extern void func_80018128(Mtx3x4 *);
extern void func_80017f78(Mtx3x4 *, f32);
extern void func_80018014(Mtx3x4 *, f32);

void func_800515d8(OutObj *arg0, s32 arg1, f32 arg2, f32 arg3) {
    Mtx3x4 mat;

    func_80018128(&mat);
    func_80017f78(&mat, arg2);
    func_80018014(&mat, arg3);
    arg0->unkC = mat.m[0][2];
    arg0->unk10 = mat.m[1][1];
    arg0->unk14 = mat.m[2][0];
    arg0->unk18 = mat.m[0][1];
    arg0->unk1C = mat.m[1][0];
    arg0->unk20 = mat.m[1][3];
}
