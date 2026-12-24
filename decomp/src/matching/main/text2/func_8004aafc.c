/* @rodata_f32 0x3f800000=D_80031d18 */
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
    s32 unk0;
    s32 unk4;
    s8 unk8;
    u8 pad9[3];
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    s32 unk30;
    f32 unk34;
    u8 pad38[0x58 - 0x38];
} Slot58;

typedef struct {
    Slot58 slots[2];
} GroupB0;

extern GroupB0 D_801288d8[1];

void func_8004aafc(void) {
    s32 i, j;

    for (i = 0; i < 1; i++) {
        for (j = 0; j < 2; j++) {
            Slot58 *p = &D_801288d8[i].slots[j];
            p->unk0 = 0;
            p->unk4 = 0;
            p->unk8 = 0;
            p->unkC = 0;
            p->unk10 = 0;
            p->unk14 = 0;
            p->unk18 = 0;
            p->unk1C = 0;
            p->unk20 = 0;
            p->unk2C = 1.0f;
            p->unk28 = 1.0f;
            p->unk24 = 1.0f;
            p->unk30 = 0;
            p->unk34 = 1.0f;
        }
    }
}
