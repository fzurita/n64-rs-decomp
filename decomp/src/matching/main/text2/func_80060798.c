#include "types.h"

typedef struct {
    u32 f_0x00;
    u32 f_0x04;
    u32 mat;
    u32 pad_0x0c[2];
    u16 f_0x14;
    u16 pad_0x16;
    u16 f_0x18;
    u16 pad_0x1a;
    u16 f_0x1c;
    u16 pad_0x1e;
    u16 f_0x20;
    u16 pad_0x22;
    u16 pad_0x24;
    u16 pad_0x26;
} Quad28;

typedef struct {
    f32 f_0x00;
    f32 f_0x04;
    f32 f_0x08;
    f32 f_0x0c;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    s16 f_0x1c;
    s16 f_0x1e;
    u32 f_0x20;
    u32 f_0x24;
    u32 f_0x28;
    u32 f_0x2c;
    void *f_0x30;
    u32 f_0x34;
    u8 pad_0x38[0x34];
    u32 f_0x6c;
    u32 f_0x70;
    u32 f_0x74;
    u32 f_0x78;
    u32 f_0x7c;
    u32 f_0x80;
    u32 f_0x84;
    u32 f_0x88;
    void *f_0x8c;
    void *f_0x90;
    u32 f_0x94;
    u8 pad_0x98[0x30];
    u32 f_0xc8;
    u32 f_0xcc;
    void *f_0xd0;
    u32 f_0xd4;
    Quad28 quads[4];
    u8 f_0x178[0x6c];
} Unk60798;

extern void *func_800020c0(s32, s32);
extern void func_80060190(s32);
extern void func_80012900(void *);
extern void c_memcpy(void *, void *, s32);
extern u16 D_8012b0c8[];
extern u8 D_80093bc0[];

Unk60798 *func_80060798(f32 arg0, f32 arg1, s32 arg2) {
    Unk60798 *obj = (Unk60798 *)func_800020c0(0x1e4, 0);
    u16 mat;

    arg2 &= 0xF;
    func_80060190(arg2);
    mat = D_8012b0c8[arg2];

    obj->f_0x20 = obj->f_0x24 = obj->f_0x28 = obj->f_0x2c = 0;
    obj->f_0x30 = &obj->f_0x6c;
    obj->f_0x34 = 0;

    obj->f_0x6c = obj->f_0x70 = 0;
    obj->f_0x74 = 0;
    obj->f_0x78 = 0x02960001;
    obj->f_0x7c = obj->f_0x88 = 0;
    obj->f_0x80 = 9;
    obj->f_0x84 = 0;
    obj->f_0x8c = &obj->f_0xc8;
    obj->f_0x90 = &obj->f_0x178;
    obj->f_0x94 = 0;
    func_80012900(&obj->f_0x6c);

    obj->f_0xc8 = obj->f_0xcc = 0;
    obj->f_0xd0 = &obj->quads[0];
    obj->f_0xd4 = 4;
    c_memcpy(&obj->quads[0], D_80093bc0, 0xA0);

    obj->quads[0].mat = obj->quads[1].mat = obj->quads[2].mat = obj->quads[3].mat = (u32)mat << 16;

    if (mat == D_8012b0c8[5] || mat == D_8012b0c8[12]) {
        obj->quads[0].f_0x1c = obj->quads[0].f_0x20 =
        obj->quads[1].f_0x14 = obj->quads[1].f_0x18 =
        obj->quads[2].f_0x1c = obj->quads[2].f_0x20 =
        obj->quads[3].f_0x14 = obj->quads[3].f_0x18 = 0x800;
        obj->quads[1].f_0x1c = obj->quads[1].f_0x20 =
        obj->quads[3].f_0x1c = obj->quads[3].f_0x20 = 0x1000;
    }

    obj->f_0x08 = arg0;
    obj->f_0x0c = arg1;
    obj->f_0x1c = 0;
    obj->f_0x1e = 0xFF;
    obj->f_0x00 = obj->f_0x04 = 0.0f;
    obj->f_0x14 = 2.0f;
    obj->f_0x18 = 1.0f;
    obj->f_0x10 = 0.5f;
    return obj;
}
