/* @rodata_f32 0x3f800000=D_800009c0 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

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
} MatSlot;

extern void record_name_field_copy(char *, char *, s32);
extern u16 func_8001a19c(HalTexInfo *, void *, u16, u16, u16, u8, u8, u16, u32 *, void *);
extern char (*D_80105f9c)[16];
extern MatProps *D_80107fa4;
extern MatSlot *D_8010c034;
extern u16 D_8010c4ac;

u16 func_8001cab8(s32 idx, HalMaterial *mat, HalTexInfo *tex, u8 reset, u8 reuseTex) {
    if (idx != D_8010c4ac && idx != 0xFFFF) {
        if (reset) {
            mat->props.unkC = 0;
            mat->props.unk10 = 0;
            mat->flags = 2;
            mat->props.scaleU = 1.0f;
            mat->props.scaleV = 1.0f;
        }
        if (tex != NULL) {
            u16 handle = func_8001a19c(tex, tex->mip, tex->width, tex->height, tex->flags,
                                       tex->mipCount, tex->alphaPlaneShift,
                                       reuseTex ? D_8010c034[idx].texture : 0xFFFF,
                                       &tex->colourKey, tex->palette);
            if (handle == 0xFFFF) {
                return 0xFFFF;
            }
            mat->texture = handle;
            mat->flags |= 1;
        }
        if (D_80107fa4 != NULL) {
            D_80107fa4[idx] = mat->props;
        }
        if (D_80105f9c != NULL) {
            record_name_field_copy(D_80105f9c[idx], mat->name, 16);
        }
        D_8010c034[idx].flags = mat->flags;
        D_8010c034[idx].texture = mat->texture;
        return idx;
    }
    return 0xFFFF;
}
