/* Merged Pure-C TU: main/engine/sys/hob_tex_downsample (2 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    F5_PTR_CELL(u8) data;
    u8 pad_4[0x24];
    u16 w;
    u16 h;
    u16 pad_2C;
    u16 flags;
} HobTex;

extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern void c_memcpy(void *, void *, s32);

void hob_tex_sample_2x2_rgb(u16 *out, u8 *img, s32 stride, f32 x, f32 y) {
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

s32 hob_tex_downsample_half(HobTex *arg0) {
    u16 rgb[3];
    s32 h16;
    s32 w16;
    s32 w;
    s32 h;
    s32 new_w;
    s32 new_h;
    s32 dy;
    f32 dx;
    u8 *dst;
    void *src;
    s32 idx;
    s32 i;
    s32 j;
    s32 sx;
    s32 sy;
    u16 flags;

    w16 = (s32)arg0->w << 16;
    w = w16 >> 16;
    h16 = (s32)arg0->h << 16;
    h = h16 >> 16;
    if (w >= 3 || h >= 3) {
        flags = arg0->flags;
        if ((flags & 0xF) == 3) {
            if (!(flags & 0x8000)) {
                s32 sz;
                sz = w * h * 3;
                new_w = w16 >> 17;
                new_h = h16 >> 17;
                dst = F5_PTR_GET(arg0->data, u8);
                src = heap_alloc(sz, 0);
                c_memcpy(src, dst, sz);
                dx = (f32)(w - 2) / (f32)(new_w - 2);
                dy = (s32)((f32)(h - 2) / (f32)(new_h - 2));

                hob_tex_sample_2x2_rgb(rgb, src, w, 0.0f, 0.0f);
                dst[0] = (u8)rgb[0];
                dst[1] = (u8)rgb[1];
                dst[2] = (u8)rgb[2];
                idx = 3;

                sx = 1;
                for (i = 1; i < new_w - 1; i++) {
                    hob_tex_sample_2x2_rgb(rgb, src, w, (f32)sx, 0.0f);
                    dst[idx++] = (rgb[0] < 0xFF) ? (u8)rgb[0] : 0xFF;
                    dst[idx++] = (rgb[1] < 0xFF) ? (u8)rgb[1] : 0xFF;
                    dst[idx++] = (rgb[2] < 0xFF) ? (u8)rgb[2] : 0xFF;
                    sx = (s32)((f32)sx + dx);
                }

                hob_tex_sample_2x2_rgb(rgb, src, w, (f32)(w - 1), 0.0f);
                dst[idx++] = (u8)rgb[0];
                dst[idx++] = (u8)rgb[1];
                dst[idx++] = (u8)rgb[2];

                sy = 1;
                for (j = 1; j < new_h - 1; j++) {
                    hob_tex_sample_2x2_rgb(rgb, src, w, 0.0f, (f32)sy);
                    dst[idx++] = (rgb[0] < 0xFF) ? (u8)rgb[0] : 0xFF;
                    dst[idx++] = (rgb[1] < 0xFF) ? (u8)rgb[1] : 0xFF;
                    dst[idx++] = (rgb[2] < 0xFF) ? (u8)rgb[2] : 0xFF;

                    sx = 1;
                    for (i = 1; i < new_w - 1; i++) {
                        hob_tex_sample_2x2_rgb(rgb, src, w, (f32)sx, (f32)sy);
                        dst[idx++] = (rgb[0] < 0xFF) ? (u8)rgb[0] : 0xFF;
                        dst[idx++] = (rgb[1] < 0xFF) ? (u8)rgb[1] : 0xFF;
                        dst[idx++] = (rgb[2] < 0xFF) ? (u8)rgb[2] : 0xFF;
                        sx = (s32)((f32)sx + dx);
                    }

                    hob_tex_sample_2x2_rgb(rgb, src, w, (f32)w - 1.0f, (f32)sy);
                    dst[idx++] = (rgb[0] < 0xFF) ? (u8)rgb[0] : 0xFF;
                    dst[idx++] = (rgb[1] < 0xFF) ? (u8)rgb[1] : 0xFF;
                    dst[idx++] = (rgb[2] < 0xFF) ? (u8)rgb[2] : 0xFF;
                    sy += dy;
                }

                hob_tex_sample_2x2_rgb(rgb, src, w, 0.0f, (f32)(h - 1));
                dst[idx++] = (u8)rgb[0];
                dst[idx++] = (u8)rgb[1];
                dst[idx++] = (u8)rgb[2];

                sx = 1;
                for (i = 1; i < new_w - 1; i++) {
                    hob_tex_sample_2x2_rgb(rgb, src, w, (f32)sx, (f32)(h - 1));
                    dst[idx++] = (rgb[0] < 0xFF) ? (u8)rgb[0] : 0xFF;
                    dst[idx++] = (rgb[1] < 0xFF) ? (u8)rgb[1] : 0xFF;
                    dst[idx++] = (rgb[2] < 0xFF) ? (u8)rgb[2] : 0xFF;
                    sx = (s32)((f32)sx + dx);
                }

                hob_tex_sample_2x2_rgb(rgb, src, w, (f32)(w - 1), (f32)(h - 1));
                dst[idx++] = (u8)rgb[0];
                dst[idx++] = (u8)rgb[1];
                dst[idx] = (u8)rgb[2];

                heap_free(src);
            } else {
                arg0->w = new_w;
                arg0->h = new_h;
                return 1;
            }
            arg0->w = new_w;
            arg0->h = new_h;
            return 1;
        }
    }
    return 0;
}
