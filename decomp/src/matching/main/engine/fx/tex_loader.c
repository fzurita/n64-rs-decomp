/* Merged Pure-C TU: main/engine/fx/tex_loader (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"

enum HalTexFormat {
    HALTEX_CI4    = 0,
    HALTEX_CI8    = 1,
    HALTEX_RGBA16 = 2,
    HALTEX_RGBA32 = 3,
    HALTEX_I4     = 4,
    HALTEX_I8     = 5
};

typedef struct {
    u8 *mips[8];
    void *palette;
    char *name;
    s16 width;
    s16 height;
    u16 numMips;
    u16 flags;
} TexInfo;
typedef struct {
    u32 size;
    TexInfo tex;
} BitmapRes;
typedef struct {
    s16 flags;
    f32 scaleU;
    f32 scaleV;
    s32 extraFlags;
    s8 active;
    u8 pad11[3];
    char name[0x14];
} HalMaterial;
typedef struct {
    s16 flags;
    u16 pad2;
    f32 scaleU;
    f32 scaleV;
    s32 extraFlags;
    u8 active;
    u8 pad11[3];
    char name[16];
} HalMaterialDesc;
typedef struct {
    u8 *mips[8];
    u8 *palette;
    u8 *name;
    u8 pad28[6];
    u16 flags;
} TexHeader;
typedef struct {
    u32 size;
    TexHeader hdr;
} TexResource;

extern s32 g_data_drive;
extern s32 g_GameThreadId;

extern void *heap_alloc(s32, s32);
extern void heap_free(void *);
extern s32 drive_ring_post_open(s32, s32, s32, char *, s32);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern u8 drive_ring_post_read(s32, s32, s32, s32, u32, void *);
extern u32 drive_entry_size_field_select(s32, char *);
extern s32 sprintf(char *, const char *, ...);
extern char *name_table_entry_walk(char *, char *);
extern TexResource *asset_load_file(char *);

static inline void Bitmap_Fixup(TexInfo *tex, void *base) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (tex->mips[i] != NULL) {
            tex->mips[i] = (u8 *)((u32)tex->mips[i] + (u32)base);
        }
    }
    if (tex->palette != NULL) {
        tex->palette = (void *)((u32)tex->palette + (u32)base);
    }
    if (tex->name != NULL) {
        tex->name = (char *)((u32)tex->name + (u32)base);
    }
}

u16 *tex_load_pack(char *arg0, char *arg1, u16 *arg2, s32 arg3, s32 arg4) {
    extern char *record_name_field_copy(char *, char *, s32);
    extern u32 hal_MaterialCreateAuto(HalMaterial *, TexInfo *, s32);

    HalMaterial mat;
    u8 *data;
    u32 size;
    s32 slot;
    BitmapRes *rec;
    u32 off;
    s32 count;
    u16 *ids;
    s32 i;

    size = drive_entry_stored_size(g_data_drive, arg0);
    data = (u8 *)heap_alloc(size, 4);
    if (data == NULL) {
        data = (u8 *)heap_alloc(size, 0);
    }
    size = drive_entry_size_field_select(g_data_drive, arg0);
    slot = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, arg0, 0);
    drive_ring_post_read(g_GameThreadId, 0, slot, 0, size, data);
    gsys_UnloadResource(g_GameThreadId, slot);

    rec = (BitmapRes *)data;
    off = 0;
    count = 0;
    while (off < size - 0x10) {
        off += (rec->size + 7) & ~3;
        rec = (BitmapRes *)(data + off);
        count++;
    }

    ids = arg2;
    if (ids == NULL) {
        ids = (u16 *)heap_alloc((count + 1) * 2, 0);
    }

    mat.flags = 1;
    mat.scaleU = 0.2f;
    mat.scaleV = 1.0f;
    mat.extraFlags = 0;
    mat.active = 1;

    rec = (BitmapRes *)data;
    off = 0;
    for (i = 0; i < count; i++) {
        Bitmap_Fixup(&rec->tex, &rec->tex);
        if (arg4 == 0 || i % arg4 == 0) {
            rec->tex.flags |= arg3;
            if (arg1 != NULL) {
                sprintf(mat.name, "%s%d", arg1, i);
                rec->tex.name = mat.name;
            } else {
                record_name_field_copy(mat.name, rec->tex.name, 0x10);
            }
            ids[i] = hal_MaterialCreateAuto(&mat, &rec->tex, 0);
        } else {
            ids[i] = ids[i - (i % arg4)];
        }
        off += (rec->size + 7) & ~3;
        rec = (BitmapRes *)(data + off);
    }

    if (arg2 == NULL) {
        ids[i] = 0xFFFF;
    }
    heap_free(data);
    return ids;
}

void tex_load_strip_frames(char *arg0, char *arg1, u16 arg2, u16 *arg3, s32 arg4, s32 arg5) {
    extern u32 hal_MaterialCreateAuto(HalMaterial *, TexInfo *, s32);

    HalMaterial mat;
    u32 length;
    BitmapRes *data;
    s32 slot;
    s32 frames;
    s32 rowBytes;
    s32 i;

    length = drive_entry_stored_size(g_data_drive, arg0);
    data = (BitmapRes *)heap_alloc(length, 0);
    slot = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, arg0, 0);
    drive_ring_post_read(g_GameThreadId, 0, slot, 0, length, data);
    gsys_UnloadResource(g_GameThreadId, slot);

    Bitmap_Fixup(&data->tex, &data->tex);

    frames = data->tex.height / (s32)arg2;
    if (frames > arg4) {
        frames = arg4;
    }
    data->tex.height = arg2;

    switch (data->tex.flags & 0xF) {
    case HALTEX_CI4:
        rowBytes = (data->tex.width + 1) >> 1;
        break;
    case HALTEX_CI8:
        rowBytes = data->tex.width;
        break;
    case HALTEX_RGBA16:
        rowBytes = data->tex.width * 2;
        break;
    case HALTEX_RGBA32:
        if (data->tex.flags & 0x8000) {
            rowBytes = data->tex.width * 4;
        } else {
            rowBytes = data->tex.width * 3;
        }
        break;
    case HALTEX_I4:
        if (data->tex.flags & 0x8000) {
            rowBytes = data->tex.width;
        } else {
            rowBytes = (data->tex.width + 1) >> 1;
        }
        break;
    case HALTEX_I8:
        rowBytes = data->tex.width;
        break;
    default:
        rowBytes = 0;
        break;
    }

    rowBytes *= (s32)arg2;

    mat.flags = 1;
    mat.scaleU = 0.2f;
    mat.scaleV = 1.0f;
    mat.extraFlags = 0;
    mat.active = 1;
    data->tex.flags |= arg5;

    for (i = 0; i < frames; i++) {
        sprintf(mat.name, "%s_%d", arg1, i);
        name_table_entry_walk(data->tex.name, mat.name);
        *arg3 = hal_MaterialCreateAuto(&mat, &data->tex, 0);
        data->tex.mips[0] += rowBytes;
        arg3++;
    }
    heap_free(data);
}

void tex_hdr_relocate(s32 *arg0, s32 arg1) {
    s32 *var_v1;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_a2;

    var_a2 = 0;
    var_v1 = arg0;
    do {
        temp_v0 = *var_v1;
        var_a2 += 1;
        if (temp_v0 != 0) {
            *var_v1 = temp_v0 + arg1;
        }
        var_v1 += 1;
    } while (var_a2 < 8);
    temp_v0_2 = (*(s32 *)((s8 *)(arg0) + (0x20)));
    if (temp_v0_2 != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x20))) = (s32) (temp_v0_2 + arg1);
    }
    temp_v0_3 = (*(s32 *)((s8 *)(arg0) + (0x24)));
    if (temp_v0_3 != 0) {
        (*(s32 *)((s8 *)(arg0) + (0x24))) = (s32) (temp_v0_3 + arg1);
    }
}

static inline void fixup_tex(TexHeader *hdr, u32 base) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (hdr->mips[i] != NULL) {
            hdr->mips[i] += base;
        }
    }
    if (hdr->palette != NULL) {
        hdr->palette += base;
    }
    if (hdr->name != NULL) {
        hdr->name += base;
    }
}

u16 tex_load_single(char *arg0, char *arg1, u16 arg2) {
    extern void record_name_field_copy(char *, char *, s32);
    extern u16 hal_MaterialCreateAuto(HalMaterialDesc *, void *, s32);

    HalMaterialDesc desc;
    TexResource *res = asset_load_file(arg0);
    u16 ret;
    fixup_tex(&res->hdr, (u32)&res->hdr);
    desc.flags = 1;
    desc.extraFlags = 0;
    desc.active = 1;
    desc.scaleU = 0.2f;
    desc.scaleV = 1.0f;
    res->hdr.flags |= arg2;
    if (arg1 != NULL) {
        record_name_field_copy(desc.name, arg1, 16);
        res->hdr.name = (u8 *)desc.name;
    } else {
        record_name_field_copy(desc.name, (char *)res->hdr.name, 16);
    }
    ret = hal_MaterialCreateAuto(&desc, &res->hdr, 0);
    heap_free(res);
    return ret;
}
