/* @rodata_f32 0x41b00000=D_800316c0 0x3f333333=D_800316c4 0x3e800000=D_800316c8 0x3f800000=D_800316cc */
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
    u8 pad0[0x50];
    f32 y;
} ShipPos;

typedef struct {
    u8 pad0[0x28];
    f32 unk28;
} FogOut;

extern f32 D_80091f7c;
extern f32 D_80091f84;
extern s32 D_80121740;
extern f32 D_80121824;
extern f32 D_80121828;
extern f32 D_8012182c;
extern f32 D_80121830;
extern f32 D_80127b8c;
extern ShipPos *D_801298ec;

void func_8003c958(FogOut *arg0) {
    f32 y = D_801298ec->y;
    f32 f;

    if (y > D_8012182c || D_8012182c <= D_80121830) {
        D_80091f7c = D_80121824;
    } else if (y < D_80121830) {
        D_80091f7c = D_80121828;
    } else {
        D_80091f7c = D_80121824 + ((D_80121828 - D_80121824) * (y - D_8012182c)) / (D_80121830 - D_8012182c);
    }
    if (D_80121740 == 10) {
        D_80091f7c = 22.0f;
    }
    if (D_80121740 == 2 || D_80121740 == 19) {
        D_80091f84 = 0.0f;
    } else {
        f32 v = D_80127b8c * 0.7f;
        D_80091f84 = v;
        D_80091f84 = (v * v) * D_80091f7c * D_80091f7c;
    }
    f = (D_80091f7c - D_80091f7c * 0.25f) + 1.0f;
    arg0->unk28 = f + f;
}
