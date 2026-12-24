#include "types.h"

typedef struct {
    u16 type;
    u16 pad_0x02[2];
    u16 id;
    u8 pad_0x08[0x82];
    u16 f_0x8a;
} ActorVars;

extern u16 func_800373bc(void *, ActorVars *, s32, s32);
extern void func_80035cac(u16, s32, f32 *);

extern void func_800615e0(void);
extern void func_8006fa48(void);
extern void func_80073a80(void);
extern void func_8006c620(void);
extern void func_8003eb30(void);

extern u8 D_800ccb04[];
extern u8 D_800ba850[];
extern u8 D_800bc4d8[];
extern u8 D_800bf064[];
extern u8 D_800c17e0[];
extern u8 D_800dc080[];
extern u8 D_800c6ba8[];
extern u8 D_800c5220[];
extern u8 D_800c8348[];
extern u8 D_800d92d0[];
extern u8 D_800cad9c[];
extern u8 D_800ce100[];
extern u8 D_800d022c[];
extern u8 D_800de6e8[];
extern u8 D_800de8d0[];
extern u8 D_800d423c[];
extern u8 D_800d5ac0[];
extern u8 D_800d7bc4[];
extern u8 D_800da984[];
extern u8 D_800dd450[];

u16 func_80059dd4(ActorVars *vars) {
    u16 id;
    f32 dt;

    switch (vars->type) {
        case 0x14:
            id = func_800373bc(func_800615e0, vars, (((3 - vars->f_0x8a) << 6) | 1) & 0xFFC1, 0x28);
            break;
        case 0x0C:
        case 0x12:
        case 0x13:
        case 0x29:
        case 0x43:
            id = func_800373bc(D_800ccb04, vars, 2, 0x55);
            break;
        case 0x0D:
        case 0x1E:
        case 0x28:
        case 0x41:
        case 0x42:
            id = func_800373bc(D_800ba850, vars, 2, 0x50);
            break;
        case 0x0E:
            id = func_800373bc(D_800bc4d8, vars, 4, 0x55);
            break;
        case 0x0F:
            id = func_800373bc(D_800bf064, vars, 2, 0x55);
            break;
        case 0x1F:
            id = func_800373bc(D_800c17e0, vars, 2, 0x55);
            break;
        case 0x47:
            id = func_800373bc(D_800dc080, vars, 2, 0x55);
            break;
        case 0x21:
            id = func_800373bc(D_800c6ba8, vars, 4, 0x55);
            break;
        case 0x24:
        case 0x2C:
        case 0x48:
        case 0x4D:
            id = func_800373bc(D_800c5220, vars, 2, 0x55);
            break;
        case 0x25:
            id = func_800373bc(D_800c8348, vars, 2, 0x55);
            break;
        case 0x3B:
        case 0x3C:
        case 0x3D:
        case 0x50:
            id = func_800373bc(D_800d92d0, vars, 2, 0x55);
            break;
        case 0x27:
            id = func_800373bc(D_800cad9c, vars, 2, 0x5A);
            break;
        case 0x2A:
            id = func_800373bc(D_800ce100, vars, 2, 0x5A);
            break;
        case 0x2B:
        case 0x2D:
        case 0x2E:
            id = func_800373bc(D_800d022c, vars, 2, 0x5A);
            break;
        case 0x10:
            id = func_800373bc(D_800de6e8, vars, 1, 0x64);
            break;
        case 0x19:
            id = func_800373bc(D_800de8d0, vars, 1, 0x64);
            break;
        case 0x2F:
        case 0x30:
        case 0x31:
        case 0x34:
        case 0x35:
            id = func_800373bc(D_800d423c, vars, 2, 0x64);
            break;
        case 0x32:
            id = func_800373bc(func_8006fa48, vars, 4, 0x64);
            break;
        case 0x33:
        case 0x36:
        case 0x44:
        case 0x4B:
        case 0x4F:
            id = func_800373bc(D_800d5ac0, vars, 1, 0x28);
            break;
        case 0x3E:
            id = func_800373bc(D_800d7bc4, vars, 4, 0x55);
            break;
        case 0x40:
            id = func_800373bc(D_800d7bc4, vars, 4, 0x5A);
            break;
        case 0x37:
            id = func_800373bc(func_80073a80, vars, 4, 0x55);
            break;
        case 0x46:
            id = func_800373bc(D_800da984, vars, 2, 0x28);
            break;
        case 0x4A:
            id = func_800373bc(func_8006c620, vars, 4, 0x64);
            break;
        case 0x4C:
            id = func_800373bc(D_800dd450, vars, 1, 0x64);
            break;
        case 0x52:
        default:
            id = func_800373bc(func_8003eb30, vars, 1, 0x28);
            break;
    }

    dt = 1.0f / 30.0f;
    if (id != 0xFFFF) {
        vars->id = id;
        func_80035cac(id, 3, &dt);
    }
    return id;
}
