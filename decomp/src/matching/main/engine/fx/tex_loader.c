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
    F5_PTR_CELL(u8) mips[8];
    F5_PTR_CELL(void) palette;
    F5_PTR_CELL(char) name;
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
    F5_PTR_CELL(u8) mips[8];
    F5_PTR_CELL(u8) palette;
    F5_PTR_CELL(u8) name;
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
extern s32 drive_ring_post_open(s32, void *, s32, void *, u16);
extern u8 gsys_UnloadResource(s32, s32);
extern u32 drive_entry_stored_size(s32, char *);
extern s32 drive_ring_post_read(s32, void *, s32, s32, s32, void *);
extern u32 drive_entry_size_field_select(s32, char *);
extern s32 sprintf(char *, const char *, ...);
extern char *name_table_entry_walk(char *, char *);
extern TexResource *asset_load_file(char *);
extern char *record_name_field_copy(char *, char *, s32);
extern u16 hal_MaterialCreateAuto(void *, void *, s32);

static inline void Bitmap_Fixup(TexInfo *tex, void *base) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (F5_PTR_GET(tex->mips[i], u8) != NULL) {
            F5_PTR_SET(tex->mips[i], u8, F5_PTR(u8, F5_PTR_ADDR(F5_PTR_GET(tex->mips[i], u8)) + F5_PTR_ADDR(base)));
        }
    }
    if (F5_PTR_GET(tex->palette, void) != NULL) {
        F5_PTR_SET(tex->palette, void, F5_PTR(void, F5_PTR_ADDR(F5_PTR_GET(tex->palette, void)) + F5_PTR_ADDR(base)));
    }
    if (F5_PTR_GET(tex->name, char) != NULL) {
        F5_PTR_SET(tex->name, char, F5_PTR(char, F5_PTR_ADDR(F5_PTR_GET(tex->name, char)) + F5_PTR_ADDR(base)));
    }
}

u16 *tex_load_pack(char *path, char *namePrefix, u16 *outIds, s32 texFlags, s32 groupStride) {
    HalMaterial mat;
    u8 *data;
    u32 size;
    s32 slot;
    BitmapRes *rec;
    u32 off;
    s32 count;
    u16 *ids;
    s32 i;

    size = drive_entry_stored_size(g_data_drive, path);
    data = (u8 *)heap_alloc(size, 4);
    if (data == NULL) {
        data = (u8 *)heap_alloc(size, 0);
    }
    size = drive_entry_size_field_select(g_data_drive, path);
    slot = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, path, 0);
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

    ids = outIds;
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
        if (groupStride == 0 || i % groupStride == 0) {
            rec->tex.flags |= texFlags;
            if (namePrefix != NULL) {
                sprintf(mat.name, "%s%d", namePrefix, i);
                F5_PTR_SET(rec->tex.name, char, mat.name);
            } else {
                record_name_field_copy(mat.name, F5_PTR_GET(rec->tex.name, char), 0x10);
            }
            ids[i] = hal_MaterialCreateAuto(&mat, &rec->tex, 0);
        } else {
            ids[i] = ids[i - (i % groupStride)];
        }
        off += (rec->size + 7) & ~3;
        rec = (BitmapRes *)(data + off);
    }

    if (outIds == NULL) {
        ids[i] = 0xFFFF;
    }
    heap_free(data);
    return ids;
}

void tex_load_strip_frames(char *path, char *namePrefix, u16 frameHeight, u16 *outIds, s32 maxFrames, s32 texFlags) {
    HalMaterial mat;
    u32 length;
    BitmapRes *data;
    s32 slot;
    s32 frames;
    s32 rowBytes;
    s32 i;

    length = drive_entry_stored_size(g_data_drive, path);
    data = (BitmapRes *)heap_alloc(length, 0);
    slot = drive_ring_post_open(g_GameThreadId, 0, g_data_drive, path, 0);
    drive_ring_post_read(g_GameThreadId, 0, slot, 0, length, data);
    gsys_UnloadResource(g_GameThreadId, slot);

    Bitmap_Fixup(&data->tex, &data->tex);

    frames = data->tex.height / (s32)frameHeight;
    if (frames > maxFrames) {
        frames = maxFrames;
    }
    data->tex.height = frameHeight;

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

    rowBytes *= (s32)frameHeight;

    mat.flags = 1;
    mat.scaleU = 0.2f;
    mat.scaleV = 1.0f;
    mat.extraFlags = 0;
    mat.active = 1;
    data->tex.flags |= texFlags;

    for (i = 0; i < frames; i++) {
        sprintf(mat.name, "%s_%d", namePrefix, i);
        name_table_entry_walk(F5_PTR_GET(data->tex.name, char), mat.name);
        *outIds = hal_MaterialCreateAuto(&mat, &data->tex, 0);
        F5_PTR_ADD(data->tex.mips[0], u8, rowBytes);
        outIds++;
    }
    heap_free(data);
}

void tex_hdr_relocate(TexHeader *hdr, void *base) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (F5_PTR_GET(hdr->mips[i], u8) != NULL) {
            F5_PTR_ADD(hdr->mips[i], u8, F5_PTR_ADDR(base));
        }
    }
    if (F5_PTR_GET(hdr->palette, u8) != NULL) {
        F5_PTR_ADD(hdr->palette, u8, F5_PTR_ADDR(base));
    }
    if (F5_PTR_GET(hdr->name, u8) != NULL) {
        F5_PTR_ADD(hdr->name, u8, F5_PTR_ADDR(base));
    }
}

static inline void fixup_tex(TexHeader *hdr, u32 base) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (F5_PTR_GET(hdr->mips[i], u8) != NULL) {
            F5_PTR_ADD(hdr->mips[i], u8, base);
        }
    }
    if (F5_PTR_GET(hdr->palette, u8) != NULL) {
        F5_PTR_ADD(hdr->palette, u8, base);
    }
    if (F5_PTR_GET(hdr->name, u8) != NULL) {
        F5_PTR_ADD(hdr->name, u8, base);
    }
}

u16 tex_load_single(char *path, char *nameOverride, u16 texFlags) {
    HalMaterialDesc desc;
    TexResource *res = asset_load_file(path);
    u16 ret;
    fixup_tex(&res->hdr, F5_PTR_ADDR(&res->hdr));
    desc.flags = 1;
    desc.extraFlags = 0;
    desc.active = 1;
    desc.scaleU = 0.2f;
    desc.scaleV = 1.0f;
    res->hdr.flags |= texFlags;
    if (nameOverride != NULL) {
        record_name_field_copy(desc.name, nameOverride, 16);
        F5_PTR_SET(res->hdr.name, u8, (u8 *)desc.name);
    } else {
        record_name_field_copy(desc.name, (char *)F5_PTR_GET(res->hdr.name, u8), 16);
    }
    ret = hal_MaterialCreateAuto(&desc, &res->hdr, 0);
    heap_free(res);
    return ret;
}
