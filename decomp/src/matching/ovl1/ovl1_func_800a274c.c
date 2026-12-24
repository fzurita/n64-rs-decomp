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

typedef struct NameList9 {
    char *s[9];
} NameList9;

typedef struct HalMat {
    u16 flags;
    u8 pad02[0x12];
    char name[0x14];
} HalMat;

typedef struct TexInfo {
    u8 pad00[0x24];
    char *name;
    u8 pad28[0x06];
    u16 flags;
} TexInfo;

typedef struct TexFile {
    u32 hdr;
    TexInfo tex;
} TexFile;

typedef struct IconLayer {
    u8 pad00[0x08];
    u16 cols;
    u16 rows;
    u16 *tiles;
    u8 pad10[0x04];
    u32 flags;
    u8 pad18[0x0C];
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} IconLayer;

extern void func_8000227c(void *);
extern void func_80007d2c(char *, char *);
extern void func_80007ff0(void *, s32, s32);
extern u16 func_8001d284(HalMat *, void *, s32);
extern s32 sprintf(char *, char *, ...);
extern void func_8004cc88(void *, void *);
extern void func_80058cc0(s32, IconLayer *, s32);
extern TexFile *func_800592ac(char *);

extern NameList9 ovl1_D_80096b24;
extern char ovl1_D_80096b48[];
extern f32 ovl1_D_800bda44[];
extern f32 ovl1_D_800bda68[];
extern IconLayer ovl1_D_800bf110[];
extern u16 ovl1_D_800bf2c0[];

void ovl1_func_800a274c(s32 pool) {
    char path[0x20];
    NameList9 names;
    HalMat mat;
    u32 i;

    names = ovl1_D_80096b24;
    for (i = 0; i < 9; i++) {
        TexFile *tf;
        TexInfo *tex;

        sprintf(path, ovl1_D_80096b48, names.s[i]);
        tf = func_800592ac(path);
        tex = &tf->tex;
        func_8004cc88(tex, tex);
        mat.flags = 1;
        func_80007d2c(mat.name, tex->name);
        tex->flags = 0x2004;
        ovl1_D_800bf2c0[i] = func_8001d284(&mat, tex, 1);
        func_80007ff0(&ovl1_D_800bf110[i], 0, 0x30);
        ovl1_D_800bf110[i].tiles = &ovl1_D_800bf2c0[i];
        ovl1_D_800bf110[i].rows = 1;
        ovl1_D_800bf110[i].cols = 1;
        ovl1_D_800bf110[i].sx = ovl1_D_800bda44[i];
        ovl1_D_800bf110[i].sy = ovl1_D_800bda68[i];
        ovl1_D_800bf110[i].flags = 3;
        ovl1_D_800bf110[i].r = 0;
        ovl1_D_800bf110[i].g = 0;
        ovl1_D_800bf110[i].b = 0;
        ovl1_D_800bf110[i].a = 0xFF;
        func_80058cc0(pool, &ovl1_D_800bf110[i], 0xA);
        func_8000227c(tf);
    }
}
