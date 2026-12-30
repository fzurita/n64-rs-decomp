/* Merged Pure-C TU: main/engine/fx/tex_loader (4 TUs, profile=gcc281_o2_nofix4300_asn64) */
#include "types.h"
#include "rs_types.h"

enum HalTexFormat {
    HALTEX_CI4    = 0,
    HALTEX_CI8    = 1,
    HALTEX_RGBA16 = 2,
    HALTEX_RGBA32 = 3,
    HALTEX_I4     = 4,
    HALTEX_I8     = 5
};

typedef struct {
    u32 size;
    HalTexInfo tex;
} BitmapRes;
typedef struct {
    s16 flags;
    f32 scaleU;
    f32 scaleV;
    s32 extraFlags;
    u8 active;
    u8 pad11[3];
    char name[0x14];
} HalMaterialDesc;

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
extern BitmapRes *asset_load_file(char *);
extern char *record_name_field_copy(char *, char *, s32);
extern u16 hal_MaterialCreateAuto(void *, void *, s32);

static inline void Bitmap_Fixup(HalTexInfo *tex, void *base) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (F5_PTR_GET(tex->mip[i], u8) != NULL) {
            F5_PTR_SET(tex->mip[i], u8, F5_PTR(u8, F5_PTR_ADDR(F5_PTR_GET(tex->mip[i], u8)) + F5_PTR_ADDR(base)));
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
    HalMaterialDesc mat;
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
    HalMaterialDesc mat;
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

    frames = (s16)data->tex.height / (s32)frameHeight;
    if (frames > maxFrames) {
        frames = maxFrames;
    }
    data->tex.height = frameHeight;

    switch (data->tex.flags & 0xF) {
    case HALTEX_CI4:
        rowBytes = ((s16)data->tex.width + 1) >> 1;
        break;
    case HALTEX_CI8:
        rowBytes = (s16)data->tex.width;
        break;
    case HALTEX_RGBA16:
        rowBytes = (s16)data->tex.width * 2;
        break;
    case HALTEX_RGBA32:
        if (data->tex.flags & 0x8000) {
            rowBytes = (s16)data->tex.width * 4;
        } else {
            rowBytes = (s16)data->tex.width * 3;
        }
        break;
    case HALTEX_I4:
        if (data->tex.flags & 0x8000) {
            rowBytes = (s16)data->tex.width;
        } else {
            rowBytes = ((s16)data->tex.width + 1) >> 1;
        }
        break;
    case HALTEX_I8:
        rowBytes = (s16)data->tex.width;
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
        F5_PTR_ADD(data->tex.mip[0], u8, rowBytes);
        outIds++;
    }
    heap_free(data);
}

void tex_hdr_relocate(HalTexInfo *hdr, void *base) {
    s32 i;

    for (i = 0; i < 8; i++) {
        if (F5_PTR_GET(hdr->mip[i], u8) != NULL) {
            F5_PTR_ADD(hdr->mip[i], u8, F5_PTR_ADDR(base));
        }
    }
    if (F5_PTR_GET(hdr->palette, u8) != NULL) {
        F5_PTR_ADD(hdr->palette, u8, F5_PTR_ADDR(base));
    }
    if (F5_PTR_GET(hdr->name, u8) != NULL) {
        F5_PTR_ADD(hdr->name, u8, F5_PTR_ADDR(base));
    }
}

static inline void fixup_tex(HalTexInfo *hdr, u32 base) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (F5_PTR_GET(hdr->mip[i], u8) != NULL) {
            F5_PTR_ADD(hdr->mip[i], u8, base);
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
    BitmapRes *res = asset_load_file(path);
    u16 ret;
    fixup_tex(&res->tex, F5_PTR_ADDR(&res->tex));
    desc.flags = 1;
    desc.extraFlags = 0;
    desc.active = 1;
    desc.scaleU = 0.2f;
    desc.scaleV = 1.0f;
    res->tex.flags |= texFlags;
    if (nameOverride != NULL) {
        record_name_field_copy(desc.name, nameOverride, 16);
        F5_PTR_SET(res->tex.name, char, desc.name);
    } else {
        record_name_field_copy(desc.name, F5_PTR_GET(res->tex.name, char), 16);
    }
    ret = hal_MaterialCreateAuto(&desc, &res->tex, 0);
    heap_free(res);
    return ret;
}
