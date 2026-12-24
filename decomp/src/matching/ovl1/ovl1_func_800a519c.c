/* @rodata_f32 0x3c800000=ovl1_D_80096d60 0x3d800000=ovl1_D_80096d64 0x41f00000=ovl1_D_80096d68 0x3f000000=ovl1_D_80096d6c 0xc2c80000=ovl1_D_80096d70 */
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
    s32 width;
    s32 height;
} HalView;

typedef struct {
    u8 pad0[0x14];
    s32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
} FontLayer;

typedef struct {
    u8 pad0[0xC];
    FontLayer *layer;
} FadeObj;

extern s32 func_800166d8(s32);
extern void func_80058cc0(s32, FontLayer *, s32);
extern void func_800590cc(s32, FontLayer *, s32);
extern s32 D_8002e514;
extern FadeObj *ovl1_D_800bdb9c;
extern u8 ovl1_D_800bdba0;
extern FadeObj *ovl1_D_800bdba4;
extern f32 ovl1_D_800bfa54;

void ovl1_func_800a519c(s32 arg0, HalView *arg1, f32 arg2) {
    if (ovl1_D_800bdb9c == NULL) {
        FontLayer *l = ovl1_D_800bdba4->layer;
        ovl1_D_800bdba0 = 0;
        ovl1_D_800bfa54 = arg2 * 30.0f;
        ovl1_D_800bdb9c = ovl1_D_800bdba4;
        l->scaleX = (f32)arg1->width / 64.0f;
        l->scaleY = (f32)arg1->height / 16.0f;
        l->x = -((f32)arg1->width / 2.0f);
        l->y = -((f32)arg1->height / 2.0f);
        l->fog = -100.0f;
        l->flags |= 0x02400003;
        func_80058cc0(arg0, l, 0);
        func_800590cc(arg0, l, 1);
    }
    if (!(D_8002e514 & 0x80)) {
        func_800166d8(8);
    }
}
