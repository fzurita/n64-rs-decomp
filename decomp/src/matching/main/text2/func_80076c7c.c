/* @rodata_f32 0x42800000=D_8003494c 0x428020cd=D_80034950 0x3f800000=D_80034954 0x3c8efa35=D_80034958 */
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
    u8 pad_0[0x6C];
    u8 f_0x6C[0x3C];
    f32 f_0xA8;
    f32 f_0xAC;
    f32 f_0xB0;
    s32 f_0xB4;
    u8 pad_B8[0x20];
    f32 f_0xD8[1];
    f32 f_0xDC[1];
    f32 f_0xE0[1];
} UnkA2;

typedef struct {
    u8 pad_0[0x34];
    UnkA2 *f_0x34;
    s32 f_0x38;
    u8 pad_1[0x18];
    f32 f_0x54;
    f32 f_0x58;
    f32 f_0x5C;
    f32 f_0x60;
    f32 f_0x64;
    f32 f_0x68;
    f32 f_0x6C;
    u8 pad_2[0x68];
    s8 f_0xD8;
    s8 f_0xD9;
    u8 pad_3[0x2];
    f32 f_0xDC;
    f32 f_0xE0;
    f32 f_0xE4;
    s32 f_0xE8;
    s32 f_0xEC;
    s32 f_0xF0;
    s32 f_0xF4;
    s8 f_0xF8;
    s8 f_0xF9;
    s16 f_0xFA;
    u8 pad_4[0xB6];
    s16 f_0x1B2;
    u8 pad_5[0x104];
    s32 f_0x2B8;
} UnkS0;

typedef struct {
    u32 f0;
    UnkS0 *inst;
} ObjArg;

extern s32 func_80003b60(void);
extern f32 __cosf(f32);
extern s32 func_800e3b5c(s32, void *, UnkA2 *);
extern void func_800e431c(s32, s32);
extern s32 D_801288b4;

void func_80076c7c(ObjArg *arg0) {
    UnkS0 *s0 = arg0->inst;
    UnkA2 *s1;
    s32 v;

    s1 = s0->f_0x34;
    s0->f_0x1B2 = 0;
    v = func_800e3b5c(s0->f_0x38, s0->f_0x34->f_0x6C, s0->f_0x34);
    s0->f_0xF4 = v;
    s0->f_0xF0 = v;
    s0->f_0xEC = v;
    s0->f_0xE8 = v;
    s0->f_0xF9 = 0;
    s0->f_0xFA = 0;
    s0->f_0xF8 = 1;
    s0->f_0x54 = ((f32)(func_80003b60() & 0x7F) - 64.0f) / 64.064064f;
    s0->f_0x58 = s1->f_0xA8;
    s0->f_0x5C = 0.0f;
    s0->f_0x60 = 0.0f;
    s0->f_0x64 = 1.0f / s1->f_0xB0;
    s0->f_0x68 = s1->f_0xAC;
    s0->f_0xD8 = 0;
    s0->f_0xD9 = 0;
    s0->f_0x6C = 0.0f;
    s0->f_0x2B8 = 0;
    s0->f_0xDC = __cosf(((UnkA2 *)((u32)(D_801288b4 * 4) + (u32)s1))->f_0xDC[0] * 0.017453292f);
    {
        UnkA2 *p = (UnkA2 *)((u32)(D_801288b4 * 4) + (u32)s1);
        s0->f_0xE0 = p->f_0xD8[0];
        s0->f_0xE4 = p->f_0xE0[0];
    }
    func_800e431c(s0->f_0x38, s0->f_0x34->f_0xB4);
}
