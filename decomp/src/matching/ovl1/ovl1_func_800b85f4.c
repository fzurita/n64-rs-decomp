/* @rodata_f32 0x40400000=ovl1_D_80099ce4,ovl1_D_80099cf0,ovl1_D_80099cf4 0x3f800000=ovl1_D_80099ce8,ovl1_D_80099cf8 0x40c00000=ovl1_D_80099cec 0x437e0000=ovl1_D_80099cfc 0x4f000000=ovl1_D_80099d00 */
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
    u8 *ptr;
    s32 f04;
    f32 timer;
    f32 alpha;
    u32 mask;
    u8 state;
    u8 mode;
    u8 pad16[0x4A];
    u8 endFlag;
} CreditsCtx;

extern void func_800590cc(s32, void *, s32);
extern void func_800779e4(s32, u8, u8);
extern void *func_800799b0(s32, u8);
extern u32 ovl1_func_800b88cc(CreditsCtx *);
extern u8 ovl1_func_800b8e5c(CreditsCtx *, f32);
extern void ovl1_func_800bc158(CreditsCtx *);
extern s32 ovl1_D_800c0868;
extern u8 ovl1_D_800c162c;

void ovl1_func_800b85f4(CreditsCtx *ctx, f32 fade, f32 dt) {
    u8 i;
    u8 a;

    switch (ctx->state) {
    case 0:
        ctx->mask = ovl1_func_800b88cc(ctx);
        if (ctx->mask != 0) {
            for (i = 0; i < 16; i++) {
                if (!(ctx->mask & (1 << i))) {
                    func_800590cc(ovl1_D_800c0868, func_800799b0(9, i), 0);
                }
            }
            ctx->alpha = 0.0f;
            ctx->state = 1;
        } else if (ctx->mode == 1) {
            ovl1_func_800bc158(ctx);
            ctx->alpha = 0.0f;
            ctx->state = 4;
            break;
        }
        /* fallthrough */
    case 1:
        ctx->alpha += dt * 3.0f;
        if (ctx->alpha > 1.0f) {
            ctx->alpha = 1.0f;
            ctx->state = 2;
            ctx->timer = 6.0f;
        }
        break;
    case 2:
        ctx->timer -= dt;
        if (ctx->timer < 0.0f) {
            if (ctx->endFlag != 0) {
                ovl1_D_800c162c = 1;
            } else {
                ctx->state = 3;
            }
        }
        break;
    case 3:
        ctx->alpha -= dt * 3.0f;
        if (ctx->alpha < 0.0f) {
            ctx->alpha = 0.0f;
            ctx->state = 0;
        }
        break;
    case 4:
        ctx->alpha += dt / 3.0f;
        if (ctx->alpha > 1.0f) {
            ctx->alpha = 1.0f;
        }
        if (ovl1_func_800b8e5c(ctx, dt)) {
            while (*ctx->ptr++ != 0x7E) {
            }
            ctx->alpha = 0.0f;
            ctx->state = 0;
        }
        break;
    }
    a = (u8)(u32)(ctx->alpha * fade * 254.0f);
    for (i = 0; i < 16; i++) {
        if (ctx->mask & (1 << i)) {
            func_800779e4(9, i, a);
        }
    }
}
