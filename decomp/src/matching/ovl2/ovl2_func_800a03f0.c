/* @rodata_f32 0x41f00000=ovl2_D_80096d2c 0x3c800000=ovl2_D_80096d30 0x3d800000=ovl2_D_80096d34 0x3f000000=ovl2_D_80096d38 0xc2c80000=ovl2_D_80096d3c */
typedef unsigned char u8; typedef signed char s8; typedef unsigned short u16; typedef short s16;
typedef unsigned int u32; typedef int s32; typedef float f32;
typedef struct { u8 pad0[0x14]; u32 flags; f32 x; f32 y; f32 fog; f32 scaleX; f32 scaleY; } FontLayer;
typedef struct { u8 pad0[0xC]; FontLayer *layer; } Backdrop;
typedef struct { u8 pad0[0x10]; s32 width; s32 height; } HalView;
extern s32 func_800166d8(s32);
extern void func_80058cc0(s32, FontLayer *, s32);
extern void func_800590cc(s32, FontLayer *, s32);
extern Backdrop *ovl2_func_8009f4f8(s32, s32);
extern s32 D_8002e514;
extern Backdrop *ovl2_D_800a1914;
extern u8 ovl2_D_800a1918;
extern f32 ovl2_D_800a2ec8;
void ovl2_func_800a03f0(s32 arg0, HalView *arg1, f32 arg2) {
    FontLayer *l;
    if (ovl2_D_800a1914 == 0) {
        ovl2_D_800a1918 = 0;
        ovl2_D_800a2ec8 = arg2 * 30.0f;
        ovl2_D_800a1914 = ovl2_func_8009f4f8(0x40, 0x10);
        l = ovl2_D_800a1914->layer;
        l->scaleX = (f32)arg1->width / 64.0f;
        l->scaleY = (f32)arg1->height / 16.0f;
        l->x = -((f32)arg1->width * 0.5f);
        l->y = -((f32)arg1->height * 0.5f);
        l->fog = -100.0f;
        l->flags |= 0x02400003;
        func_80058cc0(arg0, l, 0);
        func_800590cc(arg0, l, 1);
    }
    if (!(D_8002e514 & 0x80)) {
        func_800166d8(8);
    }
}
