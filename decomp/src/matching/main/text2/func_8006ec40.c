#include "types.h"

void func_8006ec40(u16 *out, u8 *img, s32 stride, f32 x, f32 y) {
    s32 x0, y0, x1, y1;
    s32 idx;

    y0 = (s32)(y + 0.0f);
    x0 = (s32)(x + 0.0f);
    x1 = (s32)(x + 0.5f);
    y1 = (s32)(y + 0.5f);

    idx = (x0 + y0 * stride) * 3;
    out[0] = img[idx];
    out[1] = img[idx + 1];
    out[2] = img[idx + 2];

    idx = (x1 + y0 * stride) * 3;
    out[0] += img[idx];
    out[1] += img[idx + 1];
    out[2] += img[idx + 2];

    idx = (x0 + y1 * stride) * 3;
    out[0] += img[idx];
    out[1] += img[idx + 1];
    out[2] += img[idx + 2];

    idx = (x1 + y1 * stride) * 3;
    out[0] += img[idx];
    out[1] += img[idx + 1];
    out[2] += img[idx + 2];

    out[0] = (out[0] + 2) >> 2;
    out[1] = (out[1] + 2) >> 2;
    out[2] = (out[2] + 2) >> 2;
}
