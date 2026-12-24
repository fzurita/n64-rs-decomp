typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 *mips[8];
    void *f20;
    char *name;
    s16 width;
    s16 height;
    u16 f2C;
    u16 flags;
} TexInfo;

typedef struct {
    u32 size;
    TexInfo tex;
} BitmapRes;

typedef struct {
    s16 f0;
    f32 f4;
    f32 f8;
    s32 fC;
    s8 f10;
    u8 pad11[3];
    char name[0x14];
} HalMaterial;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern s32 func_800051dc(s32, s32, s32, char *, s32);
extern u8 func_800053a0(s32, s32);
extern u32 func_8000548c(s32, char *);
extern u8 func_800055a0(s32, s32, s32, s32, u32, void *);
extern u32 func_80005864(s32, char *);
extern char *record_name_field_copy(char *, char *, s32);
extern u32 func_8001d284(HalMaterial *, TexInfo *, s32);
extern s32 sprintf(char *, const char *, ...);

extern s32 D_801288cc;
extern s32 D_801294f0;

static inline void Bitmap_Fixup(TexInfo *tex, void *base) {
    s32 i;
    for (i = 0; i < 8; i++) {
        if (tex->mips[i] != NULL) {
            tex->mips[i] = (u8 *)((u32)tex->mips[i] + (u32)base);
        }
    }
    if (tex->f20 != NULL) {
        tex->f20 = (void *)((u32)tex->f20 + (u32)base);
    }
    if (tex->name != NULL) {
        tex->name = (char *)((u32)tex->name + (u32)base);
    }
}

u16 *func_8004c6f0(char *arg0, char *arg1, u16 *arg2, s32 arg3, s32 arg4) {
    HalMaterial mat;
    u8 *data;
    u32 size;
    s32 slot;
    BitmapRes *rec;
    u32 off;
    s32 count;
    u16 *ids;
    s32 i;

    size = func_8000548c(D_801288cc, arg0);
    data = (u8 *)func_800020c0(size, 4);
    if (data == NULL) {
        data = (u8 *)func_800020c0(size, 0);
    }
    size = func_80005864(D_801288cc, arg0);
    slot = func_800051dc(D_801294f0, 0, D_801288cc, arg0, 0);
    func_800055a0(D_801294f0, 0, slot, 0, size, data);
    func_800053a0(D_801294f0, slot);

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
        ids = (u16 *)func_800020c0((count + 1) * 2, 0);
    }

    mat.f0 = 1;
    mat.f4 = 0.2f;
    mat.f8 = 1.0f;
    mat.fC = 0;
    mat.f10 = 1;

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
            ids[i] = func_8001d284(&mat, &rec->tex, 0);
        } else {
            ids[i] = ids[i - (i % arg4)];
        }
        off += (rec->size + 7) & ~3;
        rec = (BitmapRes *)(data + off);
    }

    if (arg2 == NULL) {
        ids[i] = 0xFFFF;
    }
    func_8000227c(data);
    return ids;
}
