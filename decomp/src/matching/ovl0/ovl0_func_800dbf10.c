/* @rodata_f32 0x3f800000=ovl0_D_800999ac,ovl0_D_800999b4,ovl0_D_800999bc,ovl0_D_800999c4 0x3e1374bd=ovl0_D_800999b0 0x3d999999=ovl0_D_800999b8 0x3d75c28f=ovl0_D_800999c0 */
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
    u8 pad0[0x18];
    s32 unk18;
} Model_800dbf10;

typedef struct {
    u8 pad0[0x30];
    Model_800dbf10 *unk30;
    u8 pad34[0x20];
    f32 unk54;
    u8 pad58[0x2C];
    s16 unk84;
    u8 pad86[2];
    s32 unk88[3];
    s32 unk94;
    s32 unk98;
    s32 unk9C;
    f32 unkA0;
    f32 unkA4;
    u8 padA8[0xB];
    u8 unkB3;
} Obj_800dbf10;

extern s32 func_8007a540(s32, s32);
extern s32 func_8007a73c(s32);
extern s32 func_8007a858(s32, s32);
extern s32 func_8007a8e0(s32);
extern s32 func_8007ac98(s32, f32);
extern void ovl0_func_800db694(void *, f32, u8);

void ovl0_func_800dbf10(Obj_800dbf10 *arg0) {
    func_8007a8e0(arg0->unk98);
    func_8007a73c(arg0->unk94);
    switch (arg0->unkB3) {
    case 1:
        arg0->unk84 = 2;
        arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
        arg0->unkA4 = 0.14400001f / arg0->unk54;
        break;
    case 2:
        arg0->unk9C = 0;
        arg0->unk84 = 1;
        arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
        arg0->unkA4 = 0.074999996f / arg0->unk54;
        break;
    case 3:
        arg0->unk84 = 0;
        arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
        arg0->unkA4 = 0.06f / arg0->unk54;
        break;
    default:
        return;
    }
    arg0->unkA0 = 1.0f / (arg0->unkA0 * arg0->unkA4);
    arg0->unk94 = func_8007a540(arg0->unk30->unk18, arg0->unk88[arg0->unk84]);
    arg0->unk98 = func_8007a858(arg0->unk94, 0);
    func_8007ac98(arg0->unk94, arg0->unkA0);
    ovl0_func_800db694(arg0, 10.0f, 1);
    arg0->unkB3 = 0;
}
