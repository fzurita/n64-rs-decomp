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

typedef struct { f32 m[4][3]; } Mat43;
typedef struct {
    u8 pad_0[0x24]; u8 f_0x24[0xc];
    s32 f_0x30; u8 pad_34[4]; s32 f_0x38;
    u8 pad_3c[0x5c]; s32 f_0x98; u8 pad_9c[8]; s16 f_0xa4;
} UnkObj;
typedef struct { u8 pad_0[4]; UnkObj *obj; } UnkArg0;
typedef struct { u8 pad_0[0xc]; f32 f_0xc; u8 pad_10[0x2c]; } Unk93fb4;
typedef struct { u8 pad_0[0x18]; Unk93fb4 items[16]; } Unk93f9c;

extern Unk93f9c D_80093f9c;
extern char D_800344ac[];
extern void func_8004fbc4(s32, char *, s32, Mat43 *, Mat43 *, s32);
extern u8 func_800e49fc(s32, Mat43 *, f32, s32, f32 *);
extern void func_800e4ab8(s32, s32, Mat43 *, Unk93fb4 *, s32, f32, f32);
extern void func_800864bc(s32, UnkObj *, void *, f32, f32, s32, s32, s32, s32);

s32 func_80071040(UnkArg0 *arg0) {
    Mat43 sp28;
    Mat43 sp58;
    Mat43 sp88;
    f32 spB8;
    f32 spBC;
    UnkObj *obj = arg0->obj;
    func_8004fbc4(obj->f_0x30, D_800344ac, 0, &sp28, &sp88, 0);
    func_8004fbc4(obj->f_0x30, D_800344ac, 1, &sp58, &sp88, 1);
    if (func_800e49fc(obj->f_0x38, &sp28, 0.5f, 0, &spB8) == 1 &&
        func_800e49fc(obj->f_0x38, &sp58, 0.5f, 0, &spBC) == 1) {
        func_800e4ab8(obj->f_0x38, 2, &sp28, &D_80093f9c.items[obj->f_0xa4], 0, D_80093f9c.items[obj->f_0xa4].f_0xc, spB8);
        func_800e4ab8(obj->f_0x38, 2, &sp58, &D_80093f9c.items[obj->f_0xa4], 0, D_80093f9c.items[obj->f_0xa4].f_0xc, spBC);
        func_800864bc(0, obj, obj->f_0x24, 12.0f, 0.3f, 0, 21, 110, 60);
        obj->f_0x98 = 0;
    }
    return 0;
}
