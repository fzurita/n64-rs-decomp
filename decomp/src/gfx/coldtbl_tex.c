/* Merged Pure-C TU: main/gfx/coldtbl_tex (46 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

typedef enum HalTexFormat {
    HALTEX_CI4    = 0,
    HALTEX_CI8    = 1,
    HALTEX_RGBA16 = 2,
    HALTEX_RGBA32 = 3,
    HALTEX_I4     = 4,
    HALTEX_I8     = 5
} HalTexFormat;

typedef enum TexInternalFormat {
    TEXFMT_INT_CI4    = 1,
    TEXFMT_INT_CI8    = 2,
    TEXFMT_INT_RGBA16 = 3,
    TEXFMT_INT_RGBA32 = 4,
    TEXFMT_INT_I4     = 5,
    TEXFMT_INT_I8     = 6
} TexInternalFormat;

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
    F5_PTR_CELL(u8) ptr;
    char name[16];
} TexEntry;
typedef struct {
    u16 flags;
    u8 mipCount;
    u8 alphaShift;
    ColorRGBA colorKey;
    u16 w;
    u16 h;
    u16 size;
    u16 pal;
    F5_PTR_CELL(u8) ptr;
    char name[16];
} TexRecEntry;
typedef struct {
    u16 flags;
    u8 mipCount;
    u8 alphaShift;
    ColorRGBA colorKey;
    u16 w;
    u16 h;
    u16 size;
    u16 pal;
    s32 texels;
    char name[16];
} TexRecRaw;
typedef struct {
    u8 pad0[0x18];
    s32 texelBase;
    s32 paletteBase;
    u8 pad20[0x41];
    u8 parity;
    u8 pad62[0x1A];
    u16 matCount;
} HalCtx;
typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot;
typedef struct {
    u16 flags;
    s16 texture;
} MatSlotSigned;
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
typedef struct DLChunk {
    F5_PTR_CELL(struct DLChunk) next;
} DLChunk;
typedef struct TexCacheNode {
    F5_PTR_CELL(struct TexCacheNode) next;
    F5_PTR_CELL(struct TexCacheNode) prev;
    u16 age;
    u16 texId;
    u8 stateId;
    u8 blendMode;
    u8 outMode;
    u8 padF;
    u32 flags;
    F5_PTR_CELL(DLChunk) chunk;
} TexCacheNode;
typedef struct TexCacheFlushNode {
    F5_PTR_CELL(void) next;
    F5_PTR_CELL(F5Ptr32) prev;
    u8 pad_0[0xC];
    s32 chunk;
} TexCacheFlushNode;
typedef struct TexCacheHeadSlot {
    F5_PTR_CELL(void) head;
} TexCacheHeadSlot;
typedef struct {
    f32 scaleU;
    f32 scaleV;
    s32 blendParam;
    s8 alphaMode;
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
    F5_PTR_CELL(void) mip;
    F5_PTR_CELL(void) palette;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 alphaPlaneShift;
    u16 flags;
    u32 colourKey;
} HalTexInfo;
typedef struct {
    u8 pad0[0x28];
    s16 width;
    s16 height;
    u8 pad2C[2];
    u16 flags;
} HalTexDims;
typedef struct {
    u16 matIdx;
    u8 ownsBuffer;
    u8 pad3;
    u16 texFlags;
    ColorRGBA colorKey;
    u8 padA[2];
    s32 bufferSize;
    F5_PTR_CELL(void) texels;
} HalTexLock;
typedef struct {
    u16 matIdx;
    u8 ownsBuffer;
    u8 pad3;
    u16 texFlags;
    ColorRGBA colorKey;
    u8 padA[2];
    s32 bufferSize;
    s32 texels;
} HalTexLockRaw;

extern u16 inst_rec_count;
extern u16 palette_entry_count_h;
extern Gfx pair_table[];
extern u8 tex_subdl_cmd_writer_table[];
extern u8 dl_tex_blend_mode;
extern u8 tex_state_id_edc;
extern u8 g_dl_frame_parity;
extern F5_PTR_CELL(F5Ptr32) g_dl_lane_tail_ptr_slots;
extern F5_PTR_CELL(DLChunk) g_dl_parity_chunk_tails[2];
typedef struct { char s[16]; } MatName16;
extern F5_PTR_CELL(MatName16) g_dl_mat_name_table;
extern F5_PTR_CELL(MatProps) g_dl_mat_props_table;

extern void *heap_alloc(s32, s32);
extern u8 *coldtbl_SwizzleTexAsm(u8 *, u8 *, u32, u32, u32);
extern void * record_name_field_copy(void *, void *, s32);
extern void * memcpy(void *, void *, s32);
s32 coldtbl_bucket_flush_all(u16 texId);

extern HalCtx coldtbl_ptr;
extern Gfx *dl_chunk_new(void);
extern F5_PTR_CELL(Gfx) dl_capacity_watermark;
extern F5_PTR_CELL(u8) ci_palette_rewind_cur;
extern F5_PTR_CELL(u8) texel_rewind_cur;
extern F5_PTR_CELL(F5Ptr32) palette_table;
extern F5_PTR_CELL(F5Ptr32) inst_entry_ptrs;
extern F5_PTR_CELL(TexRecEntry) inst_rec_tbl;
extern F5_PTR_CELL(MatSlot) texmat_table;
extern F5_PTR_CELL(TexCacheNode) inst_node_pool_pp;
extern F5_PTR_CELL(TexCacheNode) inst_node_freelist_pp;
extern F5_PTR_CELL(F5Ptr32) g_dl_lane_head_ptr_slots;
extern F5_PTR_CELL(DLChunk) g_dl_parity_chunk_heads[2];
extern u16 g_dl_mat_slot_capacity[1];
#ifdef PC_PORT
extern void pc_audit_note_oob_material(const char *site, u32 idx, u32 cap);
#endif

extern void free_list_pair_unlink(void *);
extern void heap_free(void *);
extern s32 string_compare_max_len_bound(const char *, const char *, s32);

void coldtbl_init(u16 maxTexRecs, u16 maxPalettes) {
    s32 i;

    inst_rec_count = maxTexRecs;
    palette_entry_count_h = maxPalettes;
    F5_PTR_SET(inst_rec_tbl, TexRecEntry, heap_alloc(inst_rec_count * sizeof(TexRecEntry), 0));
    F5_PTR_SET(palette_table, F5Ptr32, heap_alloc(palette_entry_count_h * 4, 0));
    F5_PTR_SET(inst_entry_ptrs, F5Ptr32, heap_alloc(inst_rec_count * 4, 0));
    for (i = 0; i < inst_rec_count; i++) {
        F5_PTR_GET(inst_rec_tbl, TexRecEntry)[i].flags = 0;
    }
    for (i = 0; i < palette_entry_count_h; i++) {
        F5_PTR_IDX_STORE(F5_PTR_GET(palette_table, F5Ptr32), i, u8, NULL);
    }
    F5_PTR_SET(texel_rewind_cur, u8, F5_PTR(u8, coldtbl_ptr.texelBase));
    F5_PTR_SET(ci_palette_rewind_cur, u8, F5_PTR(u8, coldtbl_ptr.paletteBase));
}

#ifdef PC_PORT
/* PC_PORT: N64 R4300 writes RGBA5551 u16 pixels/TLUT entries in big-endian;
 * vendored RT64 reads RDRAM TMEM sources as raw linear big-endian bytes, so
 * little-endian PC hosts must byte-swap 16-bit RGBA5551 writes to big-endian. */
static inline u16 f5_be16_tex(u16 v) { return (u16)((v >> 8) | (v << 8)); }
#define F5_BE16_TEX(v) f5_be16_tex((u16)(v))
#else
#define F5_BE16_TEX(v) ((u16)(v))
#endif

u16 *texture_rec_fill_from_format(u16 *dst, u16 flags, u8 *src, u16 count_u, u8 *key) {
    s16 count = (s16)count_u;
    s16 i;
    if (flags & 0x8000) {
        for (i = 0; i < count; i++, dst++, src += 4) {
            if (src[3] != 0) {
                *dst = F5_BE16_TEX(((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E) | 1);
            } else {
                *dst = F5_BE16_TEX(((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E));
            }
        }
    } else if (flags & 0x4000) {
        u8 kr = key[0];
        u8 kg = key[1];
        u8 kb = key[2];
        for (i = 0; i < count; i++, dst++, src += 3) {
            if (kr != src[0] || kg != src[1] || kb != src[2]) {
                *dst = F5_BE16_TEX(((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E) | 1);
            } else {
                *dst = F5_BE16_TEX(((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | (u8)((kb >> 2) & 0x003E));
            }
        }
    } else {
        for (i = 0; i < count; i++, dst++, src += 3) {
            *dst = F5_BE16_TEX(((src[0] << 8) & 0xF800) | ((src[1] << 3) & 0x07C0) | ((src[2] >> 2) & 0x003E) | 1);
        }
    }
    return dst;
}

u16 tex_palette_alloc_or_update(u16 palIdx, void *palData, u16 flags, s32 colorKeyAddr) {
    s16 count;

    switch (flags & 0xF) {
    case HALTEX_CI4:
        count = 0x10;
        break;
    case HALTEX_CI8:
        count = 0x100;
        break;
    default:
        return 0xFFFF;
    }
    if (((u32)palData & 0xFF000000U) != 0x80000000U) {
        return (u16)(u32)palData;
    }
    if (palIdx == 0xFFFF) {
        for (palIdx = 0; palIdx < palette_entry_count_h; palIdx++) {
            if (F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), palIdx, u8) == NULL) {
                break;
            }
        }
        if (palIdx == palette_entry_count_h) {
            return 0xFFFF;
        }
        F5_PTR_SET(ci_palette_rewind_cur, u8, F5_PTR_GET(ci_palette_rewind_cur, u8) - count * 2);
        F5_PTR_IDX_STORE(F5_PTR_GET(palette_table, F5Ptr32), palIdx, u8, F5_PTR_GET(ci_palette_rewind_cur, u8));
        texture_rec_fill_from_format((u16 *)F5_PTR_GET(ci_palette_rewind_cur, u8), flags, palData, count, F5_PTR(u8, colorKeyAddr));
    } else {
        texture_rec_fill_from_format((u16 *)F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), palIdx, u8), flags, palData, count, F5_PTR(u8, colorKeyAddr));
    }
    return palIdx;
}

void tex_palette_free_compact(u16 palIdx, s32 flags) {
    u32 count;
    u32 *base;
    u32 *src;
    u32 *dst;
    u16 i;

    count = 0x100;
    if ((flags & 0x1F) == 1) {
        count = 0x10;
    }
    base = (u32 *)F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), palIdx, u8);
    src = base;
    dst = (u32 *)((u8 *)base + (count * 2));
    while (src != (u32 *)F5_PTR_GET(ci_palette_rewind_cur, u8)) {
        src--;
        dst--;
        *dst = *src;
    }
    F5_PTR_IDX_STORE(F5_PTR_GET(palette_table, F5Ptr32), palIdx, u8, NULL);
    F5_PTR_SET(ci_palette_rewind_cur, u8, F5_PTR_GET(ci_palette_rewind_cur, u8) + (count * 2));
    for (i = 0; i < palette_entry_count_h; i++) {
        u32 *p = (u32 *)F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), i, u8);
        if (p != NULL && p < base) {
            F5_PTR_IDX_STORE(F5_PTR_GET(palette_table, F5Ptr32), i, u8, (u8 *)p + (count * 2));
        }
    }
}

void hal_TexFree(u16 texIdx) {
    u8 *dst;
    u8 *src;
    s32 rem;
    s32 i;
    u16 pal;

    coldtbl_bucket_flush_all(texIdx);
    src = F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].ptr, u8) + F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].size;
    dst = F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].ptr, u8);
    F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].flags = 0;
    rem = F5_PTR_GET(texel_rewind_cur, u8) - src;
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
    F5_PTR_SET(texel_rewind_cur, u8, F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].ptr, u8) + rem);
    for (i = 0; i < inst_rec_count; i++) {
        if (F5_PTR_GET(inst_rec_tbl, TexRecEntry)[i].flags != 0 && F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[i].ptr, u8) > F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].ptr, u8)) {
            F5_PTR_SET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[i].ptr, u8, F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[i].ptr, u8) - F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].size);
        }
    }
    pal = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].pal;
    if (pal != 0xFFFF) {
        for (i = 0; i < inst_rec_count; i++) {
            if (F5_PTR_GET(inst_rec_tbl, TexRecEntry)[i].flags != 0 && F5_PTR_GET(inst_rec_tbl, TexRecEntry)[i].pal == pal) {
                return;
            }
        }
        tex_palette_free_compact(pal, F5_PTR_GET(inst_rec_tbl, TexRecEntry)[i].flags);
    }
}

u16 tex_flags_internal_to_hal(u16 internalFlags) {
    u16 ret;

    switch (internalFlags & 0x1F) {
    case TEXFMT_INT_CI4:
        ret = 0;
        break;
    case TEXFMT_INT_CI8:
        ret = 1;
        break;
    case TEXFMT_INT_RGBA16:
        ret = 2;
        break;
    case TEXFMT_INT_RGBA32:
        ret = 3;
        break;
    case TEXFMT_INT_I4:
        ret = 4;
        break;
    case TEXFMT_INT_I8:
        ret = 5;
        break;
    }
    if (internalFlags & 0x8000) ret |= 0x8000;
    if (internalFlags & 0x4000) ret |= 0x4000;
    if (internalFlags & 0x2000) ret |= 0x2000;
    if (internalFlags & 0x1000) ret |= 0x1000;
    if (internalFlags & 0x800)  ret |= 0x800;
    if (internalFlags & 0x400)  ret |= 0x400;
    if (internalFlags & 0x200)  ret |= 0x200;
    if (internalFlags & 0x100)  ret |= 0x100;
    if (internalFlags & 0x80)   ret |= 0x80;
    if (internalFlags & 0x40)   ret |= 0x40;
    return ret;
}

u16 tex_flags_hal_to_internal(u16 halFlags) {
    u16 ret;

    switch (halFlags & 0xF) {
    case HALTEX_I4:
        ret = 5;
        break;
    case HALTEX_CI4:
        ret = 1;
        break;
    case HALTEX_I8:
        ret = 6;
        break;
    case HALTEX_CI8:
        ret = 2;
        break;
    case HALTEX_RGBA16:
        ret = 3;
        break;
    case HALTEX_RGBA32:
        ret = 4;
        break;
    }
    if (halFlags & 0x8000) ret |= 0x8000;
    if (halFlags & 0x4000) ret |= 0x4000;
    if (halFlags & 0x2000) ret |= 0x2000;
    if (halFlags & 0x1000) ret |= 0x1000;
    if (halFlags & 0x800)  ret |= 0x800;
    if (halFlags & 0x400)  ret |= 0x400;
    if (halFlags & 0x200)  ret |= 0x200;
    if (halFlags & 0x100)  ret |= 0x100;
    if (halFlags & 0x80)   ret |= 0x80;
    if (halFlags & 0x40)   ret |= 0x40;
    if (halFlags & 0x20)   ret |= 0x20;
    return ret;
}

u8 *texture_upload_mip_levels_swizzled(u8 *dst, u16 flags, u16 w, u16 h, u8 levels, void *src_ptrs, u8 *pal_key) {
    s32 lv;
    s32 y;
    s32 x;
    u16 stride;
    u8 *src;
    u16 last16;

    switch (flags & 0xF) {
    case HALTEX_I4:
        if (flags & 0x8000) {
            stride = (w + 7) & ~7;
            for (lv = 0; lv < levels; lv++) {
                src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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
                src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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
                src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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

    case HALTEX_CI4:
        stride = (w + 15) & ~15;
        if (((u32)dst & 7) == 0) {
            for (lv = 0; lv < levels; lv++) {
                dst = coldtbl_SwizzleTexAsm(dst, F5_PTR_IDX_LOAD(src_ptrs, lv, u8), w, stride, h);
                w >>= 1;
                h >>= 1;
                stride = ((stride >> 1) + 15) & ~15;
            }
        } else {
            for (lv = 0; lv < levels; lv++) {
                src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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

    case HALTEX_I8:
        if (flags & 0x8000) {
            stride = (w + 3) & ~3;
            for (lv = 0; lv < levels; lv++) {
                src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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
                src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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
                src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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

    case HALTEX_CI8:
        stride = (w + 7) & ~7;
        for (lv = 0; lv < levels; lv++) {
            src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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

    case HALTEX_RGBA16:
        stride = (w + 3) & ~3;
        for (lv = 0; lv < levels; lv++) {
            src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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
                        *p = F5_BE16_TEX(last16);
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 2;
                        *(u16 *)(dst + off) = F5_BE16_TEX(last16);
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
                            *p = F5_BE16_TEX(last16 | 1);
                        } else {
                            *p = F5_BE16_TEX(last16);
                        }
                        src += 2;
                    }
                    if (last16 != key16) {
                        last16 |= 1;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 2;
                        *(u16 *)(dst + off) = F5_BE16_TEX(last16);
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
                        *p = F5_BE16_TEX(last16);
                        src += 2;
                    }
                    for (; x < stride; x++) {
                        s32 off = (x ^ swiz) * 2;
                        *(u16 *)(dst + off) = F5_BE16_TEX(last16);
                    }
                    dst += stride * 2;
                }
            }
            w >>= 1;
            h >>= 1;
            stride = ((stride >> 1) + 3) & ~3;
        }
        break;

    case HALTEX_RGBA32:
        stride = (w + 3) & ~3;
        for (lv = 0; lv < levels; lv++) {
            src = F5_PTR_IDX_LOAD(src_ptrs, lv, u8);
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
    s32 idx;
    s32 addr;

    if (oldTex == 0xFFFF) {
        for (idx = 0; idx < (s32)inst_rec_count; idx++) {
            if (F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].flags != 0 && string_compare_max_len_bound(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].name, name, 16) == 0) {
                return idx;
            }
        }
        for (idx = 0; idx < (s32)inst_rec_count; idx++) {
            if (F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].flags == 0) {
                break;
            }
        }
        addr = (s32)F5_PTR_ADDR(F5_PTR_GET(texel_rewind_cur, u8));
    } else {
        idx = oldTex;
        addr = (s32)F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].ptr, u8));
    }

    if (idx != inst_rec_count) {
        record_name_field_copy(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].name, name, 16);
        F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].mipCount = mipCount;
        F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].flags = tex_flags_hal_to_internal(flags);
        F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].w = w;
        F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].h = h;
        F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].alphaShift = alphaShift;
        if (colorKey != NULL) {
            F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].colorKey = *colorKey;
        }

        if (!(flags & 0x20)) {
            s32 end;
            F5_PTR_SET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].ptr, u8, F5_PTR(u8, addr));
            end = (s32)F5_PTR_ADDR(texture_upload_mip_levels_swizzled(F5_PTR(u8, addr), flags, w, h, mipCount, mipData, (u8 *)colorKey));
            if (flags & 0x800) {
                end = (s32)F5_PTR_ADDR(texture_upload_mip_levels_swizzled(F5_PTR(u8, end), 4, w >> alphaShift, h >> alphaShift, 1, (u8 *)mipData + 4, NULL));
            } else if (flags & 0x400) {
                end = (s32)F5_PTR_ADDR(texture_upload_mip_levels_swizzled(F5_PTR(u8, end), 5, w >> alphaShift, h >> alphaShift, 1, (u8 *)mipData + 4, NULL));
            }
            addr = (end + 15) & ~15;
            if (flags & 0x10) {
                switch (flags & 0xF) {
                case HALTEX_CI4:
                    addr += 0x20;
                    break;
                case HALTEX_CI8:
                    addr += 0x200;
                    break;
                }
            }
            F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].size = addr - (u16)F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].ptr, u8));
            if (oldTex == 0xFFFF) {
                F5_PTR_SET(texel_rewind_cur, u8, F5_PTR(u8, addr));
                F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].pal = tex_palette_alloc_or_update(0xFFFF, F5_PTR(void, palette), flags, (s32)F5_PTR_ADDR(colorKey));
            } else {
                tex_palette_alloc_or_update(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].pal, F5_PTR(void, palette), flags, (s32)F5_PTR_ADDR(colorKey));
            }
        } else {
            TexRecEntry *ref = F5_PTR(TexRecEntry, (F5_PTR_GET(texmat_table, MatSlot)[*((u16 *)mipData + 1)].texIdx * 0x24) + F5_PTR_ADDR(F5_PTR_GET(inst_rec_tbl, TexRecEntry)));
            F5_PTR_SET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].ptr, u8, F5_PTR_GET(ref->ptr, u8));
            F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].size = ref->size;
            F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].pal = ref->pal;
        }
        return idx;
    }
    return 0xFFFF;
}

#define DL_CHECK(cur) \
    if ((cur) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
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
Gfx *tex_subdl_emitter(Gfx *cur, TexRecEntry *rec, u8 shift, u8 startLvl, u8 loadPal, u16 *pTmem, u32 *pTexOff) {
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
            goto emit_i4_tiles;
        }
        if (rec->flags & 0x400) {
            goto emit_i8_tiles;
        }
    }

    switch (rec->flags & 0x1F) {
        case TEXFMT_INT_CI4:
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xE6000000, 0);
                EMIT_GFX(cur, 0xFD100000, F5_PTR_ADDR(F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), rec->pal, u8)));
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
            if (lvl < (u32)(rec->mipCount + startLvl)) {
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
                } while (lvl < (u32)(rec->mipCount + startLvl));
            }
            break;

        case TEXFMT_INT_I4:
        emit_i4_tiles:
            h = (s32)rec->h >> shift;
            if ((rec->flags & 0xC000) && !(rec->flags & 0x2000)) {
                w = (((s32)rec->w >> shift) + 7) & 0xFFF8;
                lvl = startLvl;
                if (lvl < (u32)(rec->mipCount + startLvl)) {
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
                    } while (lvl < (u32)(rec->mipCount + startLvl));
                }
            } else {
                w = (((s32)rec->w >> shift) + 15) & 0xFFF0;
                lvl = startLvl;
                if (lvl < (u32)(rec->mipCount + startLvl)) {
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
                    } while (lvl < (u32)(rec->mipCount + startLvl));
                }
            }
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xBA000E02, 0);
            }
            break;

        case TEXFMT_INT_CI8:
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xE6000000, 0);
                EMIT_GFX(cur, 0xFD100000, F5_PTR_ADDR(F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), rec->pal, u8)));
                EMIT_GFX(cur, 0xE8000000, 0);
                EMIT_GFX(cur, 0xF5000100, 0x07000000);
                EMIT_GFX(cur, 0xF0000000, 0x073FC000);
                EMIT_GFX(cur, 0xBA000E02, 0x8000);
            }
            w = (((s32)rec->w >> shift) + 7) & 0xFFF8;
            h = (s32)rec->h >> shift;
            lvl = startLvl;
            if (lvl < (u32)(rec->mipCount + startLvl)) {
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
                } while (lvl < (u32)(rec->mipCount + startLvl));
            }
            break;

        case TEXFMT_INT_I8:
        emit_i8_tiles:
            h = (s32)rec->h >> shift;
            if ((rec->flags & 0xC000) && !(rec->flags & 0x2000)) {
                w = (((s32)rec->w >> shift) + 3) & 0xFFFC;
                for (lvl = startLvl; lvl < (u32)(rec->mipCount + startLvl); lvl++) {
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
                if (lvl < (u32)(rec->mipCount + startLvl)) {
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
                    } while (lvl < (u32)(rec->mipCount + startLvl));
                }
            }
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xBA000E02, 0);
            }
            break;

        case TEXFMT_INT_RGBA16:
            w = (((s32)rec->w >> shift) + 3) & 0xFFFC;
            h = (s32)rec->h >> shift;
            lvl = startLvl;
            if (lvl < (u32)(rec->mipCount + startLvl)) {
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
                } while (lvl < (u32)(rec->mipCount + startLvl));
            }
            if (loadPal != 0) {
                EMIT_GFX(cur, 0xBA000E02, 0);
            }
            break;

        case TEXFMT_INT_RGBA32:
            w = (((s32)rec->w >> shift) + 3) & 0xFFFC;
            h = (s32)rec->h >> shift;
            lvl = startLvl;
            if (lvl < (u32)(rec->mipCount + startLvl)) {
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
                } while (lvl < (u32)(rec->mipCount + startLvl));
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
    if ((dl) >= F5_PTR_GET(dl_capacity_watermark, Gfx)) { \
        (dl)->w0 = 0xB5000000; \
        (dl)->w1 = 0; \
        (dl) = dl_chunk_new(); \
    }
Gfx *tex_subdl_cmd_writer(Gfx *dl, u16 texIdx, u32 modeFlags, u8 *outMode) {
    s16 tmem = 0;
    void *ptr;
    TexRecEntry *tex = &F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx];
    u16 combIdx;
    u8 m;

    ptr = F5_PTR_GET(tex->ptr, u8);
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

    if (dl + 2 >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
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
    u32 i;
    for (i = 0; i < inst_rec_count; i++) {
        F5_PTR_IDX_STORE(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), i, TexCacheNode, NULL);
    }
    F5_PTR_SET(inst_node_freelist_pp, TexCacheNode, F5_PTR_GET(inst_node_pool_pp, TexCacheNode));
    F5_PTR_SET(F5_PTR_GET(inst_node_pool_pp, TexCacheNode)[0].prev, TexCacheNode, NULL);
    for (i = 1; i < 0x200; i++) {
        F5_PTR_SET(F5_PTR_GET(inst_node_pool_pp, TexCacheNode)[i - 1].next, TexCacheNode, &F5_PTR_GET(inst_node_pool_pp, TexCacheNode)[i]);
        F5_PTR_SET(F5_PTR_GET(inst_node_pool_pp, TexCacheNode)[i].prev, TexCacheNode, &F5_PTR_GET(inst_node_pool_pp, TexCacheNode)[i - 1]);
    }
    F5_PTR_SET(F5_PTR_GET(inst_node_pool_pp, TexCacheNode)[i - 1].next, TexCacheNode, NULL);
}

DLChunk *coldtbl_reclaim_one(void) {
    u32 i;
    TexCacheNode *best = NULL;
    for (i = 0; i < inst_rec_count; i++) {
        TexCacheNode *cur = F5_PTR_IDX_LOAD(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), i, TexCacheNode);
        while (cur != NULL) {
            if (cur->age != 0 && (best == NULL || cur->age >= best->age)) {
                best = cur;
            }
            cur = F5_PTR_GET(cur->next, TexCacheNode);
        }
    }
    if (best != NULL) {
        if (F5_PTR_GET(best->prev, TexCacheNode) != NULL) {
            F5_PTR_SET(F5_PTR_GET(best->prev, TexCacheNode)->next, TexCacheNode, F5_PTR_GET(best->next, TexCacheNode));
        } else {
            F5_PTR_IDX_STORE(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), best->texId, TexCacheNode, F5_PTR_GET(best->next, TexCacheNode));
        }
        if (F5_PTR_GET(best->next, TexCacheNode) != NULL) {
            F5_PTR_SET(F5_PTR_GET(best->next, TexCacheNode)->prev, TexCacheNode, F5_PTR_GET(best->prev, TexCacheNode));
        }
        F5_PTR_SET(best->prev, TexCacheNode, NULL);
        F5_PTR_SET(best->next, TexCacheNode, F5_PTR_GET(inst_node_freelist_pp, TexCacheNode));
        if (F5_PTR_GET(inst_node_freelist_pp, TexCacheNode) != NULL) {
            F5_PTR_SET(F5_PTR_GET(inst_node_freelist_pp, TexCacheNode)->prev, TexCacheNode, best);
        }
        F5_PTR_SET(inst_node_freelist_pp, TexCacheNode, best);
        return F5_PTR_GET(best->chunk, DLChunk);
    }
    return NULL;
}

static __inline__ TexCacheNode *alloc_cache_node(u16 tex_id) {
    TexCacheNode *n = F5_PTR_GET(inst_node_freelist_pp, TexCacheNode);
    if (n != NULL) {
        F5_PTR_SET(inst_node_freelist_pp, TexCacheNode, F5_PTR_GET(n->next, TexCacheNode));
        if (F5_PTR_GET(inst_node_freelist_pp, TexCacheNode) != NULL) {
            F5_PTR_SET(F5_PTR_GET(inst_node_freelist_pp, TexCacheNode)->prev, TexCacheNode, NULL);
        }
        F5_PTR_SET(n->next, TexCacheNode, F5_PTR_IDX_LOAD(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), tex_id, TexCacheNode));
        if (F5_PTR_GET(n->next, TexCacheNode) != NULL) {
            F5_PTR_SET(F5_PTR_GET(n->next, TexCacheNode)->prev, TexCacheNode, n);
        }
        F5_PTR_IDX_STORE(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), tex_id, TexCacheNode, n);
    }
    return n;
}

Gfx *inst_bucket_insert(Gfx *dl, u16 tex_id, u32 flags) {
    F5_PTR_CELL(DLChunk) saved_tail;
    u16 dummy_e;
    if (F5_PTR_GET(g_dl_lane_head_ptr_slots, void) == (void *)&g_dl_parity_chunk_heads[g_dl_frame_parity]) {
        TexCacheNode *node = alloc_cache_node(tex_id);
        if (node == NULL) {
            void *blk = coldtbl_reclaim_one();
            if (blk != NULL) {
                free_list_pair_unlink(blk);
                node = alloc_cache_node(tex_id);
            }
        }
        if (node != NULL) {
            Gfx *saved_end = F5_PTR_GET(dl_capacity_watermark, Gfx);
            Gfx *sub_start;
            Gfx *sub_dl;

            F5_PTR_SET(g_dl_lane_head_ptr_slots, F5Ptr32, (F5Ptr32 *)&node->chunk);
            F5_PTR_SET(node->chunk, DLChunk, NULL);
            F5_PTR_SET(g_dl_lane_tail_ptr_slots, F5Ptr32, (F5Ptr32 *)&saved_tail);
            sub_start = dl_chunk_new();
            sub_dl = tex_subdl_cmd_writer(sub_start, tex_id, flags, &node->outMode);
            if (sub_dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
                sub_dl->w0 = 0xB5000000;
                sub_dl->w1 = 0;
                sub_dl = dl_chunk_new();
            }
            sub_dl->w0 = 0xB8000000;
            sub_dl->w1 = 0;

            F5_PTR_SET(dl_capacity_watermark, Gfx, saved_end);
            F5_PTR_SET(g_dl_lane_head_ptr_slots, F5Ptr32, (F5Ptr32 *)&g_dl_parity_chunk_heads[coldtbl_ptr.parity]);
            F5_PTR_SET(g_dl_lane_tail_ptr_slots, F5Ptr32, (F5Ptr32 *)&g_dl_parity_chunk_tails[coldtbl_ptr.parity]);
            node->stateId = tex_state_id_edc;
            node->age = 0;
            node->texId = tex_id;
            node->blendMode = dl_tex_blend_mode;
            node->flags = flags & 7;
            if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
                dl->w0 = 0xB5000000;
                dl->w1 = 0;
                dl = dl_chunk_new();
            }
            {
                Gfx *p = dl++;
                p->w0 = 0x06000000;
                p->w1 = (u32)(sub_start - 1);
            }
            return dl;
        }
    }
    return tex_subdl_cmd_writer(dl, tex_id, flags, (u8 *)&dummy_e);
}

Gfx *dl_instance_material_state_emit(Gfx *dl, u16 texIdx, s32 modeFlags) {
    TexCacheNode *node;
    TexCacheNode *found;

#ifdef PC_PORT
    /* PC_PORT: Reject out-of-bounds texture record index (e.g. 0xFFFF sentinel)
     * before indexing inst_entry_ptrs / inst_rec_tbl. N64 has no MMU protection
     * on KSEG0 reads, whereas x86-64 immediately faults dereferencing unmapped
     * pointers loaded from OOB table slots. */
    if (texIdx >= inst_rec_count) {
        pc_audit_note_oob_material("dl_instance_material_state_emit", texIdx, inst_rec_count);
        return dl;
    }
#endif
    if (F5_PTR_GET(g_dl_lane_head_ptr_slots, void) == (void *)&g_dl_parity_chunk_heads[g_dl_frame_parity] && (node = F5_PTR_IDX_LOAD(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), texIdx, TexCacheNode)) != NULL) {
        u32 mode = modeFlags & 7;
        u32 flag = tex_state_id_edc & 0x80;
        do {
            if (node->flags == mode) {
                u8 c = node->stateId;
                if (((c & 0x7F) == 2 && flag != 0) || (c == node->outMode && flag == 0)) {
                    node->age = 0;
                    found = node;
                    goto have_found;
                }
            }
            node = F5_PTR_GET(node->next, TexCacheNode);
        } while (node != NULL);
    }
    found = NULL;
have_found:
    if (found == NULL) {
        dl = inst_bucket_insert(dl, texIdx, modeFlags);
    } else {
        Gfx *cmd;
        if (dl >= F5_PTR_GET(dl_capacity_watermark, Gfx)) {
            dl->w0 = 0xB5000000;
            dl->w1 = 0;
            dl = dl_chunk_new();
        }
        cmd = dl++;
        cmd->w0 = 0x06000000;
        cmd->w1 = F5_PTR_ADDR(F5_PTR_GET(found->chunk, DLChunk)) - 8;
        tex_state_id_edc = found->stateId;
        dl_tex_blend_mode = found->blendMode;
    }
    return dl;
}

u8 hal_MaterialFree(u16 matIdx) {
    if (matIdx != 0) {
        if (F5_PTR_GET(texmat_table, MatSlot)[matIdx].flags != 0) {
            if (F5_PTR_GET(texmat_table, MatSlot)[matIdx].flags & 1) {
                u16 tex;
                u16 i;
                F5_PTR_GET(texmat_table, MatSlot)[matIdx].flags = 0;
                tex = F5_PTR_GET(texmat_table, MatSlot)[matIdx].texIdx;
                for (i = 0; i < g_dl_mat_slot_capacity[0]; i++) {
                    if (F5_PTR_GET(texmat_table, MatSlot)[i].flags != 0 && F5_PTR_GET(texmat_table, MatSlot)[i].texIdx == tex) {
                        return 1;
                    }
                }
                hal_TexFree(tex);
            } else {
                F5_PTR_GET(texmat_table, MatSlot)[matIdx].flags = 0;
            }
            return 1;
        }
    }
    return 0;
}

u16 tex_record_alloc_gate(s32 idx, HalMaterial *mat, HalTexInfo *tex, u8 reset, u8 reuseTex) {
    if (idx != g_dl_mat_slot_capacity[0] && idx != 0xFFFF) {
        if (reset) {
            mat->props.blendParam = 0;
            mat->props.alphaMode = 0;
            mat->flags = 2;
            mat->props.scaleU = 1.0f;
            mat->props.scaleV = 1.0f;
        }
        if (tex != NULL) {
            u16 handle = alloc_texture_records(tex, (s32)F5_PTR_ADDR(F5_PTR_GET(tex->mip, void)), tex->width, tex->height, tex->flags,
                                       tex->mipCount, tex->alphaPlaneShift,
                                       reuseTex ? F5_PTR_GET(texmat_table, MatSlot)[idx].texIdx : 0xFFFF,
                                       (ColorRGBA *)&tex->colourKey, F5_PTR_GET(tex->palette, char));
            if (handle == 0xFFFF) {
                return 0xFFFF;
            }
            mat->texture = handle;
            mat->flags |= 1;
        }
        if (F5_PTR_GET(g_dl_mat_props_table, MatProps) != NULL) {
            F5_PTR_GET(g_dl_mat_props_table, MatProps)[idx] = mat->props;
        }
        if (F5_PTR_GET(g_dl_mat_name_table, MatName16) != NULL) {
            record_name_field_copy(F5_PTR_GET(g_dl_mat_name_table, MatName16)[idx].s, mat->name, 16);
        }
        F5_PTR_GET(texmat_table, MatSlot)[idx].flags = mat->flags;
        F5_PTR_GET(texmat_table, MatSlot)[idx].texIdx = mat->texture;
        return idx;
    }
    return 0xFFFF;
}

static __inline__ void get_tex_size(u16 idx, s16 *w, s16 *h) {
    u16 tid = F5_PTR_GET(texmat_table, MatSlot)[idx].texIdx;
    *w = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[tid].w;
    *h = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[tid].h;
}

static __inline__ s32 check_tex_flags(u16 tid, u16 flags) {
    return (tex_flags_internal_to_hal(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[tid].flags) == flags);
}

u16 hal_MaterialReload(u16 idx, void *tmpl, HalTexDims *tex, u8 reset) {
    u16 flags = F5_PTR_GET(texmat_table, MatSlot)[idx].flags;
    if (flags == 0) {
        return 0xFFFF;
    }
    if (flags & 1) {
        if (tex != NULL) {
            s16 w, h;
            get_tex_size(idx, &w, &h);
            if (w == tex->width && h == tex->height && check_tex_flags(F5_PTR_GET(texmat_table, MatSlot)[idx].texIdx, tex->flags)) {
                return tex_record_alloc_gate(idx, tmpl, (HalTexInfo *)tex, reset, 1);
            }
        }
    } else if (tex == NULL) {
        return tex_record_alloc_gate(idx, tmpl, NULL, reset, 0);
    }
    if (!hal_MaterialFree(idx)) {
        return 0xFFFF;
    }
    return tex_record_alloc_gate(idx, tmpl, (HalTexInfo *)tex, reset, 0);
}

u16 hal_MaterialFind(const char *name) {
    u16 i;

    for (i = 0; i < coldtbl_ptr.matCount; i++) {
        MatSlot *s = F5_PTR(MatSlot, (u32)(i * 4) + F5_PTR_ADDR(F5_PTR_GET(texmat_table, MatSlot)));
        if (s->flags != 0) {
            if (F5_PTR_GET(g_dl_mat_name_table, MatName16) != NULL) {
                if (s->flags & 2) {
                    if (string_compare_max_len_bound(F5_PTR_GET(g_dl_mat_name_table, MatName16)[i].s, name, 16) == 0) {
                        return i;
                    }
                } else {
                    if (string_compare_max_len_bound(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[s->texIdx].name, name, 16) == 0) {
                        return i;
                    }
                }
            } else if (s->flags & 1) {
                if (string_compare_max_len_bound(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[s->texIdx].name, name, 16) == 0) {
                    return i;
                }
            }
        }
    }
    return 0xFFFF;
}

s32 hal_TexAnimBeginCopy(u16 matIdx, HalTexLock *lock, void **bufPtr) {
    MatSlot *s = F5_PTR(MatSlot, (u32)(matIdx * 4) + F5_PTR_ADDR(F5_PTR_GET(texmat_table, MatSlot)));
    if (s->flags & 1) {
        u16 idx = s->texIdx;
        lock->matIdx = matIdx;
        lock->bufferSize = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].size;
        F5_PTR_SET(lock->texels, void, F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].ptr, u8));
        lock->colorKey = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].colorKey;
        lock->texFlags = tex_flags_internal_to_hal(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].flags);
        if (*bufPtr == NULL) {
            *bufPtr = heap_alloc(lock->bufferSize, 0);
            if (*bufPtr == NULL) {
                return 0;
            }
            lock->ownsBuffer = 1;
        } else {
            lock->ownsBuffer = 0;
        }
        memcpy(bufPtr, F5_PTR_GET(lock->texels, void), lock->bufferSize);
        return 1;
    }
    return 0;
}

s32 hal_TexAnimConvertFrame(HalTexLock *lock, void **bufPtr, F5_PTR_CELL(void) *mip, void *palette) {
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
    tex = (s16)F5_PTR_GET(texmat_table, MatSlot)[lock->matIdx].texIdx;
    alphaShift = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[tex].alphaShift;
    w = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[tex].w;
    h = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[tex].h;
    next = texture_upload_mip_levels_swizzled(buf, flags, w, h, F5_PTR_GET(inst_rec_tbl, TexRecEntry)[tex].mipCount, mip, &lock->colorKey.r);
    if (flags & 0x800) {
        texture_upload_mip_levels_swizzled(next, 4, w >> alphaShift, h >> alphaShift, 1, mip + 1, NULL);
    } else if (flags & 0x400) {
        texture_upload_mip_levels_swizzled(next, 5, w >> alphaShift, h >> alphaShift, 1, mip + 1, NULL);
    }
    tex_palette_alloc_or_update(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[tex].pal, palette, lock->texFlags, (s32)&lock->colorKey.r);
    return 1;
}

s32 hal_PaletteRead(u16 palIdx, u8 *outRgb, u8 startIdx, u8 count, u8 hasAlpha) {
    u16 *base = (u16 *)F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), palIdx, u8) + startIdx;
    s32 i;

    if (hasAlpha != 0) {
        for (i = 0; i < count; i++) {
            u32 c = base[i];
            u32 r = (c >> 11) & 0x1F;
            u32 g = (c >> 6) & 0x1F;
            u32 b = (c >> 1) & 0x1F;
            *outRgb++ = (r << 3) | (r >> 2);
            *outRgb++ = (g << 3) | (g >> 2);
            *outRgb++ = (b << 3) | (b >> 2);
            *outRgb++ = (base[i] & 1) ? 0xFF : 0;
        }
    } else {
        for (i = 0; i < count; i++) {
            u32 c = base[i];
            u32 r = (c >> 11) & 0x1F;
            u32 g = (c >> 6) & 0x1F;
            u32 b = (c >> 1) & 0x1F;
            *outRgb++ = (r << 3) | (r >> 2);
            *outRgb++ = (g << 3) | (g >> 2);
            *outRgb++ = (b << 3) | (b >> 2);
        }
    }
    return 1;
}

u16 hal_MaterialCreateAuto(HalMaterial *mat, HalTexInfo *tex, u8 reset) {
    s32 i;
    for (i = 0; i < g_dl_mat_slot_capacity[0] && F5_PTR_GET(texmat_table, MatSlot)[i].flags != 0; i++) {
    }
    return tex_record_alloc_gate(i, mat, tex, reset, 0);
}

u16 hal_PaletteCreate(s32 palDataAddr, u8 entryCount, u8 hasAlpha, s32 colorKeyAddr) {
    u16 flags = 0;
    if (entryCount != 0x10) {
        flags = 1;
    }
    if (colorKeyAddr != 0) {
        flags |= 0x4000;
    }
    if (hasAlpha != 0) {
        flags |= 0x8000;
    }
    return tex_palette_alloc_or_update(0xFFFF, F5_PTR(void, palDataAddr), flags, colorKeyAddr);
}

u16 hal_PaletteUpdate(u16 palIdx, s32 palDataAddr, u8 entryCount, u8 hasAlpha, s32 colorKeyAddr) {
    u16 flags = 0;
    if (entryCount != 0x10) {
        flags = 1;
    }
    if (colorKeyAddr != 0) {
        flags |= 0x4000;
    }
    if (hasAlpha != 0) {
        flags |= 0x8000;
    }
    return tex_palette_alloc_or_update(palIdx, F5_PTR(void, palDataAddr), flags, colorKeyAddr);
}

s32 hal_MaterialFreeAll(void) {
    s32 i;
    coldtbl_init(inst_rec_count, palette_entry_count_h);
    free_list_pair_push();
    for (i = 1; i < coldtbl_ptr.matCount; i++) {
        F5_PTR_GET(texmat_table, MatSlot)[i].flags = 0;
    }
    return 1;
}

s32 hal_MaterialGetTexSize(u16 matIdx, u16 *outW, u16 *outH) {
    MatSlot *s = F5_PTR(MatSlot, (matIdx * 4) + F5_PTR_ADDR(F5_PTR_GET(texmat_table, MatSlot)));
    if (s->flags & 1) {
        u32 off = s->texIdx * sizeof(TexRecEntry);
        *outW = F5_PTR(TexRecEntry, off + F5_PTR_ADDR(F5_PTR_GET(inst_rec_tbl, TexRecEntry)))->w;
        *outH = F5_PTR(TexRecEntry, off + F5_PTR_ADDR(F5_PTR_GET(inst_rec_tbl, TexRecEntry)))->h;
        return 1;
    }
    return 0;
}

s32 hal_TexAnimBegin(u16 matIdx, HalTexLockRaw *lock) {
    MatSlot *s = F5_PTR(MatSlot, (u32)(matIdx * 4) + F5_PTR_ADDR(F5_PTR_GET(texmat_table, MatSlot)));
    if (s->flags & 1) {
        u16 idx = s->texIdx;
        lock->matIdx = matIdx;
        lock->bufferSize = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].size;
        lock->texels = (s32)F5_PTR_ADDR(F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].ptr, u8));
        lock->colorKey = F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].colorKey;
        lock->texFlags = tex_flags_internal_to_hal(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[idx].flags);
        lock->ownsBuffer = 0;
        return 1;
    }
    return 0;
}

s32 hal_TexAnimUpload(HalTexLock *lock, void *srcBuf) {
    if (F5_PTR_GET(texmat_table, MatSlot)[lock->matIdx].flags & 1) {
        memcpy(F5_PTR_GET(lock->texels, void), srcBuf, lock->bufferSize);
        if (lock->ownsBuffer & 1) {
            heap_free(srcBuf);
        }
        return 1;
    }
    return 0;
}

s32 hal_PaletteWriteRange(u16 palIdx, u8 *srcRgb, u8 startIdx, u8 count, u8 hasAlpha, s32 colorKeyAddr) {
    s32 flags;
    s32 fmtFlags;
    u8 *srcPtr;

    flags = (colorKeyAddr != 0) << 14;
    if (hasAlpha != 0) {
        srcPtr = srcRgb + (startIdx * 4);
        fmtFlags = flags | 0x8000;
    } else {
        fmtFlags = flags;
        srcPtr = srcRgb + (startIdx * 3);
    }
    texture_rec_fill_from_format((u16 *)(F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), palIdx, u8) + (startIdx * 2)), fmtFlags, srcPtr, count, F5_PTR(u8, colorKeyAddr));
    return 1;
}

s32 hal_TexRotatePalette(u16 palIdx, u8 startIdx, u8 count, s8 dir) {
    u16 *pal = (u16 *)F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), palIdx, u8);
    u16 saved, i;
    if (dir < 0) {
        saved = pal[startIdx];
        for (i = startIdx + 1; i < startIdx + count; i++) pal[i - 1] = pal[i];
        pal[i - 1] = saved;
    } else {
        i = startIdx + count - 1;
        saved = pal[(u16)(startIdx + count - 1)];
        while (i > startIdx) { pal[i] = pal[i - 1]; i--; }
        pal[i] = saved;
    }
    return 1;

}

void *hal_MaterialLockTexels(u16 matIdx) {
    return F5_PTR_GET(F5_PTR_GET(inst_rec_tbl, TexRecEntry)[F5_PTR_GET(texmat_table, MatSlot)[matIdx].texIdx].ptr, u8);
}

s32 hal_MaterialUnlockTexels(u16 matIdx, void *texels) {
    return 1;
}

void *hal_PaletteLock(u16 palIdx) {
    return F5_PTR_IDX_LOAD(F5_PTR_GET(palette_table, F5Ptr32), palIdx, u8);
}

s32 hal_PaletteUnlock(u16 palIdx, void *palData) {
    return 1;
}

u16 hal_TexGetPalette(u16 matIdx) {
    MatSlot *s = F5_PTR(MatSlot, (matIdx * 4) + F5_PTR_ADDR(F5_PTR_GET(texmat_table, MatSlot)));
    if (s->flags & 1) {
        return F5_PTR(TexRecEntry, (s->texIdx * sizeof(TexRecEntry)) + F5_PTR_ADDR(F5_PTR_GET(inst_rec_tbl, TexRecEntry)))->pal;
    }
    return 0xFFFF;
}

s32 get_palette_texel_cursor_gap(void) {
    return F5_PTR_GET(ci_palette_rewind_cur, u8) - F5_PTR_GET(texel_rewind_cur, u8);
}

void hal_TexFreeAll(void) {
    heap_free(F5_PTR_GET(inst_rec_tbl, TexRecEntry));
    heap_free(F5_PTR_GET(palette_table, F5Ptr32));
}

s32 coldtbl_bucket_flush_all(u16 texId) {
    TexCacheNode *node;

    node = F5_PTR_IDX_LOAD(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), texId, TexCacheNode);
    if (node != NULL) {
        do {
            TexCacheNode *nextNode = F5_PTR_GET(node->next, TexCacheNode);
            free_list_pair_unlink(F5_PTR_GET(node->chunk, DLChunk));
            if (F5_PTR_GET(node->prev, TexCacheNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(node->prev, TexCacheNode)->next, TexCacheNode, F5_PTR_GET(node->next, TexCacheNode));
            } else {
                F5_PTR_IDX_STORE(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), texId, TexCacheNode, F5_PTR_GET(node->next, TexCacheNode));
            }
            if (F5_PTR_GET(node->next, TexCacheNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(node->next, TexCacheNode)->prev, TexCacheNode, F5_PTR_GET(node->prev, TexCacheNode));
            }
            F5_PTR_SET(node->next, TexCacheNode, F5_PTR_GET(inst_node_freelist_pp, TexCacheNode));
            if (F5_PTR_GET(inst_node_freelist_pp, TexCacheNode) != NULL) {
                F5_PTR_SET(F5_PTR_GET(inst_node_freelist_pp, TexCacheNode)->prev, TexCacheNode, node);
            }
            F5_PTR_SET(node->prev, TexCacheNode, NULL);
            F5_PTR_SET(inst_node_freelist_pp, TexCacheNode, node);
            node = nextNode;
        } while (node != NULL);
    }
    return 1;
}

s32 coldtbl_cache_reset(void) {
    free_list_pair_push();
    return 1;
}

s32 coldtbl_node_pool_init(void) {
    F5_PTR_SET(inst_node_pool_pp, TexCacheNode, heap_alloc(0x3000, 0x80));
    if (F5_PTR_GET(inst_node_pool_pp, TexCacheNode) != NULL) {
        free_list_pair_push();
        return 1;
    }
    return 0;
}

void coldtbl_age_pump(void) {
    u32 i;
    for (i = 0; i < inst_rec_count; i++) {
        TexCacheNode *node = F5_PTR_IDX_LOAD(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), i, TexCacheNode);
        while (node != NULL) {
            TexCacheNode *next = F5_PTR_GET(node->next, TexCacheNode);
            if (node->age < 0x708U) {
                node->age++;
            } else {
                TexCacheNode *head;
                free_list_pair_unlink(F5_PTR_GET(node->chunk, DLChunk));
                if (F5_PTR_GET(node->prev, TexCacheNode) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(node->prev, TexCacheNode)->next, TexCacheNode, F5_PTR_GET(node->next, TexCacheNode));
                } else {
                    F5_PTR_IDX_STORE(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), i, TexCacheNode, F5_PTR_GET(node->next, TexCacheNode));
                }
                if (F5_PTR_GET(node->next, TexCacheNode) != NULL) {
                    F5_PTR_SET(F5_PTR_GET(node->next, TexCacheNode)->prev, TexCacheNode, F5_PTR_GET(node->prev, TexCacheNode));
                }
                head = F5_PTR_GET(inst_node_freelist_pp, TexCacheNode);
                F5_PTR_SET(node->next, TexCacheNode, head);
                if (head != NULL) {
                    F5_PTR_SET(head->prev, TexCacheNode, node);
                }
                F5_PTR_SET(node->prev, TexCacheNode, NULL);
                F5_PTR_SET(inst_node_freelist_pp, TexCacheNode, node);
            }
            node = next;
        }
    }
}

TexCacheNode *coldtbl_find_instance(u16 recIdx, s32 modeFlags) {
#ifdef PC_PORT
    /* PC_PORT: Reject out-of-bounds rec_idx (e.g. 0xFFFF sentinel) before indexing
     * inst_entry_ptrs[recIdx]. N64 has no MMU fault if KSEG0 memory past inst_entry_ptrs
     * reads zero, whereas x86-64 immediately SIGSEGVs dereferencing garbage words. */
    if (recIdx >= inst_rec_count) {
        pc_audit_note_oob_material("coldtbl_find_instance", recIdx, inst_rec_count);
        return NULL;
    }
#endif
    if (F5_PTR_GET(g_dl_lane_head_ptr_slots, void) == (void *)&g_dl_parity_chunk_heads[g_dl_frame_parity]) {
        TexCacheNode *cur = F5_PTR_IDX_LOAD(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), recIdx, TexCacheNode);
        while (cur != NULL) {
            if (cur->flags == (u32)(modeFlags & 7)) {
                if ((((cur->stateId & 0x7F) == 2) && (tex_state_id_edc & 0x80)) ||
                    ((cur->stateId == cur->outMode) && !(tex_state_id_edc & 0x80))) {
                    cur->age = 0;
                    return cur;
                }
            }
            cur = F5_PTR_GET(cur->next, TexCacheNode);
        }
    }
    return NULL;
}

s32 inst_node_alloc_from_freelist_link_at_head(u16 texId) {
    TexCacheNode *node;

    node = F5_PTR_GET(inst_node_freelist_pp, TexCacheNode);
    if (node != NULL) {
        TexCacheNode *nextFree = F5_PTR_GET(node->next, TexCacheNode);
        F5_PTR_SET(inst_node_freelist_pp, TexCacheNode, nextFree);
        if (nextFree != NULL) {
            F5_PTR_SET(nextFree->prev, TexCacheNode, NULL);
        }
        F5_PTR_SET(node->next, TexCacheNode, F5_PTR_IDX_LOAD(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), texId, TexCacheNode));
        if (F5_PTR_GET(node->next, TexCacheNode) != NULL) {
            F5_PTR_SET(F5_PTR_GET(node->next, TexCacheNode)->prev, TexCacheNode, node);
        }
        F5_PTR_IDX_STORE(F5_PTR_GET(inst_entry_ptrs, F5Ptr32), texId, TexCacheNode, node);
    }
    return (s32)node;
}

u16 tex_rec_get_width(u16 texIdx) {
#ifdef PC_PORT
    /* PC_PORT: Guard against OOB texture record index (e.g. 0xFFFF). */
    if (texIdx >= inst_rec_count) {
        pc_audit_note_oob_material("tex_rec_get_width", texIdx, inst_rec_count);
        return 0;
    }
#endif
    return F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].w;
}

u16 tex_rec_get_height(u16 texIdx) {
#ifdef PC_PORT
    /* PC_PORT: Guard against OOB texture record index (e.g. 0xFFFF). */
    if (texIdx >= inst_rec_count) {
        pc_audit_note_oob_material("tex_rec_get_height", texIdx, inst_rec_count);
        return 0;
    }
#endif
    return F5_PTR_GET(inst_rec_tbl, TexRecEntry)[texIdx].h;
}
