/* @rodata_f32 0x40800000=ovl0_D_80098d00,ovl0_D_80098d04 */
/* @rodata_f32 0xbf800000=ovl0_D_80098d08 */
/* @rodata_f32 0x3f4ccccd=ovl0_D_80098d0c */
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
    f32 m[9];
    f32 vx;
    f32 vy;
    f32 vz;
} Mat3x4;

typedef struct {
    s16 f0;
    u8 pad2[0x16];
    f32 f18;
    u8 pad1C[0x04];
} Msg58;

typedef struct {
    u8 pad0[0xE4];
    s32 ammo[4];
} AiCfg;

typedef struct {
    u8 pad0[0x24];
    f32 vx;
    f32 vy;
    f32 vz;
    s32 model;
    AiCfg *cfg;
    void *unk38;
    u8 pad3C[0xA8 - 0x3C];
    f32 timer;
    f32 reload;
    f32 unkB0;
    f32 unkB4;
    s16 unkB8;
    u8 unkBA;
    u8 unkBB;
} AiObj;

extern void func_80035cac(u16, s32, Msg58 *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern u8 ovl0_func_800e226c(void *);
extern void ovl0_func_800e4824(void *, f32, f32, s32);
extern f32 ovl0_func_800e4aa0(void *);
extern void ovl0_func_800e4aac(void *, f32);
extern u16 ovl0_func_800e4ab8(void *, s32, Mat3x4 *, void *, s32, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_80098cfc;
extern s32 D_801288b4;

void ovl0_func_800cc380(AiObj *arg0, f32 arg1) {
    Mat3x4 mat;
    Msg58 msg;
    f32 saved;
    u16 id;

    if (ovl0_func_800e226c(arg0->unk38) == 1) {
        ovl0_func_800e4824(arg0->unk38, arg1, 0.0f, 0);
    }
    if (arg0->unkBA != 0) {
        arg0->timer -= arg1;
        if (arg0->timer <= 0.0f) {
            s32 *base = arg0->cfg->ammo;
            s32 *ammo = (s32 *)((u32)(D_801288b4 * 4) + (u32)base);
            if (*ammo > 0) {
                (*ammo)--;
                arg0->timer = arg0->reload;
                func_8004fbc4(arg0->model, &ovl0_D_80098cfc, 0, &mat, 0, 0);
                if (arg0->unkBB == 1) {
                    mat.vx = 0.0f;
                    mat.vz = 0.0f;
                    mat.vy = 4.0f;
                } else {
                    mat.vx = arg0->vx;
                    mat.vy = arg0->vy + 4.0f;
                    mat.vz = arg0->vz;
                }
                saved = ovl0_func_800e4aa0(arg0->unk38);
                ovl0_func_800e4aac(arg0->unk38, arg0->unkB0);
                id = ovl0_func_800e4ab8(arg0->unk38, 9, &mat, NULL, 0, 0.0f, -1.0f);
                ovl0_func_800e4aac(arg0->unk38, saved);
                msg.f0 = 6;
                msg.f18 = arg0->unkB4;
                func_80035cac(id, 10, &msg);
                func_800864bc(NULL, arg0, &arg0->vx, 14.0f, 0.8f, 0, 0x2F, 0x6E, 0x3C);
                arg0->unkB8--;
                if (arg0->unkB8 <= 0) {
                    arg0->unkBA = 0;
                }
            } else {
                arg0->unkBA = 0;
            }
        }
    }
}
