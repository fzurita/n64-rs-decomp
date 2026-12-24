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
    const char *name;
    s16 width;
    s16 height;
    u8 mipCount;
    u8 pad_2d[2];
    u8 flags;
    s32 pad_30;
} HalTexInfo;

typedef struct {
    void *prev;
    void *next;
    s16 rows;
    s16 cols;
    u16 *tiles;
    void *positions;
    s32 flags;
    f32 x;
    f32 y;
    f32 fog;
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
    u16 matID;
    u16 pad_32;
} GlowLayer;

extern void *func_800020c0(s32, s32);
extern void func_80007ff0(void *, s32, s32);
extern u16 func_8001d284(HalMaterial *, HalTexInfo *, s32);
extern void func_8000227c(void *);

GlowLayer *func_80079638(s16 xsize, s16 ysize) {
    HalMaterial mat = { 1, 0, 1.0f, 1.0f, 0, 0, "ZA_fnt" };
    HalTexInfo tex_info = { { NULL }, "ZA_fnt", 0, 0, 1, { 0, 0 }, 5, 0 };
    GlowLayer *b;
    b = func_800020c0(sizeof(GlowLayer), 0);
    func_80007ff0(b, 0, sizeof(GlowLayer));
    tex_info.width = xsize;
    tex_info.height = ysize;
    tex_info.mip[0] = func_800020c0(xsize * ysize, 0);
    func_80007ff0(tex_info.mip[0], 0xFF, xsize * ysize);
    b->matID = func_8001d284(&mat, &tex_info, 0);
    func_8000227c(tex_info.mip[0]);
    b->prev = b->next = NULL;
    b->rows = b->cols = 1;
    b->x = b->y = 0.0f;
    b->scaleX = b->scaleY = 1.0f;
    b->fog = 0.0f;
    b->flags = 3;
    b->tiles = &b->matID;
    b->positions = NULL;
    b->rgba[0] = b->rgba[1] = b->rgba[2] = b->rgba[3] = 0xFF;
    return b;
}
