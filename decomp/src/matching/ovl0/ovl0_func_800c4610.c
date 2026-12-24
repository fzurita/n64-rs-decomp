/* @rodata_f32 0x41200000=ovl0_D_80098500 */
/* @rodata_f32 0x41700000=ovl0_D_80098504 */
/* @rodata_f32 0x41200000=ovl0_D_80098508 */
/* @rodata_f32 0x41700000=ovl0_D_8009850c */
/* @rodata_f32 0x41200000=ovl0_D_80098510 */
/* @rodata_f32 0x41700000=ovl0_D_80098514 */
/* @rodata_f32 0x40a00000=ovl0_D_80098518 */
/* @rodata_f32 0x42480000=ovl0_D_8009851c */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad0[0x6C];
    u8 f6C[0x50];
    f32 fBC;
    u8 padC0[8];
    f32 fC8;
    f32 fCC;
    f32 fD0;
    f32 fD4;
    f32 fD8;
    f32 fDC;
    f32 fE0;
    u8 padE4[0xF0 - 0xE4];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
} Cfg;

typedef struct {
    u8 pad0[0x34];
    Cfg *cfg;
    void *ai;
    u8 pad3C[0x5C - 0x3C];
    s16 f5C;
    s16 f5E;
    u8 pad60[0xC5 - 0x60];
    u8 type;
} EnemyData;

typedef struct {
    u32 pad0;
    EnemyData *data;
} GameObj;

extern s32 ovl0_func_800e3b5c(void *, void *, void *);
extern void ovl0_func_800e431c(void *, f32);
extern void ovl0_func_800e4374(void *, f32, f32, f32, f32);
extern void ovl0_func_800e4674(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern void ovl0_func_800c4850(void);
extern void ovl0_func_800c49ec(void);
extern void ovl0_func_800c4bb0(void);

extern s32 D_801288b4;

void ovl0_func_800c4610(GameObj *arg0) {
    EnemyData *s = arg0->data;
    Cfg *cfg = s->cfg;
    Cfg *dcfg;

    s->f5E = 0;
    s->f5C = 0;
    ovl0_func_800e3b5c(s->ai, cfg->f6C, cfg);
    ovl0_func_800e431c(s->ai, s->cfg->fBC);

    switch (s->type) {
        case 0:
            dcfg = (Cfg *)((u32)(D_801288b4 * 4) + (u32)cfg);
            ovl0_func_800e4374(s->ai, dcfg->fC8, dcfg->fCC, dcfg->fC8, dcfg->fCC);
            ovl0_func_800e4674(s->ai, cfg->fD0, cfg->fD4, cfg->fD8, cfg->fDC, ovl0_func_800c4850, 0, 10.0f, 15.0f, 0.0f);
            break;
        case 1:
            dcfg = (Cfg *)((u32)(D_801288b4 * 4) + (u32)cfg);
            ovl0_func_800e4374(s->ai, dcfg->fC8, dcfg->fCC, dcfg->fC8, dcfg->fCC);
            ovl0_func_800e4674(s->ai, cfg->fD0, cfg->fD4, cfg->fD8, cfg->fDC, ovl0_func_800c49ec, 0, 10.0f, 15.0f, 0.0f);
            break;
        case 2:
            dcfg = (Cfg *)((u32)(D_801288b4 * 4) + (u32)cfg);
            ovl0_func_800e4374(s->ai, dcfg->fCC, dcfg->fD0, dcfg->fCC, dcfg->fD0);
            ovl0_func_800e4674(s->ai, cfg->fD4, cfg->fD8, cfg->fDC, cfg->fE0, ovl0_func_800c49ec, 0, 10.0f, 15.0f, 0.0f);
            ovl0_func_800e4674(s->ai, cfg->fF0, cfg->fF4, cfg->fF8, cfg->fFC, ovl0_func_800c4bb0, 1, 5.0f, 50.0f, 0.0f);
            break;
    }
}
