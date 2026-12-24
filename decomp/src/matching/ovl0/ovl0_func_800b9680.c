/* @rodata_f32 0x3f800000=ovl0_D_800979f0 */
/* @rodata_f32 0x40a00000=ovl0_D_800979f4 */
/* @rodata_f32 0x42480000=ovl0_D_800979f8 */
/* @rodata_f32 0x41200000=ovl0_D_800979fc */
/* @rodata_f32 0x41700000=ovl0_D_80097a00 */
/* @rodata_f32 0x41200000=ovl0_D_80097a04 */
/* @rodata_f32 0x42480000=ovl0_D_80097a08 */
/* @rodata_f32 0x41200000=ovl0_D_80097a0c */
/* @rodata_f32 0x41700000=ovl0_D_80097a10 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad0[0x6C];
    u8 f6C[0x20];
    f32 f8C;
    u8 pad90[8];
    f32 f98;
    f32 f9C;
    f32 fA0;
    f32 fA4;
    f32 fA8;
    f32 fAC;
    f32 fB0;
    f32 fB4;
    f32 fB8;
    f32 fBC[4];
} Cfg;

typedef struct {
    u8 pad0[0x34];
    Cfg *cfg;
    void *ai;
    u8 pad3C[0x70 - 0x3C];
    s16 type;
    s16 state;
    s16 f74;
    s16 pad76;
    f32 f78;
    f32 f7C;
    f32 f80;
    f32 f84;
} EnemyData;

typedef struct {
    u32 pad0;
    EnemyData *data;
} GameObj;

extern s32 ovl0_func_800e3b5c(void *, void *, void *);
extern void ovl0_func_800e4374(void *, f32, f32, f32, f32);
extern void ovl0_func_800e431c(void *, f32);
extern void ovl0_func_800e4674(void *, f32, f32, f32, f32, void *, s32, f32, f32, f32);
extern void ovl0_func_800b98b8(void);
extern void ovl0_func_800b9a38(void);
extern void ovl0_func_800b9dc4(void);
extern void ovl0_func_800bba70(void);

extern s32 D_801288b4;

void ovl0_func_800b9680(GameObj *arg0) {
    EnemyData *s = arg0->data;
    Cfg *cfg;

    if (ovl0_func_800e3b5c(s->ai, s->cfg->f6C, s->cfg) > 0) {
        s->state = 0;
    } else {
        s->state = 3;
    }

    s->f84 = 0.0f;
    s->f80 = 0.0f;
    s->f74 = 0;
    s->f7C = 1.0f;
    s->f78 = *(f32 *)((u32)(D_801288b4 * 4) + (u32)s->cfg + 0x9C);

    {
        s32 d = D_801288b4;
        ovl0_func_800e4374(
            s->ai,
            *(f32 *)((u32)(d * 4) + (u32)s->cfg + 0x98),
            *(f32 *)((u32)(d * 4) + (u32)s->cfg + 0xA0),
            *(f32 *)((u32)(d * 4) + (u32)s->cfg + 0xA4),
            *(f32 *)((u32)(d * 4) + (u32)s->cfg + 0xA8));
    }
    ovl0_func_800e431c(s->ai, s->cfg->f8C);

    switch (s->type) {
        case 1:
            cfg = s->cfg;
            ovl0_func_800e4674(s->ai, cfg->fAC, cfg->fB0, cfg->fB4, cfg->fB8, ovl0_func_800b9a38, 0, 5.0f, 50.0f, *(f32 *)((u32)(D_801288b4 * 4) + (u32)cfg + 0xBC));
            break;
        case 3:
            cfg = s->cfg;
            ovl0_func_800e4674(s->ai, cfg->fAC, cfg->fB0, cfg->fB4, cfg->fB8, ovl0_func_800bba70, 0, 10.0f, 15.0f, *(f32 *)((u32)(D_801288b4 * 4) + (u32)cfg + 0xBC));
            break;
        case 4:
            cfg = s->cfg;
            ovl0_func_800e4674(s->ai, cfg->fAC, cfg->fB0, cfg->fB4, cfg->fB8, ovl0_func_800b9dc4, 0, 10.0f, 50.0f, *(f32 *)((u32)(D_801288b4 * 4) + (u32)cfg + 0xBC));
            break;
        default:
            cfg = s->cfg;
            ovl0_func_800e4674(s->ai, cfg->fAC, cfg->fB0, cfg->fB4, cfg->fB8, ovl0_func_800b98b8, 0, 10.0f, 15.0f, *(f32 *)((u32)(D_801288b4 * 4) + (u32)cfg + 0xBC));
            break;
    }
}
