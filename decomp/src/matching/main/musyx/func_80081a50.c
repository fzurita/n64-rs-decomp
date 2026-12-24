#include "musyx_types.h"

extern f32 D_80095450[];
extern f32 D_80095654[];

void func_80081a50(s16 *outL, s16 *outR, u32 vol, u32 pan, u32 span, s16 *outS, u32 auxVol, s16 *outAux) {
    f32 v;
    f32 t;
    f32 v0;
    f32 v1;
    u32 hi;

    if (vol > 0x7F0000) {
        vol = 0x7F0000;
    }
    hi = vol >> 16;
    t = (f32)(vol & 0xFFFF) * 0.0000152587890625f;
    v = (1.0f - t) * D_80095450[hi] + t * D_80095450[hi + 1];

    hi = span >> 22;
    t = (f32)(span & 0x3FFFFF) * 0.0000002384185791015625f;
    v0 = (1.0f - t) * D_80095654[hi] + t * D_80095654[hi + 1];
    *outS = (s16)(s32)((v * v0) * 0.7078999876976013f * 32767.0f);

    span = 0x800000 - span;
    if (span > 0x7FFFFF) {
        span = 0x7F0000;
    }
    hi = span >> 22;
    t = (f32)(span & 0x3FFFFF) * 0.0000002384185791015625f;
    v1 = (1.0f - t) * D_80095654[hi] + t * D_80095654[hi + 1];
    v = v * v1;

    if (pan == 0x800000) {
        *outL = (s16)(s32)(v * 0.7078999876976013f * 32767.0f);
        *outR = (s16)(s32)(v * -0.7078999876976013f * 32767.0f);
    } else {
        hi = pan >> 22;
        t = (f32)(pan & 0x3FFFFF) * 0.0000002384185791015625f;
        v0 = (1.0f - t) * D_80095654[hi] + t * D_80095654[hi + 1];
        *outL = (s16)(s32)((v * v0) * 32767.0f);

        pan = 0x800000 - pan;
        if (pan > 0x7FFFFF) {
            pan = 0x7F0000;
        }
        hi = pan >> 22;
        t = (f32)(pan & 0x3FFFFF) * 0.0000002384185791015625f;
        v1 = (1.0f - t) * D_80095654[hi] + t * D_80095654[hi + 1];
        *outR = (s16)(s32)((v * v1) * 32767.0f);
    }

    if (auxVol > 0x7F0000) {
        auxVol = 0x7F0000;
    }
    hi = auxVol >> 16;
    t = (f32)(auxVol & 0xFFFF) * 0.0000152587890625f;
    v = (1.0f - t) * D_80095450[hi] + t * D_80095450[hi + 1];
    *outAux = (s16)(s32)(v * 0.7078999876976013f * 32767.0f);
}
