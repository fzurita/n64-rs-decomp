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
    s16 f00;
    u8 pad02[0xE];
} SubA5;

typedef struct {
    s16 f00;
    s16 f02;
    u8 pad04[0xC];
    SubA5 *f10;
    u8 pad14[4];
    u8 f18;
    u8 pad19[3];
    s32 f1C;
} ObjA5;

extern void *func_800020c0(s32, s32);
extern s32 func_80007ff0(void *, s32, s32);
extern u8 ovl1_D_800bdb90;

ObjA5 *ovl1_func_800a5428(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    ObjA5 *obj;
    SubA5 *sub;

    obj = func_800020c0(0x38, 0);
    func_80007ff0(obj, 0, 0x38);
    sub = func_800020c0(0x10, 0);
    obj->f10 = sub;
    func_80007ff0(sub, 0, 0x10);
    obj->f10->f00 = arg0;
    obj->f1C = arg3;
    obj->f00 = arg1;
    obj->f02 = arg2;
    obj->f18 = ovl1_D_800bdb90++;
    return obj;
}
