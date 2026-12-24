typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef int s32;

typedef struct {
    u8 pad0[0x19];
    u8 triple_buf;
    u8 pad1a[0x12];
    u32 f2c;
    u32 f30;
    u32 f34;
    u32 f38;
    u8 pad3c[8];
    u32 flags;
} BootCfg;

extern u32 osMemSize;
extern BootCfg *D_801018a0;
extern u32 D_80107fc8[4];
extern u32 D_80107fd8;
extern u32 D_80107fdc;
extern u32 D_80107fe0;
extern u32 D_80107fe4;
extern u32 D_80107fe8;

s32 func_800015b8(u32 *out_hi, u32 *out_lo, s16 w, s16 h, s16 bpp, u8 has_zbuf) {
    u32 fb_sz;
    u32 zb_sz;
    u32 s0_sz;
    u32 s1_sz;
    u32 s2_sz;
    u32 s3_sz;
    u32 top;
    u32 gap_ptr;
    u32 gap_sz;
    u32 cur;

    if (bpp >= 24) {
        fb_sz = (w * h) * 4;
    } else {
        fb_sz = (w * h) * 2;
    }
    if (has_zbuf) {
        zb_sz = (w * h) * 2;
    } else {
        zb_sz = 0;
    }
    zb_sz = (zb_sz + 0x3F) & ~0x3F;
    fb_sz = (fb_sz + 0x3F) & ~0x3F;
    s0_sz = D_801018a0->f2c << 6;
    s1_sz = (D_801018a0->f30 + 0xF) & ~0xF;
    s2_sz = (D_801018a0->f34 + 0xF) & ~0xF;
    s3_sz = (D_801018a0->f38 + 0xF) & ~0xF;

    if (D_801018a0->flags & 0x2000) {
        top = 0x80400000;
    } else {
        top = osMemSize | 0x80000000;
    }
    D_80107fc8[3] = top - zb_sz;
    if ((D_801018a0->flags & 0x400) || zb_sz == 0) {
        D_80107fc8[0] = (top - zb_sz) - fb_sz;
        gap_sz = 0;
        gap_ptr = 0;
    } else {
        u32 tmp = fb_sz + 0x100000;
        D_80107fc8[0] = top - tmp;
        gap_sz = 0x100000 - zb_sz;
        gap_ptr = top - 0x100000;
    }
    D_80107fc8[1] = D_80107fc8[0] - fb_sz;
    if (D_801018a0->triple_buf != 0) {
        D_80107fc8[2] = D_80107fc8[1] - fb_sz;
    } else {
        D_80107fc8[2] = 0;
    }
    if (D_801018a0->flags & 0x80) {
        cur = D_80107fc8[0];
    } else if (D_80107fc8[2] != 0) {
        cur = D_80107fc8[2];
    } else {
        cur = D_80107fc8[1];
    }

    if (gap_sz > s0_sz) {
        D_80107fe0 = gap_ptr;
        gap_ptr += s0_sz;
        gap_sz -= s0_sz;
    } else {
        cur -= s0_sz;
        D_80107fe0 = cur;
    }
    if (gap_sz > s0_sz) {
        D_80107fe4 = gap_ptr;
        gap_ptr += s0_sz;
        gap_sz -= s0_sz;
    } else {
        cur -= s0_sz;
        D_80107fe4 = cur;
    }
    if (gap_sz > s1_sz) {
        D_80107fd8 = gap_ptr;
        gap_ptr += s1_sz;
        gap_sz -= s1_sz;
    } else {
        cur -= s1_sz;
        D_80107fd8 = cur;
    }
    if (gap_sz > s3_sz) {
        D_80107fe8 = gap_ptr;
        gap_ptr += s3_sz;
        gap_sz -= s3_sz;
    } else {
        cur -= s3_sz;
        D_80107fe8 = cur;
    }
    if (gap_sz > s2_sz) {
        D_80107fdc = gap_ptr;
        gap_ptr += s2_sz;
    } else {
        cur -= s2_sz;
        D_80107fdc = cur;
    }

    if (gap_ptr != 0) {
        out_hi[0] = cur;
        out_hi[1] = gap_ptr - cur;
        return 1;
    }
    *out_lo = cur;
    return 0;
}
