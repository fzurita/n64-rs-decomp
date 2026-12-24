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
    u16 unk0;
    u16 unk2;
    u16 *unk4;
    u16 *unk8;
} EntryC;

typedef struct {
    u8 pad0[0xB8];
    s32 unkB8;
    u8 padBC[0x104];
    s32 unk1C0;
    s32 unk1C4;
} ObjF6D0;

extern void func_80003458(void);
extern void func_800038b8(u8);

extern u16 ovl0_D_800fb2ac[];
extern u16 ovl0_D_800fb2c8[];
extern u16 ovl0_D_800fb2e4[];
extern u16 ovl0_D_800fb300[];
extern u16 ovl0_D_800fd3a0[13][20];
extern u16 ovl0_D_800fd5b0[13][20];
extern EntryC ovl0_D_800fd7c0[13];

void ovl0_func_8009f6d0(ObjF6D0 *arg0) {
    s32 i;
    s32 j;
    f32 f1;
    f32 f2;

    func_80003458();
    func_800038b8(((u8 *)arg0)[0xBB]);
    arg0->unk1C4 = 0;
    arg0->unk1C0 = -1;

    for (i = 0; i < 13; i++) {
        ovl0_D_800fd7c0[i].unk0 = ovl0_D_800fb2ac[arg0->unkB8];
        ovl0_D_800fd7c0[i].unk2 = ovl0_D_800fb2c8[arg0->unkB8];
        ovl0_D_800fd7c0[i].unk4 = ovl0_D_800fd3a0[i];
        ovl0_D_800fd7c0[i].unk8 = ovl0_D_800fd5b0[i];
        f1 = ovl0_D_800fb2e4[i];
        f2 = ovl0_D_800fb300[i];
        for (j = 0; j < ovl0_D_800fb2c8[arg0->unkB8]; j++) {
            ovl0_D_800fd3a0[i][j] = (u16)(u32)f1;
            ovl0_D_800fd5b0[i][j] = (u16)(u32)f2;
            f1 *= 1.1f;
            f2 *= 0.9f;
        }
    }
}
