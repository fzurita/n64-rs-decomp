/* @rodata_f32 0x3f800000=ovl0_D_8009a1e8 0x41200000=ovl0_D_8009a1ec */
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
    u8 pad0[0x10];
    u8 unk10[0xC];
    s32 unk1C;
    u8 *unk20;
    f32 unk24;
    s32 unk28;
    f32 *unk2C;
} Path_800eb1fc;

typedef struct {
    s32 unk0;
    u8 *unk4;
    u8 *unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    f32 unk1C;
    s32 unk20;
    Path_800eb1fc *unk24;
    s32 unk28;
    f32 unk2C;
    f32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    s32 unk4C;
    f32 unk50;
    u8 pad54[0xA0];
    s32 unkF4;
    s32 unkF8;
    s8 unkFC;
    s8 padFD;
    s8 unkFE;
    s8 padFF;
    u8 pad100[4];
    s32 unk104;
} Sub_800eb1fc;

typedef struct {
    u8 pad0[8];
    Sub_800eb1fc sub;
    u8 pad110[2];
    s8 unk112;
    u8 pad113[0x85];
    u16 unk198;
} Obj_800eb1fc;

extern void *func_8003752c(u16);
extern void func_8005acf4(void *, void *, void *, void *, f32);

s32 ovl0_func_800eb1fc(Obj_800eb1fc *arg0, Path_800eb1fc *arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, f32 arg6) {
    Sub_800eb1fc *s0 = &arg0->sub;
    f32 f;

    arg0->unk112 = 1;
    s0->unk24 = arg1;
    s0->unk28 = 0;
    s0->unk0 = arg1->unk1C;
    s0->unk4 = arg1->unk20;
    s0->unk8 = arg1->unk20 + arg1->unk1C * 12;
    s0->unk14 = 0;
    s0->unk10 = 0;
    s0->unkC = 0;
    s0->unk34 = 0;
    s0->unk20 = 0;
    s0->unk18 = 0;
    s0->unk1C = 1.0f;
    s0->unk48 = arg2;
    s0->unk50 = arg2;
    s0->unk2C = arg2 / arg1->unk24;
    s0->unk104 = 0;
    s0->unkFC = 0;
    s0->unkFE = 0;
    s0->unk30 = arg3 * s0->unk2C;
    if (s0->unk30 > 1.0f) {
        s0->unk30 = 0.0f;
    }
    if (arg1->unk28 != 0) {
        s0->unk40 = *arg1->unk2C;
    } else {
        s0->unk40 = 10.0f;
    }
    s0->unk3C = 0;
    s0->unk44 = arg6;
    s0->unk38 = 0;
    func_8005acf4(s0, arg1->unk10, func_8003752c(arg0->unk198), &s0->unkC, s0->unk30);
    s0->unkF4 = 0;
    s0->unkF8 = 0;
    return 1;
}
