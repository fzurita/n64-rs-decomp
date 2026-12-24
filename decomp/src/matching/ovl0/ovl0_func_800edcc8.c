/* @rodata_f32 0x3f800000=ovl0_D_8009a420 */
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
    u8 type;
    u8 unk1;
    u8 pad2[0x22];
    f32 unk24;
    u8 pad28[0x1E8];
    u8 unk210;
    u8 unk211;
    u16 unk212;
    u8 pad214[0x1C];
    u8 unk230[0x44];
    u8 unk274;
    u8 pad275[3];
} Slot_800edcc8;

extern void func_80036498(u16);
extern s32 func_80061370(s32);
extern s32 func_800868bc(void *);
extern u8 ovl0_func_800a6eec(s32);
extern Slot_800edcc8 ovl0_D_800fe620[2];

void ovl0_func_800edcc8(void) {
    u8 i;

    for (i = 0; i < 2; i++) {
        Slot_800edcc8 *slot;
        if (ovl0_D_800fe620[i].type == 3 || ovl0_D_800fe620[i].type == 8) {
            if (ovl0_D_800fe620[i].unk210 != 0) {
                func_80036498(ovl0_D_800fe620[i].unk212);
            }
        }
        slot = &ovl0_D_800fe620[i];
        if (slot->unk274 != 0) {
            func_800868bc(ovl0_D_800fe620[i].unk230);
            slot->unk274 = 0;
        }
        switch (slot->type) {
        case 3:
        case 8:
            slot->unk1 = 0;
            slot->unk210 = 0;
            slot->unk211 = 0;
            break;
        case 1:
        case 2:
        case 4:
        case 5:
            slot->unk1 = 0;
            break;
        }
        if (func_80061370(0) == 0 && ovl0_func_800a6eec(0) == 0) {
            slot->unk24 = 0.0f;
        } else {
            slot->unk24 = 1.0f;
        }
    }
}
