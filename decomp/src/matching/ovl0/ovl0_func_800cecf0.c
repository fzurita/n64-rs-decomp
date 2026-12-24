/* @rodata_f32 0x3f800000=ovl0_D_80099008 */
/* @rodata_f32 0x41700000=ovl0_D_8009900c */
/* @rodata_f32 0x41700000=ovl0_D_80099010 */
/* @rodata_f32 0x41700000=ovl0_D_80099014 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad0[0x6C];
    u8 f6C[0x24];
    f32 f90;
    u8 pad94[0xA8 - 0x94];
    f32 fA8;
    u8 padAC[0xB8 - 0xAC];
    f32 fB8;
    f32 fBC;
    f32 fC0;
    f32 fC4;
    f32 fC8;
    f32 fCC;
    f32 fD0;
    f32 fD4;
    f32 fD8;
} Cfg;

typedef struct {
    u8 pad0[0x34];
    Cfg *cfg;
    void *ai;
    u8 pad3C[0x64 - 0x3C];
    s32 f64[2];
    s32 f6C[2];
    u8 pad74[0xCF - 0x74];
    u8 type;
    u8 padD0;
    u8 fD1;
    s16 fD2;
    f32 fD4;
    f32 fD8;
    f32 fDC[2];
    f32 fE4[2];
} EnemyData;

typedef struct {
    u32 pad0;
    EnemyData *data;
} GameObj;

typedef struct {
    u8 pad0[0xC];
    f32 range;
} TypeInfo;

extern s32 ovl0_func_800e3b5c(void *, void *, void *);
extern void ovl0_func_800e431c(void *, f32);
extern void ovl0_func_800e4374(void *, f32, f32, f32, f32);
extern void ovl0_func_800e4674(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern void ovl0_func_800cef2c(void);
extern void ovl0_func_800cf06c(void);
extern void ovl0_func_800cf1ac(void);
extern void ovl0_func_800cf350(void);

extern s32 D_801288b4;
extern TypeInfo ovl0_D_800fc5b4[];
extern f32 ovl0_D_800fc5f0;

void ovl0_func_800cecf0(GameObj *arg0) {
    EnemyData *s = arg0->data;
    Cfg *cfg = s->cfg;
    Cfg *dcfg;
    s32 i;

    s->fD1 = 0;
    for (i = 0; i < 2; i++) {
        s->f64[i] = 0;
        s->f6C[i] = 0;
        s->fDC[i] = 1.0f;
        s->fE4[i] = 0.0f;
    }

    s->fD2 = 0;
    s->fD8 = s->cfg->f90;
    ovl0_func_800e3b5c(s->ai, s->cfg->f6C, s->cfg);
    ovl0_func_800e431c(s->ai, s->cfg->fA8);

    s->fD4 = *(f32 *)((u32)(D_801288b4 * 4) + (u32)s->cfg + 0xC0);
    dcfg = (Cfg *)((u32)(D_801288b4 * 4) + (u32)s->cfg);
    ovl0_func_800e4374(s->ai, dcfg->fB8, dcfg->fBC, dcfg->fC4, dcfg->fC8);

    switch (s->type) {
        case 0:
            ovl0_func_800e4674(s->ai, cfg->fCC, cfg->fD0, cfg->fD4, cfg->fD8, ovl0_func_800cef2c, 0, ovl0_D_800fc5b4[s->type].range, 15.0f, 0.0f);
            break;
        case 1:
            ovl0_func_800e4674(s->ai, cfg->fCC, cfg->fD0, cfg->fD4, cfg->fD8, ovl0_func_800cf06c, 0, ovl0_D_800fc5b4[s->type].range, 15.0f, 0.0f);
            break;
        case 2:
            ovl0_func_800e4674(s->ai, cfg->fCC, cfg->fD0, cfg->fD4, cfg->fD8, ovl0_func_800cf350, 0, ovl0_D_800fc5b4[s->type].range, 15.0f, 0.0f);
            ovl0_func_800e4674(s->ai, cfg->fCC, cfg->fD0, cfg->fD4, cfg->fD8, ovl0_func_800cf1ac, 1, ovl0_D_800fc5f0, 15.0f, 0.0f);
            break;
    }
}
