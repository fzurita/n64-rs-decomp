#include "musyx_types.h"

typedef struct STUDIO_IN_RS {
    u16 dur_ms;
    u16 delay_ms[8];
    u8 level[8];
    u8 count;
    u8 mix_level;
    u8 coeffs_on;
    u8 pad_1d;
    u16 coeff[4];
} STUDIO_IN_RS;

typedef struct STUDIO_OBJ_RS {
    u32 buf_base;
    u32 num_samples;
    u16 count;
    u16 mix_level_q8;
    u32 delays[8];
    u16 level_q8[8];
    u32 pad_3c;
    u16 coeff[4];
} STUDIO_OBJ_RS;

extern u32 D_801352e0;
extern u32 D_80135274;
extern u32 D_80135378;
extern u32 D_801352dc;
extern u32 D_801352d8;
extern void bzero(void *, s32);
extern void osWritebackDCache(void *, s32);
extern void func_80081380(void);
extern void func_800813c8(void);

void func_8007e494(STUDIO_IN_RS *in) {
    if (D_801352e0 != 0) {
        u32 n;
        STUDIO_OBJ_RS *obj;
        u32 i;
        n = (in->dur_ms * D_80135274) / 1000;
        n = (n / 192) * 192 + 192;
        obj = (STUDIO_OBJ_RS *)((void *(*)(u32, u32))D_80135378)(0x48, 0);
        obj->buf_base = D_801352e0;
        bzero((void *)obj->buf_base, n * 2);
        osWritebackDCache((void *)obj->buf_base, n * 2);
        obj->num_samples = n;
        if (((u32)in << 1) & 1U) { u32 t = n ^ (u32)in; D_801352dc = t; }
        obj->mix_level_q8 = in->mix_level << 8;
        obj->count = in->count;
        for (i = 0; i < in->count; ++i) {
            obj->delays[i] = (((D_80135274 * in->delay_ms[i]) / 1000) + 3) & 0xFFFC;
            obj->level_q8[i] = in->level[i] << 8;
        }
        if (in->coeffs_on == 1) {
            for (i = 0; i < 4; ++i) {
                obj->coeff[i] = in->coeff[i];
            }
        } else {
            obj->coeff[0] = 0;
            obj->coeff[1] = 0;
            obj->coeff[2] = 0;
            obj->coeff[3] = 0x7FFF;
        }
        osWritebackDCache(obj, 0x48);
        func_80081380();
        D_801352dc = 0;
        D_801352d8 = (u32)obj;
        func_800813c8();
    }
}
