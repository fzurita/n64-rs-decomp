/* @rodata_f32 0x40c00000=ovl0_D_800989a0 */
/* @rodata_f32 0x41200000=ovl0_D_800989a4 */
/* @rodata_f32 0x40c00000=ovl0_D_800989a8 */
/* @rodata_f32 0xbf800000=ovl0_D_800989ac */
/* @rodata_f32 0x3e4ccccd=ovl0_D_800989b0 */
/* @rodata_f32 0x40c00000=ovl0_D_800989b4 */
/* @rodata_f32 0x3e4ccccd=ovl0_D_800989b8 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[0xE0];
    f32 fE0;
} Cfg;

typedef struct {
    Vec3f pos;
    u8 padC[0x24 - 0xC];
    Vec3f vel;
    u8 pad30[0x34 - 0x30];
    Cfg *cfg;
    void *ai;
    u8 pad3C[0x5D - 0x3C];
    u8 f5D;
} ObjData;

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    u8 f14;
    u8 pad15[0x20 - 0x15];
} Msg28;

typedef struct {
    f32 m[3];
} Vec3Item;

extern void ovl0_func_800e2a60(void *, s32, f32, f32);
extern u8 ovl0_func_800e3340(void *, s32, s32, f32 *);
extern u16 ovl0_func_800e4ab8(void *, s32, s32, void *, s32, f32, f32);
extern s16 ovl0_func_800e44ec(void *);
extern void func_80035cac(u16, s32, Msg28 *);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);

extern s32 D_801288b4;
extern f32 ovl0_D_800fc500[];
extern Vec3Item ovl0_D_800fc4a0[];

s32 ovl0_func_800c943c(ObjData *arg0, s32 arg1, s32 arg2, u32 arg3) {
    Msg28 msg;
    f32 sp48;
    s32 ret = 0;
    f32 f2 = *(f32 *)((u32)(D_801288b4 * 4) + (u32)arg0->cfg + 0xE0);

    if (f2 != 0.0f) {
        ovl0_func_800e2a60(arg0->ai, arg1, ovl0_D_800fc500[arg0->f5D], f2);
    }
    if (ovl0_func_800e3340(arg0->ai, arg1, 0, &sp48) == 1) {
        ret = 1;
        switch (arg3) {
            case 0:
            case 1:
            default:
                ovl0_func_800e4ab8(arg0->ai, arg3 == 1 ? 0xC : 0, arg1, &ovl0_D_800fc4a0[arg0->f5D], 1, ovl0_D_800fc500[arg0->f5D], sp48);
                break;
            case 2:
                ovl0_func_800e4ab8(arg0->ai, 0xA, arg1, NULL, 0, 6.0f, sp48);
                func_800864bc(NULL, &arg0->pos, &arg0->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
                break;
            case 3:
                {
                    u16 id;
                    msg.f0 = 0;
                    msg.f2 = ovl0_func_800e44ec(arg0->ai);
                    msg.f4 = 0;
                    msg.f8 = 10.0f;
                    msg.fC = 6.0f;
                    msg.f10 = -1.0f;
                    msg.f14 = 0;
                    id = ovl0_func_800e4ab8(arg0->ai, 0xA, arg1, NULL, 1, 6.0f, 0.0f);
                    if (id != 0xFFFF) {
                        func_80035cac(id, 0xA, &msg);
                    }
                    func_800864bc(NULL, &arg0->pos, &arg0->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
                }
                break;
            case 4:
                ovl0_func_800e4ab8(arg0->ai, 8, arg1, NULL, 0, 0.0f, 0.0f);
                func_800864bc(NULL, &arg0->pos, &arg0->vel, 18.0f, 0.2f, 0, 0x46, 0x78, 0);
                break;
            case 5:
                ovl0_func_800e4ab8(arg0->ai, 0xD, arg1, NULL, 1, 6.0f, sp48);
                func_800864bc(NULL, &arg0->pos, &arg0->vel, 18.0f, 0.2f, 0, 0x45, 0x78, 0);
                break;
        }
    }
    return ret;
}
