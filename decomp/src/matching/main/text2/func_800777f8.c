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
    u16 flags;
    u16 pad_2;
    f32 scaleU;
    f32 scaleV;
    s32 pad_c;
    s32 pad_10;
    char name[16];
} HalMaterial;

typedef struct {
    void *mip[9];
    char *name;
    u16 width;
    u16 height;
    u8 mipCount;
    u8 pad_2d;
    u16 flags;
    u8 colourKey[3];
    u8 pad_33;
} HalTexInfo;

typedef struct {
    u8 pad_0[4];
    u16 width;
    u16 height;
    u8 colourKey[3];
    u8 pad_b;
    u8 data[1];
} HalImage;

extern const HalMaterial D_80034c0c;
extern char D_80034c30[];
extern char *D_80094150[];
extern u16 D_8012b540[];
extern u16 D_8012b550[];
extern void func_80007ff0(void *, s32, s32);
extern s32 sprintf(char *, const char *, ...);
extern HalImage *func_800592ac(char *);
extern u16 func_8001d284(HalMaterial *, HalTexInfo *, s32);
extern void func_8000227c(void *);

void func_800777f8(u8 skipSolid) {
    char path[64];
    HalMaterial mat = D_80034c0c;
    HalTexInfo tex;
    u32 i;

    func_80007ff0(&tex, 0, sizeof(HalTexInfo));
    tex.name = D_80034c30;
    tex.mipCount = 1;
    for (i = 0; i < 6; i++) {
        HalImage *img;
        sprintf(path, "fonts/%s", D_80094150[i]);
        img = func_800592ac(path);
        tex.colourKey[0] = img->colourKey[0];
        tex.colourKey[1] = img->colourKey[1];
        tex.colourKey[2] = img->colourKey[2];
        tex.width = img->width;
        tex.height = img->height;
        tex.name[0] = 'X';
        tex.name[1] = '0' + i;
        mat.name[0] = 'X';
        mat.name[1] = '0' + i;
        tex.mip[0] = img->data;
        mat.name[2] = 'A';
        tex.name[2] = 'A';
        tex.flags = 0x8002;
        D_8012b550[i] = func_8001d284(&mat, &tex, 0);
        if (skipSolid == 0) {
            mat.name[2] = 'S';
            tex.name[2] = 'S';
            tex.flags = 0x4002;
            D_8012b540[i] = func_8001d284(&mat, &tex, 0);
        } else {
            D_8012b540[i] = D_8012b550[i];
        }
        func_8000227c(img);
    }
}
