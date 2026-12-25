/* Merged Pure-C TU: main/gfx/coldtbl_tex (46 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef struct {
    u16 f0;
    u8 pad2[0x22];
} Elem24;
typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
} StructC430;
typedef struct {
    u16 f0;
    u8 pad2[0xA];
    u16 size;
    u16 pal;
    u8 *ptr;
    u8 pad14[0x10];
} Elem24_u4;
typedef struct {
    u8 r, g, b, a;
} ColorRGBA;
typedef struct {
    u16 flags;
    u8 mipCount;
    u8 alphaShift;
    ColorRGBA colorKey;
    u16 w;
    u16 h;
    s16 size;
    u16 pal;
    void *ptr;
    char name[16];
} TexEntry;
typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot;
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
typedef struct {
    u16 flags;
    u8 mipCount;
    u8 alphaShift;
    u32 f04;
    u16 w;
    u16 h;
    u16 size;
    u16 pal;
    void *ptr;
    char name[16];
} Elem24_u10;
typedef struct DLNode {
    struct DLNode *next;
    struct DLNode *prev;
    u16 age;
    u16 bucket;
    s32 fC;
    s32 f10;
    s32 block;
} DLNode;
typedef struct Gfx_u13 {
    u32 w0;
    u32 w1;
} Gfx_u13;
typedef struct DLChunk {
    struct DLChunk *next;
} DLChunk;
typedef struct TexCacheNode {
    struct TexCacheNode *next;
    struct TexCacheNode *prev;
    u16 f8;
    u16 tex_id;
    u8 f_c;
    u8 f_d;
    u16 f_e;
    u32 flags;
    DLChunk *chunk;
} TexCacheNode;
typedef struct HalCtx {
    u8 pad0[0x61];
    u8 parity;
} HalCtx;
typedef struct CacheNode {
    struct CacheNode *next;
    struct CacheNode *prev;
    u16 age;
    u16 padA;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 padF;
    u32 f10;
    s32 f14;
} CacheNode;
typedef struct {
    u32 w0;
    u32 w1;
} GfxCmd;
typedef struct MatSlot_u15 {
    u16 flags;
    u16 idx;
} MatSlot_u15;
typedef struct {
    f32 scaleU;
    f32 scaleV;
    s32 unkC;
    s8 unk10;
    u8 pad11[3];
} MatProps;
typedef struct {
    u16 flags;
    u16 texture;
    MatProps props;
    char name[16];
} HalMaterial;
typedef struct {
    u8 pad0[0x20];
    void *mip;
    void *palette;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 alphaPlaneShift;
    u16 flags;
    u32 colourKey;
} HalTexInfo;
typedef struct {
    u16 flags;
    u16 texture;
} MatSlot_u16;
typedef struct {
    u16 flags;
    u16 texture;
} MatSlot_u17;
typedef struct {
    u16 f0;
    u8 pad2[6];
    u16 w;
    u16 h;
    u8 padC[0x18];
} Elem24_u17;
typedef struct {
    u8 pad0[0x28];
    s16 width;
    s16 height;
    u8 pad2C[2];
    u16 flags;
} HalTexInfo_u17;
typedef struct {
    u16 flags;
    u16 idx;
} Slot4;
typedef struct {
    u8 pad0[0x14];
    char name[0x10];
} Elem24_u18;
typedef struct {
    u8 pad0[0x7C];
    u16 f7C;
} StructC430_u18;
typedef struct { u8 b[4]; } Bytes4;
typedef struct { u16 f0; u16 f2; Bytes4 f4; u8 pad8[4]; u16 fC; u16 padE; void *f10; u8 pad14[0x10]; } Elem24_u19;
typedef struct { u16 f0; u8 f2; u8 pad3; u16 f4; Bytes4 f6; u8 padA[2]; s32 fC; void *f10; } OutD474;
typedef struct {
    u16 flags;
    s16 texture;
} MatSlot_u20;
typedef struct {
    u16 f0;
    u8 mipCount;
    u8 alphaShift;
    u8 pad4[4];
    u16 w;
    u16 h;
    u16 size;
    u16 pal;
    u8 pad10[0x14];
} Elem24_u20;
typedef struct {
    u16 matIdx;
    u8 ownsBuffer;
    u8 pad3;
    u16 texFlags;
    u8 colourKey[6];
    s32 bufferSize;
} HalTexLock;
typedef struct MatSlot_u22 {
    u16 flags;
    u16 idx;
} MatSlot_u22;
typedef struct HalCtx_u25 {
    u8 pad[0x7C];
    u16 count;
} HalCtx_u25;
typedef struct TexSlot {
    u16 flags;
    u16 idx;
} TexSlot;
typedef struct { u16 f0; u16 f2; Bytes4 f4; u8 pad8[4]; u16 fC; u16 padE; s32 f10; u8 pad14[0x10]; } Elem24_u27;
typedef struct { u16 f0; u8 f2; u8 pad3; u16 f4; Bytes4 f6; u8 padA[2]; s32 fC; s32 f10; } OutD474_u27;
typedef struct {
    u16 f0;
    u8 f2;
    u8 pad3[9];
    s32 fC;
    void *f10;
} OutD474_u28;
typedef struct M2cAutoStruct_func_8001d82c_var_s0 { void *f_0x0; void **f_0x4; u8 pad_0[0xC]; s32 f_0x14; } M2cAutoStruct_func_8001d82c_var_s0;
typedef struct M2cAutoElem_func_8001d82c_D_8011ab00 { void *f_0x0; } M2cAutoElem_func_8001d82c_D_8011ab00;
typedef struct CacheNode_u41 {
    struct CacheNode_u41 *next;
    struct CacheNode_u41 *prev;
    u16 age;
    u16 padA;
    u8 padC[8];
    s32 f14;
} CacheNode_u41;
typedef struct DLNode_u42 {
    struct DLNode_u42 *next;
    struct DLNode_u42 *prev;
    u16 age;
    u16 bucket;
    u8 fC;
    u8 fD;
    u8 fE;
    u8 fF;
    s32 f10;
} DLNode_u42;

extern u16 inst_rec_count;
extern u16 palette_entry_count_h;
extern Gfx pair_table[];
extern u8 tex_subdl_cmd_writer_table[];
extern u8 dl_tex_blend_mode;
extern u8 tex_state_id_edc;
extern u8 g_dl_frame_parity;
extern DLChunk **g_dl_lane_tail_ptr_slots;
extern DLChunk *g_dl_parity_chunk_tails[2];
extern char (*g_dl_mat_name_table)[16];
extern MatProps *g_dl_mat_props_table;

extern void *heap_alloc(s32, s32);
extern u8 *coldtbl_SwizzleTexAsm(u8 *, u8 *, u32, u32, u32);
extern void record_name_field_copy(char *, char *, s32);
extern void memcpy(void *, void *, s32);
s32 coldtbl_bucket_flush_all(u16 arg0);

void coldtbl_init(u16 arg0, u16 arg1) {
    extern s32 ci_palette_rewind_cur;
    extern s32 texel_rewind_cur;
    extern StructC430 coldtbl_ptr;
    extern void **palette_table;
    extern void **inst_entry_ptrs;
    extern Elem24 *inst_rec_tbl;

    s32 i;

    inst_rec_count = arg0;
    palette_entry_count_h = arg1;
    inst_rec_tbl = heap_alloc(inst_rec_count * sizeof(Elem24), 0);
    palette_table = heap_alloc(palette_entry_count_h * 4, 0);
    inst_entry_ptrs = heap_alloc(inst_rec_count * 4, 0);
    for (i = 0; i < inst_rec_count; i++) {
        inst_rec_tbl[i].f0 = 0;
    }
    for (i = 0; i < palette_entry_count_h; i++) {
        palette_table[i] = NULL;
    }
    texel_rewind_cur = coldtbl_ptr.f18;
    ci_palette_rewind_cur = coldtbl_ptr.f1C;
}

u16 *texture_rec_fill_from_format(u16 *dst, u16 flags, u8 *src, u16 count_u, u8 *key) {
    s16 count = (s16)count_u;
    s16 i;
    if (flags & 0x8000) {
        for (i = 0; i < count; i++, dst++, src += 4) {
            if (src[3] != 0) {
                *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E) | 1;
            } else {
                *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E);
            }
        }
    } else if (flags & 0x4000) {
        u8 kr = key[0];
        u8 kg = key[1];
        u8 kb = key[2];
        for (i = 0; i < count; i++, dst++, src += 3) {
            if (kr != src[0] || kg != src[1] || kb != src[2]) {
                *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E) | 1;
            } else {
                *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | (u8)((kb >> 2) & 0x003E);
            }
        }
    } else {
        for (i = 0; i < count; i++, dst++, src += 3) {
            *dst = ((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E) | 1;
        }
    }
    return dst;
}

u16 tex_palette_alloc_or_update(u16 arg0, void *arg1, u16 arg2, s32 arg3) {
    extern u8 *ci_palette_rewind_cur;
    extern u8 **palette_table;

    s16 count;

    switch (arg2 & 0xF) {
    case 0:
        count = 0x10;
        break;
    case 1:
        count = 0x100;
        break;
    default:
        return 0xFFFF;
    }
    if (((u32)arg1 & 0xFF000000U) != 0x80000000U) {
        return (u16)(u32)arg1;
    }
    if (arg0 == 0xFFFF) {
        for (arg0 = 0; arg0 < palette_entry_count_h; arg0++) {
            if (palette_table[arg0] == NULL) {
                break;
            }
        }
        if (arg0 == palette_entry_count_h) {
            return 0xFFFF;
        }
        ci_palette_rewind_cur -= count * 2;
        palette_table[arg0] = ci_palette_rewind_cur;
        texture_rec_fill_from_format(ci_palette_rewind_cur, arg2, arg1, count, arg3);
    } else {
        texture_rec_fill_from_format(palette_table[arg0], arg2, arg1, count, arg3);
    }
    return arg0;
}

void tex_palette_free_compact(u16 arg0, s32 arg1) {
    extern u32 *ci_palette_rewind_cur;
    extern u32 **palette_table;

    u32 count;
    u32 *base;
    u32 *src;
    u32 *dst;
    u16 i;

    count = 0x100;
    if ((arg1 & 0x1F) == 1) {
        count = 0x10;
    }
    base = palette_table[arg0];
    src = base;
    dst = (u32 *)((u8 *)base + (count * 2));
    while (src != ci_palette_rewind_cur) {
        src--;
        dst--;
        *dst = *src;
    }
    palette_table[arg0] = NULL;
    ci_palette_rewind_cur = (u32 *)((u8 *)ci_palette_rewind_cur + (count * 2));
    for (i = 0; i < palette_entry_count_h; i++) {
        u32 *p = palette_table[i];
        if (p != NULL && p < base) {
            palette_table[i] = (u32 *)((u8 *)p + (count * 2));
        }
    }
}

void hal_TexFree(u16 arg0) {
    extern u8 *texel_rewind_cur;
    extern Elem24_u4 *inst_rec_tbl;

    u8 *dst;
    u8 *src;
    s32 rem;
    s32 i;
    u16 pal;

    coldtbl_bucket_flush_all(arg0);
    src = inst_rec_tbl[arg0].ptr + inst_rec_tbl[arg0].size;
    dst = inst_rec_tbl[arg0].ptr;
    inst_rec_tbl[arg0].f0 = 0;
    rem = texel_rewind_cur - src;
    if (rem != 0) {
        u8 *d = dst;
        i = rem;
        while (i > 0) {
            *(u32 *)d = *(u32 *)src;
            src += 4;
            d += 4;
            i -= 4;
        }
    }
    texel_rewind_cur = inst_rec_tbl[arg0].ptr + rem;
    for (i = 0; i < inst_rec_count; i++) {
        if (inst_rec_tbl[i].f0 != 0 && inst_rec_tbl[i].ptr > inst_rec_tbl[arg0].ptr) {
            inst_rec_tbl[i].ptr -= inst_rec_tbl[arg0].size;
        }
    }
    pal = inst_rec_tbl[arg0].pal;
    if (pal != 0xFFFF) {
        for (i = 0; i < inst_rec_count; i++) {
            if (inst_rec_tbl[i].f0 != 0 && inst_rec_tbl[i].pal == pal) {
                return;
            }
        }
        tex_palette_free_compact(pal, inst_rec_tbl[i].f0);
    }
}

u16 tex_flags_internal_to_hal(u16 arg0) {
    u16 ret;

    switch (arg0 & 0x1F) {
    case 1:
        ret = 0;
        break;
    case 2:
        ret = 1;
        break;
    case 3:
        ret = 2;
        break;
    case 4:
        ret = 3;
        break;
    case 5:
        ret = 4;
        break;
    case 6:
        ret = 5;
        break;
    }
    if (arg0 & 0x8000) ret |= 0x8000;
    if (arg0 & 0x4000) ret |= 0x4000;
    if (arg0 & 0x2000) ret |= 0x2000;
    if (arg0 & 0x1000) ret |= 0x1000;
    if (arg0 & 0x800)  ret |= 0x800;
    if (arg0 & 0x400)  ret |= 0x400;
    if (arg0 & 0x200)  ret |= 0x200;
    if (arg0 & 0x100)  ret |= 0x100;
    if (arg0 & 0x80)   ret |= 0x80;
    if (arg0 & 0x40)   ret |= 0x40;
    return ret;
}

u16 tex_flags_hal_to_internal(u16 arg0) {
    u16 ret;

    switch (arg0 & 0xF) {
    case 4:
        ret = 5;
        break;
    case 0:
        ret = 1;
        break;
    case 5:
        ret = 6;
        break;
    case 1:
        ret = 2;
        break;
    case 2:
        ret = 3;
        break;
    case 3:
        ret = 4;
        break;
    }
    if (arg0 & 0x8000) ret |= 0x8000;
    if (arg0 & 0x4000) ret |= 0x4000;
    if (arg0 & 0x2000) ret |= 0x2000;
    if (arg0 & 0x1000) ret |= 0x1000;
    if (arg0 & 0x800)  ret |= 0x800;
    if (arg0 & 0x400)  ret |= 0x400;
    if (arg0 & 0x200)  ret |= 0x200;
    if (arg0 & 0x100)  ret |= 0x100;
    if (arg0 & 0x80)   ret |= 0x80;
    if (arg0 & 0x40)   ret |= 0x40;
    if (arg0 & 0x20)   ret |= 0x20;
    return ret;
}

u8 *texture_upload_mip_levels_swizzled(u8 *dst, u16 flags, u16 w, u16 h, u8 levels, u8 **src_ptrs, u8 *pal_key) {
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
                dst = coldtbl_SwizzleTexAsm(dst, src_ptrs[lv], w, stride, h);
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

u16 alloc_texture_records(void *mipData, s32 palette, u16 w, u16 h, u16 flags, u8 mipCount, u8 alphaShift, u16 oldTex, ColorRGBA *colorKey, char *name) {
    extern s32 string_compare_max_len_bound(char *, char *, s32);
    extern MatSlot *texmat_table;
    extern s32 texel_rewind_cur;
    extern TexEntry *inst_rec_tbl;

    s32 idx;
    s32 addr;

    if (oldTex == 0xFFFF) {
        for (idx = 0; idx < (s32)inst_rec_count; idx++) {
            if (inst_rec_tbl[idx].flags != 0 && string_compare_max_len_bound(inst_rec_tbl[idx].name, name, 16) == 0) {
                return idx;
            }
        }
        for (idx = 0; idx < (s32)inst_rec_count; idx++) {
            if (inst_rec_tbl[idx].flags == 0) {
                break;
            }
        }
        addr = texel_rewind_cur;
    } else {
        idx = oldTex;
        addr = (s32)inst_rec_tbl[idx].ptr;
    }

    if (idx != inst_rec_count) {
        record_name_field_copy(inst_rec_tbl[idx].name, name, 16);
        inst_rec_tbl[idx].mipCount = mipCount;
        inst_rec_tbl[idx].flags = tex_flags_hal_to_internal(flags);
        inst_rec_tbl[idx].w = w;
        inst_rec_tbl[idx].h = h;
        inst_rec_tbl[idx].alphaShift = alphaShift;
        if (colorKey != NULL) {
            inst_rec_tbl[idx].colorKey = *colorKey;
        }

        if (!(flags & 0x20)) {
            s32 end;
            inst_rec_tbl[idx].ptr = (void *)addr;
            end = texture_upload_mip_levels_swizzled(addr, flags, w, h, mipCount, mipData, colorKey);
            if (flags & 0x800) {
                end = texture_upload_mip_levels_swizzled(end, 4, w >> alphaShift, h >> alphaShift, 1, (u8 *)mipData + 4, NULL);
            } else if (flags & 0x400) {
                end = texture_upload_mip_levels_swizzled(end, 5, w >> alphaShift, h >> alphaShift, 1, (u8 *)mipData + 4, NULL);
            }
            addr = (end + 15) & ~15;
            if (flags & 0x10) {
                switch (flags & 0xF) {
                case 0:
                    addr += 0x20;
                    break;
                case 1:
                    addr += 0x200;
                    break;
                }
            }
            inst_rec_tbl[idx].size = addr - (u16)(u32)inst_rec_tbl[idx].ptr;
            if (oldTex == 0xFFFF) {
                texel_rewind_cur = addr;
                inst_rec_tbl[idx].pal = tex_palette_alloc_or_update(0xFFFF, palette, flags, colorKey);
            } else {
                tex_palette_alloc_or_update(inst_rec_tbl[idx].pal, palette, flags, colorKey);
            }
        } else {
            TexEntry *ref = (TexEntry *)((texmat_table[*((u16 *)mipData + 1)].texIdx * 0x24) + (u32)inst_rec_tbl);
            inst_rec_tbl[idx].ptr = ref->ptr;
            inst_rec_tbl[idx].size = ref->size;
            inst_rec_tbl[idx].pal = ref->pal;
        }
        return idx;
    }
    return 0xFFFF;
}

#define DL_CHECK(cur) \
    if ((cur) >= dl_capacity_watermark) { \
        (cur)->w0 = 0xB5000000; \
        (cur)->w1 = 0; \
        (cur) = dl_chunk_new(); \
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
Gfx *tex_subdl_emitter(Gfx *cur, TexRec *rec, u8 shift, u8 startLvl, u8 loadPal, u16 *pTmem, u32 *pTexOff) {
    extern Gfx *dl_chunk_new(void);
    extern Gfx *dl_capacity_watermark;
    extern u32 *palette_table;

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
                EMIT_GFX(cur, 0xFD100000, palette_table[rec->pal_id]);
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
                EMIT_GFX(cur, 0xFD100000, palette_table[rec->pal_id]);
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

#undef DL_CHECK
#define DL_CHECK(dl) \
    if ((dl) >= dl_capacity_watermark) { \
        (dl)->w0 = 0xB5000000; \
        (dl)->w1 = 0; \
        (dl) = dl_chunk_new(); \
    }
Gfx *tex_subdl_cmd_writer(Gfx *dl, u16 texIdx, u32 modeFlags, u8 *outMode) {
    extern Gfx *dl_chunk_new(void);
    extern Gfx *dl_capacity_watermark;
    extern Elem24_u10 *inst_rec_tbl;

    s16 tmem = 0;
    void *ptr;
    Elem24_u10 *tex = &inst_rec_tbl[texIdx];
    u16 combIdx;
    u8 m;

    ptr = tex->ptr;
    dl = tex_subdl_emitter(dl, tex, 0, 0, 1, &tmem, &ptr);
    if (tex->flags & 0x1C00) {
        dl = tex_subdl_emitter(dl, tex, tex->alphaShift, 1, 0, &tmem, &ptr);
    }

    DL_CHECK(dl);
    if (tex->mipCount >= 2) {
        Gfx *_g = dl++;
        _g->w0 = 0xBA001001;
        combIdx = 4;
        _g->w1 = 0x10000;
    } else {
        Gfx *_g = dl++;
        _g->w0 = 0xBA001001;
        combIdx = 0;
        _g->w1 = 0;
    }

    if (modeFlags & 1) {
        combIdx |= 1;
    }
    if (tex->flags & 0xA000) {
        combIdx |= 2;
    }
    if (tex->flags & 0xC00) {
        combIdx |= 0x12;
    }
    if (modeFlags & 2) {
        combIdx |= 8;
    }
    if (modeFlags & 4) {
        combIdx |= 0x100;
    }

    DL_CHECK(dl);
    if (tex->flags & 0x4000) {
        Gfx *_g = dl++;
        _g->w0 = 0xB9000002;
        combIdx |= 0x40;
        _g->w1 = 1;
        dl_tex_blend_mode = 1;
    } else {
        Gfx *_g = dl++;
        _g->w0 = 0xB9000002;
        _g->w1 = 0;
        dl_tex_blend_mode = 0;
    }

    m = tex_subdl_cmd_writer_table[combIdx & 0x7F];
    *outMode = m;
    if (tex_state_id_edc & 0x80) {
        combIdx |= 0x80;
    } else {
        tex_state_id_edc = m;
        if ((m & 0x7F) != 2) {
            if (tex->flags & 0x1C00) {
                combIdx |= 0x80;
                tex_state_id_edc = 2;
                *outMode = 2;
            }
        } else {
            combIdx |= 0x80;
        }
    }

    DL_CHECK(dl);
    *dl = pair_table[combIdx];
    dl++;

    DL_CHECK(dl);
    {
        Gfx *_g = dl++;
        _g->w0 = 0xBB000001 | (((tex->mipCount - 1) & 7) << 11);
        _g->w1 = 0;
    }

    if (dl + 2 >= dl_capacity_watermark) {
        dl->w0 = 0xB5000000;
        dl->w1 = 0;
        dl = dl_chunk_new();
    }
    {
        Gfx *_g = dl;
        _g[0].w0 = 0x03820000;
        _g[0].w1 = 0;
        _g[1].w0 = ((((u32)((tex->w - 1) << 9) >> 16) << 16) | ((u32)((tex->h - 1) << 9) >> 16));
        _g[1].w1 = ((((u32)((tex->w - 1) << 9) >> 16) << 16) | ((u32)((tex->h - 1) << 9) >> 16));
        _g[2].w0 = (((u32)((tex->w - 1) << 9) << 16) | (((tex->h - 1) << 9) & 0xFFFF));
        _g[2].w1 = (((u32)((tex->w - 1) << 9) << 16) | (((tex->h - 1) << 9) & 0xFFFF));
        dl += 3;
    }
    return dl;
}

void free_list_pair_push(void) {
    extern DLNode *inst_node_pool_pp;
    extern DLNode *inst_node_freelist_pp;
    extern DLNode **inst_entry_ptrs;

    u32 i;
    for (i = 0; i < inst_rec_count; i++) {
        inst_entry_ptrs[i] = NULL;
    }
    inst_node_freelist_pp = inst_node_pool_pp;
    inst_node_pool_pp[0].prev = NULL;
    for (i = 1; i < 0x200; i++) {
        inst_node_pool_pp[i - 1].next = &inst_node_pool_pp[i];
        inst_node_pool_pp[i].prev = &inst_node_pool_pp[i - 1];
    }
    inst_node_pool_pp[i - 1].next = NULL;
}

s32 coldtbl_reclaim_one(void) {
    extern DLNode *inst_node_freelist_pp;
    extern DLNode **inst_entry_ptrs;

    u32 i;
    DLNode *best = NULL;
    for (i = 0; i < inst_rec_count; i++) {
        DLNode *cur = inst_entry_ptrs[i];
        while (cur != NULL) {
            if (cur->age != 0 && (best == NULL || cur->age >= best->age)) {
                best = cur;
            }
            cur = cur->next;
        }
    }
    if (best != NULL) {
        if (best->prev != NULL) {
            best->prev->next = best->next;
        } else {
            inst_entry_ptrs[best->bucket] = best->next;
        }
        if (best->next != NULL) {
            best->next->prev = best->prev;
        }
        best->prev = NULL;
        best->next = inst_node_freelist_pp;
        if (inst_node_freelist_pp != NULL) {
            inst_node_freelist_pp->prev = best;
        }
        inst_node_freelist_pp = best;
        return best->block;
    }
    return 0;
}

static __inline__ TexCacheNode *alloc_cache_node(u16 tex_id) {
    extern TexCacheNode *inst_node_freelist_pp;
    extern TexCacheNode **inst_entry_ptrs;

    TexCacheNode *n = inst_node_freelist_pp;
    if (n != NULL) {
        inst_node_freelist_pp = n->next;
        if (inst_node_freelist_pp != NULL) {
            inst_node_freelist_pp->prev = NULL;
        }
        n->next = inst_entry_ptrs[tex_id];
        if (n->next != NULL) {
            n->next->prev = n;
        }
        inst_entry_ptrs[tex_id] = n;
    }
    return n;
}

Gfx_u13 *inst_bucket_insert(Gfx_u13 *dl, u16 tex_id, u32 flags) {
    extern Gfx_u13 *dl_chunk_new(void);
    extern void free_list_pair_unlink(void *);
    extern DLChunk **g_dl_lane_head_ptr_slots;
    extern DLChunk *g_dl_parity_chunk_heads[2];
    extern Gfx_u13 *dl_capacity_watermark;
    extern HalCtx coldtbl_ptr;

    DLChunk *saved_tail;
    u16 dummy_e;
    if (g_dl_lane_head_ptr_slots == &g_dl_parity_chunk_heads[g_dl_frame_parity]) {
        TexCacheNode *node = alloc_cache_node(tex_id);
        if (node == NULL) {
            void *blk = coldtbl_reclaim_one();
            if (blk != NULL) {
                free_list_pair_unlink(blk);
                node = alloc_cache_node(tex_id);
            }
        }
        if (node != NULL) {
            Gfx_u13 *saved_end = dl_capacity_watermark;
            Gfx_u13 *sub_start;
            Gfx_u13 *sub_dl;

            g_dl_lane_head_ptr_slots = &node->chunk;
            node->chunk = NULL;
            g_dl_lane_tail_ptr_slots = &saved_tail;
            sub_start = dl_chunk_new();
            sub_dl = tex_subdl_cmd_writer(sub_start, tex_id, flags, &node->f_e);
            if (sub_dl >= dl_capacity_watermark) {
                sub_dl->w0 = 0xB5000000;
                sub_dl->w1 = 0;
                sub_dl = dl_chunk_new();
            }
            sub_dl->w0 = 0xB8000000;
            sub_dl->w1 = 0;

            dl_capacity_watermark = saved_end;
            g_dl_lane_head_ptr_slots = &g_dl_parity_chunk_heads[coldtbl_ptr.parity];
            g_dl_lane_tail_ptr_slots = &g_dl_parity_chunk_tails[coldtbl_ptr.parity];
            node->f_c = tex_state_id_edc;
            node->f8 = 0;
            node->tex_id = tex_id;
            node->f_d = dl_tex_blend_mode;
            node->flags = flags & 7;
            if (dl >= dl_capacity_watermark) {
                dl->w0 = 0xB5000000;
                dl->w1 = 0;
                dl = dl_chunk_new();
            }
            {
                Gfx_u13 *p = dl++;
                p->w0 = 0x06000000;
                p->w1 = (u32)(sub_start - 1);
            }
            return dl;
        }
    }
    return tex_subdl_cmd_writer(dl, tex_id, flags, &dummy_e);
}

GfxCmd *dl_instance_material_state_emit(GfxCmd *arg0, u16 arg1, s32 arg2) {
    extern GfxCmd *dl_chunk_new(void);
    extern s32 g_dl_parity_chunk_heads[1];
    extern GfxCmd *dl_capacity_watermark;
    extern s32 *g_dl_lane_head_ptr_slots;
    extern CacheNode **inst_entry_ptrs;

    CacheNode *node;
    CacheNode *found;

    if (g_dl_lane_head_ptr_slots == &g_dl_parity_chunk_heads[g_dl_frame_parity] && (node = inst_entry_ptrs[arg1]) != NULL) {
        u32 mode = arg2 & 7;
        u32 flag = tex_state_id_edc & 0x80;
        do {
            if (node->f10 == mode) {
                u8 c = node->fC;
                if (((c & 0x7F) == 2 && flag != 0) || (c == node->fE && flag == 0)) {
                    node->age = 0;
                    found = node;
                    goto have_found;
                }
            }
            node = node->next;
        } while (node != NULL);
    }
    found = NULL;
have_found:
    if (found == NULL) {
        arg0 = inst_bucket_insert(arg0, arg1, arg2);
    } else {
        GfxCmd *cmd;
        if (arg0 >= dl_capacity_watermark) {
            arg0->w0 = 0xB5000000;
            arg0->w1 = 0;
            arg0 = dl_chunk_new();
        }
        cmd = arg0++;
        cmd->w0 = 0x06000000;
        cmd->w1 = found->f14 - 8;
        tex_state_id_edc = found->fC;
        dl_tex_blend_mode = found->fD;
    }
    return arg0;
}

u8 hal_MaterialFree(u16 arg0) {
    extern MatSlot_u15 *texmat_table;
    extern u16 g_dl_mat_slot_capacity[1];

    if (arg0 != 0) {
        if (texmat_table[arg0].flags != 0) {
            if (texmat_table[arg0].flags & 1) {
                u16 tex;
                u16 i;
                texmat_table[arg0].flags = 0;
                tex = texmat_table[arg0].idx;
                for (i = 0; i < g_dl_mat_slot_capacity[0]; i++) {
                    if (texmat_table[i].flags != 0 && texmat_table[i].idx == tex) {
                        return 1;
                    }
                }
                hal_TexFree(tex);
            } else {
                texmat_table[arg0].flags = 0;
            }
            return 1;
        }
    }
    return 0;
}

u16 tex_record_alloc_gate(s32 idx, HalMaterial *mat, HalTexInfo *tex, u8 reset, u8 reuseTex) {
    extern MatSlot_u16 *texmat_table;
    extern u16 g_dl_mat_slot_capacity;

    if (idx != g_dl_mat_slot_capacity && idx != 0xFFFF) {
        if (reset) {
            mat->props.unkC = 0;
            mat->props.unk10 = 0;
            mat->flags = 2;
            mat->props.scaleU = 1.0f;
            mat->props.scaleV = 1.0f;
        }
        if (tex != NULL) {
            u16 handle = alloc_texture_records(tex, tex->mip, tex->width, tex->height, tex->flags,
                                       tex->mipCount, tex->alphaPlaneShift,
                                       reuseTex ? texmat_table[idx].texture : 0xFFFF,
                                       &tex->colourKey, tex->palette);
            if (handle == 0xFFFF) {
                return 0xFFFF;
            }
            mat->texture = handle;
            mat->flags |= 1;
        }
        if (g_dl_mat_props_table != NULL) {
            g_dl_mat_props_table[idx] = mat->props;
        }
        if (g_dl_mat_name_table != NULL) {
            record_name_field_copy(g_dl_mat_name_table[idx], mat->name, 16);
        }
        texmat_table[idx].flags = mat->flags;
        texmat_table[idx].texture = mat->texture;
        return idx;
    }
    return 0xFFFF;
}

static __inline__ void get_tex_size(u16 idx, s16 *w, s16 *h) {
    extern MatSlot_u17 *texmat_table;
    extern Elem24_u17 *inst_rec_tbl;

    u16 tid = texmat_table[idx].texture;
    *w = inst_rec_tbl[tid].w;
    *h = inst_rec_tbl[tid].h;
}

static __inline__ s32 check_tex_flags(u16 tid, u16 flags) {
    extern Elem24_u17 *inst_rec_tbl;

    return (tex_flags_internal_to_hal(inst_rec_tbl[tid].f0) == flags);
}

u16 hal_MaterialReload(u16 idx, void *tmpl, HalTexInfo_u17 *tex, u8 reset) {
    extern MatSlot_u17 *texmat_table;

    u16 flags = texmat_table[idx].flags;
    if (flags == 0) {
        return 0xFFFF;
    }
    if (flags & 1) {
        if (tex != NULL) {
            s16 w, h;
            get_tex_size(idx, &w, &h);
            if (w == tex->width && h == tex->height && check_tex_flags(texmat_table[idx].texture, tex->flags)) {
                return tex_record_alloc_gate(idx, tmpl, tex, reset, 1);
            }
        }
    } else if (tex == NULL) {
        return tex_record_alloc_gate(idx, tmpl, NULL, reset, 0);
    }
    if (!hal_MaterialFree(idx)) {
        return 0xFFFF;
    }
    return tex_record_alloc_gate(idx, tmpl, tex, reset, 0);
}

u16 hal_MaterialFind(const char *arg0) {
    extern s32 string_compare_max_len_bound(const char *, const char *, s32);
    extern Slot4 *texmat_table;
    extern StructC430_u18 coldtbl_ptr;
    extern Elem24_u18 *inst_rec_tbl;

    u16 i;

    for (i = 0; i < coldtbl_ptr.f7C; i++) {
        Slot4 *s = (Slot4 *)((u32)(i * 4) + (u32)texmat_table);
        if (s->flags != 0) {
            if (g_dl_mat_name_table != NULL) {
                if (s->flags & 2) {
                    if (string_compare_max_len_bound(g_dl_mat_name_table[i], arg0, 16) == 0) {
                        return i;
                    }
                } else {
                    if (string_compare_max_len_bound(inst_rec_tbl[s->idx].name, arg0, 16) == 0) {
                        return i;
                    }
                }
            } else if (s->flags & 1) {
                if (string_compare_max_len_bound(inst_rec_tbl[s->idx].name, arg0, 16) == 0) {
                    return i;
                }
            }
        }
    }
    return 0xFFFF;
}

s32 hal_TexAnimBeginCopy(u16 arg0, OutD474 *arg1, void **arg2) {
    extern Slot4 *texmat_table;
    extern Elem24_u19 *inst_rec_tbl;

    Slot4 *s = (Slot4 *)((u32)(arg0 * 4) + (u32)texmat_table);
    if (s->flags & 1) {
        u16 idx = s->idx;
        arg1->f0 = arg0;
        arg1->fC = inst_rec_tbl[idx].fC;
        arg1->f10 = inst_rec_tbl[idx].f10;
        arg1->f6 = inst_rec_tbl[idx].f4;
        arg1->f4 = tex_flags_internal_to_hal(inst_rec_tbl[idx].f0);
        if (*arg2 == NULL) {
            *arg2 = heap_alloc(arg1->fC, 0);
            if (*arg2 == NULL) {
                return 0;
            }
            arg1->f2 = 1;
        } else {
            arg1->f2 = 0;
        }
        memcpy(arg2, arg1->f10, arg1->fC);
        return 1;
    }
    return 0;
}

s32 hal_TexAnimConvertFrame(HalTexLock *lock, void **bufPtr, void **mip, void *palette) {
    extern MatSlot_u20 *texmat_table;
    extern Elem24_u20 *inst_rec_tbl;

    void *buf;
    u16 flags;
    s16 tex;
    u8 alphaShift;
    u16 w;
    u16 h;
    void *next;

    if (*bufPtr == NULL) {
        *bufPtr = heap_alloc(lock->bufferSize, 0);
        if (*bufPtr == NULL) {
            return 0;
        }
        lock->ownsBuffer = 1;
    } else {
        lock->ownsBuffer = 0;
    }
    buf = *bufPtr;
    flags = lock->texFlags;
    tex = texmat_table[lock->matIdx].texture;
    alphaShift = inst_rec_tbl[tex].alphaShift;
    w = inst_rec_tbl[tex].w;
    h = inst_rec_tbl[tex].h;
    next = texture_upload_mip_levels_swizzled(buf, flags, w, h, inst_rec_tbl[tex].mipCount, mip, lock->colourKey);
    if (flags & 0x800) {
        texture_upload_mip_levels_swizzled(next, 4, w >> alphaShift, h >> alphaShift, 1, mip + 1, NULL);
    } else if (flags & 0x400) {
        texture_upload_mip_levels_swizzled(next, 5, w >> alphaShift, h >> alphaShift, 1, mip + 1, NULL);
    }
    tex_palette_alloc_or_update(inst_rec_tbl[tex].pal, palette, lock->texFlags, lock->colourKey);
    return 1;
}

s32 hal_PaletteRead(u16 arg0, u8 *arg1, u8 arg2, u8 arg3, u8 arg4) {
    extern u16 **palette_table;

    u16 *base = palette_table[arg0] + arg2;
    s32 i;

    if (arg4 != 0) {
        for (i = 0; i < arg3; i++) {
            u32 c = base[i];
            u32 r = (c >> 11) & 0x1F;
            u32 g = (c >> 6) & 0x1F;
            u32 b = (c >> 1) & 0x1F;
            *arg1++ = (r << 3) | (r >> 2);
            *arg1++ = (g << 3) | (g >> 2);
            *arg1++ = (b << 3) | (b >> 2);
            *arg1++ = (base[i] & 1) ? 0xFF : 0;
        }
    } else {
        for (i = 0; i < arg3; i++) {
            u32 c = base[i];
            u32 r = (c >> 11) & 0x1F;
            u32 g = (c >> 6) & 0x1F;
            u32 b = (c >> 1) & 0x1F;
            *arg1++ = (r << 3) | (r >> 2);
            *arg1++ = (g << 3) | (g >> 2);
            *arg1++ = (b << 3) | (b >> 2);
        }
    }
    return 1;
}

u16 hal_MaterialCreateAuto(s32 arg0, s32 arg1, u8 arg2) {
    extern MatSlot_u22 *texmat_table;
    extern u16 g_dl_mat_slot_capacity;

    s32 i;
    for (i = 0; i < g_dl_mat_slot_capacity && texmat_table[i].flags != 0; i++) {
    }
    return tex_record_alloc_gate(i, arg0, arg1, arg2, 0);
}

u16 hal_PaletteCreate(s32 arg0, u8 arg1, u8 arg2, s32 arg3) {
    u16 flags = 0;
    if (arg1 != 0x10) {
        flags = 1;
    }
    if (arg3 != 0) {
        flags |= 0x4000;
    }
    if (arg2 != 0) {
        flags |= 0x8000;
    }
    return tex_palette_alloc_or_update(0xFFFF, (void *)arg0, flags, arg3);
}

u16 hal_PaletteUpdate(u16 arg0, s32 arg1, u8 arg2, u8 arg3, s32 arg4) {
    u16 flags = 0;
    if (arg2 != 0x10) {
        flags = 1;
    }
    if (arg4 != 0) {
        flags |= 0x4000;
    }
    if (arg3 != 0) {
        flags |= 0x8000;
    }
    return tex_palette_alloc_or_update(arg0, arg1, flags, arg4);
}

s32 hal_MaterialFreeAll(void) {
    extern TexSlot *texmat_table;
    extern HalCtx_u25 coldtbl_ptr;

    s32 i;
    coldtbl_init(inst_rec_count, palette_entry_count_h);
    free_list_pair_push();
    for (i = 1; i < coldtbl_ptr.count; i++) {
        texmat_table[i].flags = 0;
    }
    return 1;
}

s32 hal_MaterialGetTexSize(u16 arg0, u16 *arg1, u16 *arg2) {
    extern s32 texmat_table;
    extern s32 inst_rec_tbl;

    s32 temp_v0;
    void *temp_a0;

    temp_a0 = (arg0 * 4) + texmat_table;
    if ((*(u16 *)(temp_a0)) & 1) {
        temp_v0 = (*(u16 *)((s8 *)(temp_a0) + (2))) * 0x24;
        *arg1 = (*(u16 *)((s8 *)((temp_v0 + inst_rec_tbl)) + (8)));
        *arg2 = (*(u16 *)((s8 *)((temp_v0 + inst_rec_tbl)) + (0xA)));
        return 1;
    }
    return 0;
}

s32 hal_TexAnimBegin(u16 arg0, OutD474_u27 *arg1) {
    extern Slot4 *texmat_table;
    extern Elem24_u27 *inst_rec_tbl;

    Slot4 *s = (Slot4 *)((u32)(arg0 * 4) + (u32)texmat_table);
    if (s->flags & 1) {
        u16 idx = s->idx;
        arg1->f0 = arg0;
        arg1->fC = inst_rec_tbl[idx].fC;
        arg1->f10 = inst_rec_tbl[idx].f10;
        arg1->f6 = inst_rec_tbl[idx].f4;
        arg1->f4 = tex_flags_internal_to_hal(inst_rec_tbl[idx].f0);
        arg1->f2 = 0;
        return 1;
    }
    return 0;
}

s32 hal_TexAnimUpload(OutD474_u28 *arg0, void *arg1) {
    extern void heap_free(void *);
    extern Slot4 *texmat_table;

    if (texmat_table[arg0->f0].flags & 1) {
        memcpy(arg0->f10, arg1, arg0->fC);
        if (arg0->f2 & 1) {
            heap_free(arg1);
        }
        return 1;
    }
    return 0;
}

s32 hal_PaletteWriteRange(u16 arg0, u8 *arg1, u8 arg2, u8 arg3, u8 arg4, s32 arg5) {
    extern u8 **palette_table;

    s32 flags;
    s32 var_a1;
    u8 *var_t0;

    flags = (arg5 != 0) << 14;
    if (arg4 != 0) {
        var_t0 = arg1 + (arg2 * 4);
        var_a1 = flags | 0x8000;
    } else {
        var_a1 = flags;
        var_t0 = arg1 + (arg2 * 3);
    }
    texture_rec_fill_from_format(palette_table[arg0] + (arg2 * 2), var_a1, var_t0, arg3, arg5);
    return 1;
}

s32 hal_TexRotatePalette(u16 arg0, u8 arg1, u8 arg2, s8 arg3) {
    extern u16 **palette_table;


    u16 *pal = palette_table[arg0];
    u16 saved, i;
    if (arg3 < 0) {
        saved = pal[arg1];
        for (i = arg1 + 1; i < arg1 + arg2; i++) pal[i - 1] = pal[i];
        pal[i - 1] = saved;
    } else {
        i = arg1 + arg2 - 1;
        saved = pal[(u16)(arg1 + arg2 - 1)];
        while (i > arg1) { pal[i] = pal[i - 1]; i--; }
        pal[i] = saved;
    }
    return 1;

}

s32 hal_MaterialLockTexels(u16 arg0) {
    extern s32 texmat_table;
    extern s32 inst_rec_tbl;

    return (*(s32 *)((s8 *)((((*(u16 *)((s8 *)(((arg0 * 4) + texmat_table)) + (2))) * 0x24) + inst_rec_tbl)) + (0x10)));
}

s32 hal_MaterialUnlockTexels(void) {
    return 1;
}

s32 hal_PaletteLock(u16 arg0) {
    extern s32 palette_table;

    return (*(s32 *)(((arg0 * 4) + palette_table)));
}

s32 hal_PaletteUnlock(void) {
    return 1;
}

u16 hal_TexGetPalette(u16 arg0) {
    extern s32 texmat_table;
    extern s32 inst_rec_tbl;

    void *temp_a0 = (void *)((arg0 * 4) + texmat_table);
    if ((*(u16 *)(temp_a0)) & 1) {
        return (*(u16 *)((s8 *)((((*(u16 *)((s8 *)(temp_a0) + (2))) * 0x24) + inst_rec_tbl)) + (0xE)));
    }
    return 0xFFFF;
}

s32 get_palette_texel_cursor_gap(void) {
    extern s32 ci_palette_rewind_cur;
    extern s32 texel_rewind_cur;

    return ci_palette_rewind_cur - texel_rewind_cur;
}

void hal_TexFreeAll(void) {
    extern s32 heap_free();
    extern s32 palette_table;
    extern s32 inst_rec_tbl;

    heap_free(inst_rec_tbl);
    heap_free(palette_table);
}

s32 coldtbl_bucket_flush_all(u16 arg0) {
    extern s32 free_list_pair_unlink();
    extern s32 inst_node_freelist_pp;
    extern s32 inst_entry_ptrs;

    s32 temp_a0;
    void **temp_v1;
    void *temp_s1;
    void *temp_v1_2;
    M2cAutoStruct_func_8001d82c_var_s0 *var_s0;

    temp_a0 = arg0 * 4;
    var_s0 = ((M2cAutoElem_func_8001d82c_D_8011ab00 *)inst_entry_ptrs)[arg0].f_0x0;
    if (var_s0 != NULL) {
        do {
            temp_s1 = var_s0->f_0x0;
            free_list_pair_unlink(var_s0->f_0x14);
            temp_v1 = var_s0->f_0x4;
            if (temp_v1 != NULL) {
                *temp_v1 = var_s0->f_0x0;
            } else {
                ((M2cAutoElem_func_8001d82c_D_8011ab00 *)inst_entry_ptrs)[arg0].f_0x0 = var_s0->f_0x0;
            }
            temp_v1_2 = var_s0->f_0x0;
            if (temp_v1_2 != NULL) {
                (*(s32 ***)((s8 *)(temp_v1_2) + (4))) = (void **) var_s0->f_0x4;
            }
            var_s0->f_0x0 = (void *) inst_node_freelist_pp;
            if (inst_node_freelist_pp != 0) {
                (*(s32 **)((s8 *)(inst_node_freelist_pp) + (4))) = var_s0;
            }
            var_s0->f_0x4 = NULL;
            inst_node_freelist_pp = (s32) var_s0;
            var_s0 = temp_s1;
        } while (var_s0 != NULL);
    }
    return 1;
}

s32 coldtbl_cache_reset(void) {
    free_list_pair_push();
    return 1;
}

s32 coldtbl_node_pool_init(void) {
    extern void *inst_node_pool_pp;

    inst_node_pool_pp = heap_alloc(0x3000, 0x80);
    if (inst_node_pool_pp != NULL) {
        free_list_pair_push();
        return 1;
    }
    return 0;
}

void coldtbl_age_pump(void) {
    extern void free_list_pair_unlink(s32);
    extern CacheNode_u41 *inst_node_freelist_pp;
    extern CacheNode_u41 **inst_entry_ptrs;

    u32 i;
    for (i = 0; i < inst_rec_count; i++) {
        CacheNode_u41 *node = inst_entry_ptrs[i];
        while (node != NULL) {
            CacheNode_u41 *next = node->next;
            if (node->age < 0x708U) {
                node->age++;
            } else {
                CacheNode_u41 *head;
                free_list_pair_unlink(node->f14);
                if (node->prev != NULL) {
                    node->prev->next = node->next;
                } else {
                    inst_entry_ptrs[i] = node->next;
                }
                if (node->next != NULL) {
                    node->next->prev = node->prev;
                }
                head = inst_node_freelist_pp;
                node->next = head;
                if (head != NULL) {
                    head->prev = node;
                }
                node->prev = NULL;
                inst_node_freelist_pp = node;
            }
            node = next;
        }
    }
}

DLNode_u42 *coldtbl_find_instance(u16 arg0, s32 arg1) {
    extern s32 g_dl_parity_chunk_heads[];
    extern s32 *g_dl_lane_head_ptr_slots;
    extern DLNode_u42 **inst_entry_ptrs;

    if (g_dl_lane_head_ptr_slots == &g_dl_parity_chunk_heads[g_dl_frame_parity]) {
        DLNode_u42 *cur = inst_entry_ptrs[arg0];
        while (cur != NULL) {
            if (cur->f10 == (arg1 & 7)) {
                if ((((cur->fC & 0x7F) == 2) && (tex_state_id_edc & 0x80)) ||
                    ((cur->fC == cur->fE) && !(tex_state_id_edc & 0x80))) {
                    cur->age = 0;
                    return cur;
                }
            }
            cur = cur->next;
        }
    }
    return NULL;
}

s32 inst_node_alloc_from_freelist_link_at_head(u16 arg0) {
    extern s32 inst_node_freelist_pp;
    extern s32 inst_entry_ptrs;

    s32 temp_a1;
    s32 temp_v0;
    s32 temp_v1;
    void *temp_v0_2;

    temp_a1 = inst_node_freelist_pp;
    if (temp_a1 != 0) {
        temp_v0 = (*(s32 *)(temp_a1));
        inst_node_freelist_pp = temp_v0;
        if (temp_v0 != 0) {
            (*(s32 *)((s8 *)(temp_v0) + (4))) = 0;
        }
        temp_v1 = arg0 * 4;
        temp_v0_2 = (*(s32 **)((temp_v1 + inst_entry_ptrs)));
        (*(s32 **)(temp_a1)) = temp_v0_2;
        if (temp_v0_2 != NULL) {
            (*(s32 *)((s8 *)(temp_v0_2) + (4))) = temp_a1;
        }
        (*(s32 *)((temp_v1 + inst_entry_ptrs))) = temp_a1;
    }
    return temp_a1;
}

u16 tex_rec_get_width(u16 arg0) {
    extern s32 inst_rec_tbl;

    return (*(u16 *)((s8 *)(((arg0 * 0x24) + inst_rec_tbl)) + (8)));
}

u16 tex_rec_get_height(u16 arg0) {
    extern s32 inst_rec_tbl;

    return (*(u16 *)((s8 *)(((arg0 * 0x24) + inst_rec_tbl)) + (0xA)));
}
