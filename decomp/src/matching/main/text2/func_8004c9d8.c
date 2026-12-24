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
    s32 size;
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
extern char *func_80007d2c(char *, char *);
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

void func_8004c9d8(char *arg0, char *arg1, u16 arg2, u16 *arg3, s32 arg4, s32 arg5) {
    HalMaterial mat;
    u32 length;
    BitmapRes *data;
    s32 slot;
    s32 frames;
    s32 rowBytes;
    s32 i;

    length = func_8000548c(D_801288cc, arg0);
    data = (BitmapRes *)func_800020c0(length, 0);
    slot = func_800051dc(D_801294f0, 0, D_801288cc, arg0, 0);
    func_800055a0(D_801294f0, 0, slot, 0, length, data);
    func_800053a0(D_801294f0, slot);

    Bitmap_Fixup(&data->tex, &data->tex);

    frames = data->tex.height / (s32)arg2;
    if (frames > arg4) {
        frames = arg4;
    }
    data->tex.height = arg2;

    switch (data->tex.flags & 0xF) {
    case 0:
        rowBytes = (data->tex.width + 1) >> 1;
        break;
    case 1:
        rowBytes = data->tex.width;
        break;
    case 2:
        rowBytes = data->tex.width * 2;
        break;
    case 3:
        if (data->tex.flags & 0x8000) {
            rowBytes = data->tex.width * 4;
        } else {
            rowBytes = data->tex.width * 3;
        }
        break;
    case 4:
        if (data->tex.flags & 0x8000) {
            rowBytes = data->tex.width;
        } else {
            rowBytes = (data->tex.width + 1) >> 1;
        }
        break;
    case 5:
        rowBytes = data->tex.width;
        break;
    default:
        rowBytes = 0;
        break;
    }

    rowBytes *= (s32)arg2;

    mat.f0 = 1;
    mat.f4 = 0.2f;
    mat.f8 = 1.0f;
    mat.fC = 0;
    mat.f10 = 1;
    data->tex.flags |= arg5;

    for (i = 0; i < frames; i++) {
        sprintf(mat.name, "%s_%d", arg1, i);
        func_80007d2c(data->tex.name, mat.name);
        *arg3 = func_8001d284(&mat, &data->tex, 0);
        data->tex.mips[0] += rowBytes;
        arg3++;
    }
    func_8000227c(data);
}
