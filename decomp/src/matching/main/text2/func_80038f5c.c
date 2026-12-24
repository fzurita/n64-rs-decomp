/* @rodata_f32 0x3f800000=D_800315b0,D_800315bc 0x41200000=D_800315b4 0x40000000=D_800315b8 0x3f333333=D_800315c0 0x40a00000=D_800315c4 */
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
    Vec3f unk0;
    Vec3f unkC;
    Vec3f unk18;
} InitArg;

typedef struct {
    f32 unk0;
    Vec3f unk4;
    Vec3f unk10;
    f32 unk1C;
    Vec3f unk20;
    Vec3f unk2C;
    f32 unk38;
    s16 unk3C;
    s16 unk3E;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    s32 unk60;
    s32 unk64;
    s32 unk68;
    s8 unk6C;
    s8 unk6D;
    s16 pad6E;
    s16 unk70;
    s16 unk72;
    s16 unk74;
    s16 pad76;
    s32 unk78;
    s16 unk7C;
} CamObj;

extern void func_80013f98(Vec3f *, Vec3f *, Vec3f *);
extern s32 D_801217d8;

void func_80038f5c(CamObj *arg0, InitArg *arg1) {
    s32 tmp;

    if (arg1 != NULL) {
        arg0->unk4 = arg1->unk0;
        arg0->unk20 = arg1->unkC;
        func_80013f98(&arg0->unk2C, &arg1->unkC, &arg1->unk18);
    } else {
        arg0->unk20.x = 0.0f;
        arg0->unk20.y = 0.0f;
        arg0->unk2C.y = 0.0f;
        arg0->unk2C.z = 0.0f;
        arg0->unk20.z = 1.0f;
        arg0->unk2C.x = 1.0f;
    }
    tmp = D_801217d8;
    arg0->unk70 = 0xC;
    arg0->unk3E = 0;
    arg0->unk3C = 0;
    arg0->unk68 = 0;
    arg0->unk6C = 0;
    arg0->unk6D = 0;
    arg0->unk72 = 0;
    arg0->unk74 = 0;
    arg0->unk7C = 1;
    arg0->unk78 = 0;
    arg0->unk10.x = arg0->unk10.y = arg0->unk10.z = 0.0f;
    arg0->unk1C = 0.0f;
    arg0->unk38 = 0.0f;
    arg0->unk40 = 10.0f;
    arg0->unk44 = 0.0f;
    arg0->unk48 = 0.0f;
    arg0->unk4C = 2.0f;
    arg0->unk50 = 0.0f;
    arg0->unk54 = 0.0f;
    arg0->unk58 = 1.0f;
    arg0->unk5C = 0.7f;
    arg0->unk64 = tmp;
    arg0->unk0 = 5.0f;
}
