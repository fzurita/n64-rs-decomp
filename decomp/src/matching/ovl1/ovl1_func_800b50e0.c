/* @rodata_f32 0x3f800000=ovl1_D_8009998c,ovl1_D_800999a4,ovl1_D_800999ac,ovl1_D_800999c4 0x4f000000=ovl1_D_80099990,ovl1_D_800999a0,ovl1_D_800999b4,ovl1_D_800999c0 0x437e0000=ovl1_D_80099994,ovl1_D_800999b0 0x42aa0000=ovl1_D_80099998,ovl1_D_800999b8 0x437f0000=ovl1_D_8009999c,ovl1_D_800999bc 0x3f99999a=ovl1_D_800999a8 */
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
    char s[4];
} Name4;

typedef struct {
    u8 pad0[0x18];
    f32 x;
    f32 y;
    u8 pad20[0xF];
    u8 alpha;
} FontLayer;

typedef struct {
    u8 pad0[8];
    char *text[8];
    u8 type[8];
    struct { s16 x; s16 y; } pos[8];
    u8 pad50[4];
    f32 scale[8];
    u8 pad74[0x20];
    u8 sel;
    u8 count;
    s16 baseY;
    u16 mask;
    u8 pad9A[2];
    s32 f9C;
    u8 padA0[4];
    f32 fA4;
    u8 padA8[4];
    char *msg;
    f32 posX[8];
    f32 posY[8];
} Menu;

typedef struct {
    s32 f00;
    u8 pad04[8];
    void *data;
    char name[4];
    u8 active;
    u8 pad15[3];
    f32 f18;
    f32 f1C;
    u8 pad20[0x28];
} SaveSlot;

extern char *func_8004d09c(u16);
extern s32 func_800639f8(u8);
extern u32 func_8006eaa0(u8);
extern s32 func_8006eb28(u8, s32);
extern void func_800779e4(u16, u8, u8);
extern f32 func_80077ca4(u16, u16, f32);
extern FontLayer *func_800799b0(u16, u16);
extern void *func_80079a70(u16, char *, u16, s16, s16);
extern s32 func_8008db88(s32, s32, s32);
extern s32 ovl1_func_800b2078(Menu *, f32, f32, s32, s32);
extern void ovl1_func_800b2ab4(Menu *, s32, s32);
extern Name4 ovl1_D_80099228;
extern f32 ovl1_D_800be040;
extern f32 ovl1_D_800be044;
extern u8 ovl1_D_800be048;
extern u8 ovl1_D_800be049;
extern u8 ovl1_D_800be04a;
extern u8 ovl1_D_800be04b;
extern u8 ovl1_D_800c0720;
extern u8 ovl1_D_800c0721;
extern f32 ovl1_D_800c0724;
extern s8 ovl1_D_800c0952;
extern SaveSlot ovl1_D_800c0970[3];

u16 ovl1_func_800b50e0(u8 reset, u16 retVal, f32 dt, Menu *menu, f32 fade, u8 pad) {
    u8 i;

    if (reset == 1) {
        ovl1_D_800c0721 = 0;
        ovl1_D_800c0720 = 0;
        ovl1_D_800c0724 = 0.0f;
        return 0;
    }
    switch (ovl1_D_800c0720) {
    case 0: {
        f32 inv;
        u8 isFirst;
        ovl1_D_800c0724 += 2.0f * dt;
        if (ovl1_D_800c0724 > 1.0f) {
            ovl1_D_800c0724 = 1.0f;
        }
        inv = 1.0f - ovl1_D_800c0724;
        isFirst = (ovl1_D_800c0721 == 0);
        for (i = 2; i < 5; i++) {
            func_800779e4(5, i, (u8)(u32)(inv * 254.0f));
        }
        if (isFirst) {
            for (i = 0; i < 3; i++) {
                if (i != ovl1_D_800c0952) {
                    ovl1_D_800c0970[i].f1C = inv;
                }
            }
        }
        func_800779e4(5, 8, (u8)(u32)(fade * 85.0f * ((f32)func_800799b0(5, menu->sel)->alpha / 255.0f)));
        if (ovl1_D_800c0724 == 1.0f) {
            ovl1_func_800b2ab4(menu, 0xD, 0);
            if (ovl1_D_800c0721 != 0) {
                u32 j;
                menu->text[2] = func_8004d09c(0xD1);
                menu->scale[2] = 1.2f;
                for (j = 0; j < menu->count; j++) {
                    if ((u8)(1 << j) & 4) {
                        FontLayer *fl;
                        func_80079a70(5, menu->text[j], j, menu->pos[j].x - 0x100, (s16)(menu->pos[j].y + (menu->baseY + ((j * 0x24) - (menu->count * 0x12)))));
                        func_80077ca4(5, j, menu->scale[j]);
                        fl = func_800799b0(5, j);
                        menu->posX[j] = fl->x;
                        menu->posY[j] = fl->y;
                    }
                }
            }
            ovl1_func_800b2078(menu, dt, fade, 0, 0);
            ovl1_D_800c0720 = 1;
        }
        break;
    }
    case 1: {
        f32 inv;
        ovl1_D_800c0724 -= 2.0f * dt;
        if (ovl1_D_800c0724 < 0.0f) {
            ovl1_D_800c0724 = 0.0f;
            ovl1_D_800c0720 = 2;
        }
        inv = 1.0f - ovl1_D_800c0724;
        for (i = 2; i < 5; i++) {
            func_800779e4(5, i, (u8)(u32)(inv * 254.0f));
        }
        func_800779e4(5, 8, (u8)(u32)(fade * 85.0f * ((f32)func_800799b0(5, menu->sel)->alpha / 255.0f)));
        break;
    }
    case 2:
        if (func_8006eaa0(pad) & 0x9000) {
            if (menu->sel == 3) {
                if (ovl1_D_800c0721 == 0) {
                    func_8008db88(0x69, 0x64, 0x40);
                    ovl1_D_800c0720 = 0;
                    ovl1_D_800c0721++;
                } else {
                    func_8008db88(0x17, 0x5F, 0x40);
                    func_800639f8(ovl1_D_800c0952);
                    ovl1_D_800c0970[ovl1_D_800c0952].data = NULL;
                    ovl1_D_800c0970[ovl1_D_800c0952].active = 0;
                    ovl1_D_800be044 = 0.0f;
                    ovl1_D_800be04b = 0;
                    ovl1_D_800be049 = 1;
                    *(Name4 *)ovl1_D_800c0970[ovl1_D_800c0952].name = ovl1_D_80099228;
                    goto done_del;
                }
            } else {
                func_8008db88(0x18, 0x64, 0x40);
            done_del:
                ovl1_D_800be048 = 0;
                ovl1_D_800be04a = 1;
                ovl1_D_800be040 = 1.0f;
                {
                    char *s = func_8004d09c(0xBC);
                    if (menu->fA4 == 0.0f) {
                        menu->msg = s;
                    }
                }
                retVal = 9;
            }
        } else {
            func_8006eb28(pad, 0xD000);
            retVal = 0xFFFF;
        }
        break;
    }
    return retVal;
}
