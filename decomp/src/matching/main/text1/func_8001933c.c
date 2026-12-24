#include "types.h"

extern u8 *func_8001ea50(u8 *, u8 *, u32, u32, u32);

u8 *func_8001933c(u8 *dst, u16 flags, u16 w, u16 h, u8 levels, u8 **src_ptrs, u8 *pal_key) {
    s32 lv;
    s32 y;
    s32 x;
    u16 stride;
    u8 *src;
    u16 last16;

    switch (flags & 0xF) {
    case 4:
        if (flags & 0x8000) {
            stride = (w + 7) & ~7;
            for (lv = 0; lv < levels; lv++) {
                src = src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 4;
                    for (x = 0; x < w; x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; x < stride; x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += stride;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 7) & ~7;
            }
        } else if (flags & 0x4000) {
            stride = (w + 7) & ~7;
            for (lv = 0; lv < levels; lv++) {
                u8 key = pal_key[0] & 0xF0;
                src = src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 4;
                    for (x = 0; x < w; x++) {
                        u8 raw = (x & 1) ? ((*src++ & 0xF) * 16) : (*src & 0xF0);
                        u32 out = raw;
                        u8 *p = &dst[x ^ swiz];
                        if (out != key) {
                            out |= 0xF;
                        }
                        *p = out;
                    }
                    for (; x < stride; x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += stride;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 7) & ~7;
            }
        } else {
            stride = (w + 15) & ~15;
            for (lv = 0; lv < levels; lv++) {
                src = src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    u8 swiz = (y & 1) * 4;
                    for (x = 0; x < ((w + 1) >> 1); x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; x < (stride >> 1); x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += stride >> 1;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 15) & ~15;
            }
        }
        break;

    case 0:
        stride = (w + 15) & ~15;
        if (((u32)dst & 7) == 0) {
            for (lv = 0; lv < levels; lv++) {
                dst = func_8001ea50(dst, src_ptrs[lv], w, stride, h);
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 15) & ~15;
            }
        } else {
            for (lv = 0; lv < levels; lv++) {
                src = src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 4;
                    for (x = 0; x < ((w + 1) >> 1); x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; x < (stride >> 1); x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += stride >> 1;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 15) & ~15;
            }
        }
        break;

    case 5:
        if (flags & 0x8000) {
            stride = (w + 3) & ~3;
            for (lv = 0; lv < levels; lv++) {
                src = src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 *p = dst + (x ^ swiz) * 2;
                        p[0] = *src++;
                        p[1] = *src++;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 2;
                        *(u16 *)(dst + off) = 0;
                    }
                    dst += stride * 2;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 3) & ~3;
            }
        } else if (flags & 0x4000) {
            u8 key;
            stride = (w + 3) & ~3;
            key = pal_key[0];
            for (lv = 0; lv < levels; lv++) {
                src = src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 *p = dst + (x ^ swiz) * 2;
                        p[0] = *src;
                        p[1] = (key != *src) ? 0xFF : 0;
                        src++;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 2;
                        *(u16 *)(dst + off) = 0;
                    }
                    dst += stride * 2;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 3) & ~3;
            }
        } else {
            stride = (w + 7) & ~7;
            for (lv = 0; lv < levels; lv++) {
                src = src_ptrs[lv];
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 4;
                    for (x = 0; x < w; x++) {
                        dst[x ^ swiz] = *src++;
                    }
                    for (; x < stride; x++) {
                        dst[x ^ swiz] = 0;
                    }
                    dst += stride;
                }
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 7) & ~7;
            }
        }
        break;

    case 1:
        stride = (w + 7) & ~7;
        for (lv = 0; lv < levels; lv++) {
            src = src_ptrs[lv];
            for (y = 0; y < h; y++) {
                s32 swiz = (y & 1) * 4;
                for (x = 0; x < w; x++) {
                    dst[x ^ swiz] = *src++;
                }
                for (; x < stride; x++) {
                    dst[x ^ swiz] = 0;
                }
                dst += stride;
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 7) & ~7;
        }
        break;

    case 2:
        stride = (w + 3) & ~3;
        for (lv = 0; lv < levels; lv++) {
            src = src_ptrs[lv];
            if (flags & 0x8000) {
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 2;
                    for (x = 0; x < w;) {
                        u16 *p = (u16 *)(dst + (x ^ swiz) * 2);
                        u8 b0;
                        u8 b1;
                        x++;
                        b0 = src[0];
                        b1 = src[1];
                        src += 2;
                        last16 = (b0 >> 7) | ((b0 << 9) | (b1 << 1));
                        *p = last16;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 2;
                        *(u16 *)(dst + off) = last16;
                    }
                    dst += stride * 2;
                }
            } else if (flags & 0x4000) {
                u16 key16 = ((pal_key[0] << 8) & 0xF800) | ((pal_key[1] << 3) & 0x7C0) | ((pal_key[2] >> 2) & 0x3E);
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 b0 = src[0];
                        u8 b1 = src[1];
                        u16 *p;
                        last16 = (b0 << 9) | (b1 << 1);
                        p = (u16 *)(dst + (x ^ swiz) * 2);
                        if (last16 != key16) {
                            *p = last16 | 1;
                        } else {
                            *p = last16;
                        }
                        src += 2;
                    }
                    if (last16 != key16) {
                        last16 |= 1;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 2;
                        *(u16 *)(dst + off) = last16;
                    }
                    dst += stride * 2;
                }
            } else {
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 2;
                    for (x = 0; x < w;) {
                        u16 *p = (u16 *)(dst + (x ^ swiz) * 2);
                        u8 b0;
                        u8 b1;
                        x++;
                        b0 = src[0];
                        b1 = src[1];
                        last16 = (b0 << 9) | (b1 << 1) | 1;
                        *p = last16;
                        src += 2;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 2;
                        *(u16 *)(dst + off) = last16;
                    }
                    dst += stride * 2;
                }
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 3) & ~3;
        }
        break;

    case 3:
        stride = (w + 3) & ~3;
        for (lv = 0; lv < levels; lv++) {
            src = src_ptrs[lv];
            if (flags & 0x8000) {
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 *p = dst + (x ^ swiz) * 4;
                        p[0] = *src++;
                        p[1] = *src++;
                        p[2] = *src++;
                        p[3] = *src++;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 4;
                        *(u32 *)(dst + off) = 0;
                    }
                    dst += stride * 4;
                }
            } else if (flags & 0x4000) {
                u8 k0 = pal_key[0];
                u8 k1 = pal_key[1];
                u8 k2 = pal_key[2];
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 *p;
                        u8 *p3;
                        u8 b0 = *src++;
                        p = dst + (x ^ swiz) * 4;
                        p[0] = b0;
                        p[1] = *src++;
                        p[2] = *src++;
                        p3 = p + 3;
                        *p3 = (src[0] == k0 && src[1] == k1 && src[2] == k2) ? 0 : 0xFF;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 4;
                        *(u32 *)(dst + off) = 0;
                    }
                    dst += stride * 4;
                }
            } else {
                for (y = 0; y < h; y++) {
                    s32 swiz = (y & 1) * 2;
                    for (x = 0; x < w; x++) {
                        u8 *p = dst + (x ^ swiz) * 4;
                        p[0] = *src++;
                        p[1] = *src++;
                        p[2] = *src++;
                        p[3] = 0xFF;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 4;
                        *(u32 *)(dst + off) = 0xFF;
                    }
                    dst += stride * 4;
                }
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 3) & ~3;
        }
        break;
    }

    return dst;
}
