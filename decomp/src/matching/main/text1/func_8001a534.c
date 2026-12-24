typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u16 flags;
    u8 levels;
    u8 pad_03[5];
    u16 w;
    u16 h;
    u16 pad_0c;
    u16 pal_id;
} TexRec;

extern Gfx *func_80008338(void);
extern Gfx *D_80107fc4;
extern u32 *D_8011aafc;

#define DL_CHECK(cur) \
    if ((cur) >= D_80107fc4) { \
        (cur)->w0 = 0xB5000000; \
        (cur)->w1 = 0; \
        (cur) = func_80008338(); \
    }

#define EMIT_GFX(cur, hi, lo) \
    { \
        DL_CHECK(cur); \
        { \
            Gfx *_g = (cur)++; \
            _g->w0 = (hi); \
            _g->w1 = (lo); \
        } \
    }

#define EMIT_LOADBLOCK(cur, cnt_expr) \
    { \
        DL_CHECK(cur); \
        { \
            Gfx *_g = (cur)++; \
            s32 _c; \
            _g->w0 = 0xF3000000; \
            _c = (cnt_expr); \
            if (_c >= 0x800) { \
                _c = 0x7FF; \
            } \
            _g->w1 = ((_c & 0xFFF) << 12) | 0x07000000; \
        } \
    }

Gfx *func_8001a534(Gfx *cur, TexRec *rec, u8 shift, u8 startLvl, u8 loadPal, u16 *pTmem, u32 *pTexOff) {
    u16 w_orig;
    u16 tmem;
    u32 tex_off;
    u8 clamp_s;
    u8 mask_s;
    u8 clamp_t;
    u8 mask_t;
    u32 lvl;
    u16 w;
    u16 h;

    tex_off = *pTexOff;
    tmem = *pTmem;

    if (rec->flags & 0x200) {
        lvl = ((s32)rec->w >> shift) - 1;
        mask_s = 0;
        while (lvl != 0) {
            lvl >>= 1;
            mask_s++;
        }
        clamp_s = (rec->flags >> 7) & 1;
    } else {
        clamp_s = 0;
        mask_s = 0;
    }

    if (rec->flags & 0x100) {
        lvl = ((s32)rec->h >> shift) - 1;
        mask_t = 0;
        while (lvl != 0) {
            lvl >>= 1;
            mask_t++;
        }
        clamp_t = (rec->flags >> 6) & 1;
    } else {
        clamp_t = 0;
        mask_t = 0;
    }

    if (startLvl != 0) {
        if (rec->flags & 0x800) {
            goto case5_body;
        }
        if (rec->flags & 0x400) {
            goto case6_body;
        }
    }

    switch (rec->flags & 0x1F) {
        case 1:
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xE6000000, 0);
                EMIT_GFX(cur, 0xFD100000, D_8011aafc[rec->pal_id]);
                EMIT_GFX(cur, 0xE8000000, 0);
                EMIT_GFX(cur, 0xF50001F0, 0x07000000);
                EMIT_GFX(cur, 0xF0000000, 0x0703C000);
                EMIT_GFX(cur, 0xE7000000, 0);
                EMIT_GFX(cur, 0xBA000E02, 0x8000);
            }
            w = (((s32)rec->w >> shift) + 15) & 0xFFF0;
            h = (s32)rec->h >> shift;
            w_orig = (s32)rec->w >> shift;
            lvl = startLvl;
            if (lvl < (u32)(rec->levels + startLvl)) {
                do {
                    EMIT_GFX(cur, 0xE6000000, 0);
                    EMIT_GFX(cur, 0xFD500000, tex_off);
                    EMIT_GFX(cur, 0xF5500000 | (tmem & 0x1FF), 0x07080200);
                    EMIT_LOADBLOCK(cur, ((s32)(w * h) >> 2) - 1);
                    EMIT_GFX(cur, 0xE7000000, 0);
                    EMIT_GFX(cur,
                        0xF5400000 | (((w >> 4) & 0x1FF) << 9) | (tmem & 0x1FF),
                        ((lvl & 7) << 24) | 0xF00000 | (clamp_t << 18) | ((mask_t & 0xF) << 14) | ((shift & 0xF) << 10) | (clamp_s << 8) | ((mask_s & 0xF) << 4) | (shift & 0xF));
                    EMIT_GFX(cur, 0xF2000000,
                        ((lvl & 7) << 24) | ((((w_orig - 1) * 4) & 0xFFF) << 12) | (((h - 1) * 4) & 0xFFF));
                    tex_off += (s32)(w * h) >> 1;
                    tmem += (s32)(w * h) >> 4;
                    w = ((w >> 1) + 15) & 0xFFF0;
                    h >>= 1;
                    w_orig >>= 1;
                    mask_t--;
                    lvl++;
                    mask_s--;
                    shift++;
                } while (lvl < (u32)(rec->levels + startLvl));
            }
            break;

        case 5:
        case5_body:
            h = (s32)rec->h >> shift;
            if ((rec->flags & 0xC000) && !(rec->flags & 0x2000)) {
                w = (((s32)rec->w >> shift) + 7) & 0xFFF8;
                lvl = startLvl;
                if (lvl < (u32)(rec->levels + startLvl)) {
                    do {
                        EMIT_GFX(cur, 0xE6000000, 0);
                        EMIT_GFX(cur, 0xF5700000 | (tmem & 0x1FF), 0x07080200);
                        EMIT_GFX(cur, 0xFD700000, tex_off);
                        EMIT_LOADBLOCK(cur, ((s32)(w * h) >> 1) - 1);
                        EMIT_GFX(cur,
                            0xF5680000 | (((w >> 3) & 0x1FF) << 9) | (tmem & 0x1FF),
                            ((lvl & 7) << 24) | (clamp_t << 18) | ((mask_t & 0xF) << 14) | ((shift & 0xF) << 10) | (clamp_s << 8) | ((mask_s & 0xF) << 4) | (shift & 0xF));
                        EMIT_GFX(cur, 0xF2000000,
                            ((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12) | (((h - 1) * 4) & 0xFFF));
                        tex_off += w * h;
                        tmem += (s32)(w * h) >> 3;
                        w = ((w >> 1) + 7) & 0xFFF8;
                        h >>= 1;
                        mask_t--;
                        lvl++;
                        mask_s--;
                        shift++;
                    } while (lvl < (u32)(rec->levels + startLvl));
                }
            } else {
                w = (((s32)rec->w >> shift) + 15) & 0xFFF0;
                lvl = startLvl;
                if (lvl < (u32)(rec->levels + startLvl)) {
                    do {
                        EMIT_GFX(cur, 0xE6000000, 0);
                        EMIT_GFX(cur, 0xFD900000, tex_off);
                        EMIT_GFX(cur, 0xF5900000 | (tmem & 0x1FF), 0x07080200);
                        EMIT_LOADBLOCK(cur, ((s32)(w * h) >> 2) - 1);
                        EMIT_GFX(cur, 0xE7000000, 0);
                        EMIT_GFX(cur,
                            0xF5800000 | (((w >> 4) & 0x1FF) << 9) | (tmem & 0x1FF),
                            ((lvl & 7) << 24) | (clamp_t << 18) | ((mask_t & 0xF) << 14) | ((shift & 0xF) << 10) | (clamp_s << 8) | ((mask_s & 0xF) << 4) | (shift & 0xF));
                        EMIT_GFX(cur, 0xF2000000,
                            ((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12) | (((h - 1) * 4) & 0xFFF));
                        tex_off += (s32)(w * h) >> 1;
                        tmem += (s32)(w * h) >> 4;
                        w = ((w >> 1) + 15) & 0xFFF0;
                        h >>= 1;
                        mask_t--;
                        lvl++;
                        mask_s--;
                        shift++;
                    } while (lvl < (u32)(rec->levels + startLvl));
                }
            }
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xBA000E02, 0);
            }
            break;

        case 2:
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xE6000000, 0);
                EMIT_GFX(cur, 0xFD100000, D_8011aafc[rec->pal_id]);
                EMIT_GFX(cur, 0xE8000000, 0);
                EMIT_GFX(cur, 0xF5000100, 0x07000000);
                EMIT_GFX(cur, 0xF0000000, 0x073FC000);
                EMIT_GFX(cur, 0xBA000E02, 0x8000);
            }
            w = (((s32)rec->w >> shift) + 7) & 0xFFF8;
            h = (s32)rec->h >> shift;
            lvl = startLvl;
            if (lvl < (u32)(rec->levels + startLvl)) {
                do {
                    EMIT_GFX(cur, 0xE6000000, 0);
                    EMIT_GFX(cur, 0xF5500000 | (tmem & 0x1FF), 0x07080200);
                    EMIT_GFX(cur, 0xFD500000, tex_off);
                    EMIT_LOADBLOCK(cur, ((s32)(w * h) >> 1) - 1);
                    EMIT_GFX(cur,
                        0xF5480000 | (((w >> 3) & 0x1FF) << 9) | (tmem & 0x1FF),
                        ((lvl & 7) << 24) | (clamp_t << 18) | ((mask_t & 0xF) << 14) | ((shift & 0xF) << 10) | (clamp_s << 8) | ((mask_s & 0xF) << 4) | (shift & 0xF));
                    EMIT_GFX(cur, 0xF2000000,
                        ((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12) | (((h - 1) * 4) & 0xFFF));
                    tex_off += w * h;
                    tmem += (s32)(w * h) >> 3;
                    w = ((w >> 1) + 7) & 0xFFF8;
                    h >>= 1;
                    mask_t--;
                    lvl++;
                    mask_s--;
                    shift++;
                } while (lvl < (u32)(rec->levels + startLvl));
            }
            break;

        case 6:
        case6_body:
            h = (s32)rec->h >> shift;
            if ((rec->flags & 0xC000) && !(rec->flags & 0x2000)) {
                w = (((s32)rec->w >> shift) + 3) & 0xFFFC;
                for (lvl = startLvl; lvl < (u32)(rec->levels + startLvl); lvl++) {
                    EMIT_GFX(cur, 0xE6000000, 0);
                    EMIT_GFX(cur, 0xF5700000 | (tmem & 0x1FF), 0x07080200);
                    EMIT_GFX(cur, 0xFD700000, tex_off);
                    EMIT_LOADBLOCK(cur, (w * h) - 1);
                    EMIT_GFX(cur,
                        0xF5700000 | (((w >> 2) & 0x1FF) << 9) | (tmem & 0x1FF),
                        ((lvl & 7) << 24) | (clamp_t << 18) | ((mask_t & 0xF) << 14) | ((shift & 0xF) << 10) | (clamp_s << 8) | ((mask_s & 0xF) << 4) | (shift & 0xF));
                    EMIT_GFX(cur, 0xF2000000,
                        ((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12) | (((h - 1) * 4) & 0xFFF));
                    tex_off += w * h * 2;
                    tmem += (s32)(w * h) >> 2;
                    w = ((w >> 1) + 3) & 0xFFFC;
                    h >>= 1;
                    mask_s--;
                    mask_t--;
                }
            } else {
                w = (((s32)rec->w >> shift) + 7) & 0xFFF8;
                lvl = startLvl;
                if (lvl < (u32)(rec->levels + startLvl)) {
                    do {
                        EMIT_GFX(cur, 0xE6000000, 0);
                        EMIT_GFX(cur, 0xF5900000 | (tmem & 0x1FF), 0x07080200);
                        EMIT_GFX(cur, 0xFD900000, tex_off);
                        EMIT_LOADBLOCK(cur, ((s32)(w * h) >> 1) - 1);
                        EMIT_GFX(cur,
                            0xF5880000 | (((w >> 3) & 0x1FF) << 9) | (tmem & 0x1FF),
                            ((lvl & 7) << 24) | (clamp_t << 18) | ((mask_t & 0xF) << 14) | ((shift & 0xF) << 10) | (clamp_s << 8) | ((mask_s & 0xF) << 4) | (shift & 0xF));
                        EMIT_GFX(cur, 0xF2000000,
                            ((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12) | (((h - 1) * 4) & 0xFFF));
                        tex_off += w * h;
                        tmem += (s32)(w * h) >> 3;
                        w = ((w >> 1) + 7) & 0xFFF8;
                        h >>= 1;
                        mask_t--;
                        lvl++;
                        mask_s--;
                        shift++;
                    } while (lvl < (u32)(rec->levels + startLvl));
                }
            }
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xBA000E02, 0);
            }
            break;

        case 3:
            w = (((s32)rec->w >> shift) + 3) & 0xFFFC;
            h = (s32)rec->h >> shift;
            lvl = startLvl;
            if (lvl < (u32)(rec->levels + startLvl)) {
                do {
                    EMIT_GFX(cur, 0xE6000000, 0);
                    EMIT_GFX(cur, 0xF5100000 | (tmem & 0x1FF), 0x07080200);
                    EMIT_GFX(cur, 0xFD100000, tex_off);
                    EMIT_LOADBLOCK(cur, (w * h) - 1);
                    EMIT_GFX(cur,
                        0xF5100000 | (((w >> 2) & 0x1FF) << 9) | (tmem & 0x1FF),
                        ((lvl & 7) << 24) | (clamp_t << 18) | ((mask_t & 0xF) << 14) | ((shift & 0xF) << 10) | (clamp_s << 8) | ((mask_s & 0xF) << 4) | (shift & 0xF));
                    EMIT_GFX(cur, 0xF2000000,
                        ((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12) | (((h - 1) * 4) & 0xFFF));
                    tex_off += w * h * 2;
                    tmem += (s32)(w * h) >> 2;
                    w = ((w >> 1) + 3) & 0xFFFC;
                    h >>= 1;
                    mask_t--;
                    lvl++;
                    mask_s--;
                    shift++;
                } while (lvl < (u32)(rec->levels + startLvl));
            }
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xBA000E02, 0);
            }
            break;

        case 4:
            w = (((s32)rec->w >> shift) + 3) & 0xFFFC;
            h = (s32)rec->h >> shift;
            lvl = startLvl;
            if (lvl < (u32)(rec->levels + startLvl)) {
                do {
                    EMIT_GFX(cur, 0xE6000000, 0);
                    EMIT_GFX(cur, 0xF5180000 | (tmem & 0x1FF), 0x07080200);
                    EMIT_GFX(cur, 0xFD180000, tex_off);
                    EMIT_LOADBLOCK(cur, (w * h) - 1);
                    EMIT_GFX(cur,
                        0xF5180000 | (((w >> 2) & 0x1FF) << 9) | (tmem & 0x1FF),
                        ((lvl & 7) << 24) | (clamp_t << 18) | ((mask_t & 0xF) << 14) | ((shift & 0xF) << 10) | (clamp_s << 8) | ((mask_s & 0xF) << 4) | (shift & 0xF));
                    EMIT_GFX(cur, 0xF2000000,
                        ((lvl & 7) << 24) | ((((w - 1) * 4) & 0xFFF) << 12) | (((h - 1) * 4) & 0xFFF));
                    tex_off += w * h * 2;
                    tmem += (s32)(w * h) >> 2;
                    w = ((w >> 1) + 3) & 0xFFFC;
                    h >>= 1;
                    mask_t--;
                    lvl++;
                    mask_s--;
                    shift++;
                } while (lvl < (u32)(rec->levels + startLvl));
            }
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xBA000E02, 0);
            }
            break;
    }

    *pTmem = tmem;
    *pTexOff = tex_off;
    return cur;
}
