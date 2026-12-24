/* @rodata_f32 0x3f800000=ovl0_D_80098810 */
/* @rodata_f32 0x41200000=ovl0_D_80098814 */
/* @rodata_f32 0x41700000=ovl0_D_80098818 */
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
    u8 pad0[0x6C];
    u8 unk6C[0x34];
    s32 unkA0;
    u8 padA4[0x0C];
    s32 unkB0;
    s32 unkB4;
    f32 unkB8;
    s32 unkBC;
    f32 unkC0;
    s32 unkC4;
    s32 unkC8;
    s32 unkCC;
    f32 unkD0;
} AiCfg;

typedef struct {
    u8 pad0[0x34];
    AiCfg *cfg;
    void *unk38;
    u8 pad3C[0xF3 - 0x3C];
    s8 unkF3;
    f32 unkF4;
    f32 unkF8;
    s32 unkFC;
} AiObj;

typedef struct {
    s32 pad0;
    AiObj *obj;
} AiWrap;

extern void ovl0_func_800c91dc(void);
extern void ovl0_func_800c91f8(void);
extern void ovl0_func_800e3b5c(void *, void *, void *);
extern void ovl0_func_800e431c(void *, s32);
extern void ovl0_func_800e4374(void *, s32, s32, s32, f32);
extern void ovl0_func_800e4674(void *, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern s32 D_801288b4;

void ovl0_func_800c7990(AiWrap *arg0) {
    AiObj *obj = arg0->obj;
    AiCfg *cfg = obj->cfg;
    AiCfg *diff_cfg;

    obj->unkF3 = 0;
    obj->unkF8 = 1.0f;
    obj->unkFC = 0;
    obj->unkF4 = ((AiCfg *)((u32)(D_801288b4 * 4) + (u32)obj->cfg))->unkB8;
    ovl0_func_800e3b5c(obj->unk38, obj->cfg->unk6C, obj->cfg);
    diff_cfg = (AiCfg *)((u32)(D_801288b4 * 4) + (u32)obj->cfg);
    ovl0_func_800e4374(obj->unk38, diff_cfg->unkB0, diff_cfg->unkB4, diff_cfg->unkBC, diff_cfg->unkC0);
    ovl0_func_800e4674(obj->unk38, cfg->unkC4, cfg->unkC8, cfg->unkCC, cfg->unkD0, ovl0_func_800c91dc, 0, 10.0f, 15.0f, 0);
    ovl0_func_800e4674(obj->unk38, cfg->unkC4, cfg->unkC8, cfg->unkCC, cfg->unkD0, ovl0_func_800c91f8, 1, 10.0f, 15.0f, 0);
    ovl0_func_800e431c(obj->unk38, obj->cfg->unkA0);
}