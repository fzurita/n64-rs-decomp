/* @rodata_f32 0x3f800000=ovl1_D_80097294 */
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

extern void *func_800020c0(s32, s32);
extern s32 func_8005b7dc(f32);

typedef struct {
    f32 f00;
    s32 f04;
    u16 f08[8];
    s16 f18;
    s8 f1A;
    s8 f1B;
    s8 f1C;
    s8 f1D;
    s8 f1E;
    s8 f1F;
    s32 f20;
} Unk800aaed0;

Unk800aaed0 *ovl1_func_800aaed0(u16 *arg0, f32 arg1, s8 arg2) {
    u16 i;
    Unk800aaed0 *obj;

    obj = (Unk800aaed0 *)func_800020c0(0x24, 0);
    obj->f1B = arg2;
    obj->f04 = 0;
    obj->f1A = 0;
    obj->f1C = 0;
    obj->f1D = 0;
    obj->f1E = 0;
    obj->f20 = 0;
    obj->f00 = arg1;
    func_8005b7dc(1.0f);
    for (i = 0; arg0[i] != 0xFFFF; i++) {
        obj->f08[i] = arg0[i];
    }
    obj->f18 = i;
    return obj;
}
