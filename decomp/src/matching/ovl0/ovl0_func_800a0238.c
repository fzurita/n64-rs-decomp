/* @rodata_f32 0x3f19999a=ovl0_D_80096468,ovl0_D_8009646c */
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
    u8 pad0[0x184];
    u16 flags;
    u8 pad186[0x2A0 - 0x186];
} CraftSlot;

typedef struct {
    u8 pad0[4];
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    u8 pad10[0x18];
    f32 vel_x;
    u8 pad2C[0xB8 - 0x2C];
    s32 craft_idx;
    u8 padBC[0x208 - 0xBC];
    u8 unk208[0x44];
    u8 flag24C;
} ObjA0238;

extern s32 func_8005e338(f32, f32, void *);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800fe610;
extern CraftSlot D_80128988[];
extern s32 D_80128c28;

void ovl0_func_800a0238(ObjA0238 *arg0) {
    s32 surf;

    if (arg0->flag24C != 0) {
        return;
    }
    if (ovl0_D_800fe610 != 0) {
        return;
    }
    if ((D_80128988[arg0->craft_idx].flags & 1) == 0) {
        return;
    }
    arg0->flag24C = 1;
    surf = func_8005e338(arg0->pos_x, arg0->pos_z, &D_80128c28);
    switch (surf) {
        case 0:
        default:
            func_800864bc(arg0->unk208, &arg0->pos_x, &arg0->vel_x, 18.0f, 0.6f, 15, 125, 125, 80);
            break;
        case 1:
            func_800864bc(arg0->unk208, &arg0->pos_x, &arg0->vel_x, 18.0f, 0.6f, 15, 126, 125, 80);
            break;
    }
}
