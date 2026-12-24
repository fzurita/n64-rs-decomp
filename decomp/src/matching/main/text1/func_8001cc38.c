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
    u16 texture;
} MatSlot;

typedef struct {
    u16 f0;
    u8 pad2[6];
    u16 w;
    u16 h;
    u8 padC[0x18];
} Elem24;

typedef struct {
    u8 pad0[0x28];
    s16 width;
    s16 height;
    u8 pad2C[2];
    u16 flags;
} HalTexInfo;

extern u16 func_8001917c(u16);
extern u8 func_8001ca04(u16);
extern u16 func_8001cab8(s32, void *, HalTexInfo *, u8, u8);
extern MatSlot *D_8010c034;
extern Elem24 *D_8011ab08;

static __inline__ void get_tex_size(u16 idx, s16 *w, s16 *h) {
    u16 tid = D_8010c034[idx].texture;
    *w = D_8011ab08[tid].w;
    *h = D_8011ab08[tid].h;
}

static __inline__ s32 check_tex_flags(u16 tid, u16 flags) {
    return (func_8001917c(D_8011ab08[tid].f0) == flags);
}

u16 func_8001cc38(u16 idx, void *tmpl, HalTexInfo *tex, u8 reset) {
    u16 flags = D_8010c034[idx].flags;
    if (flags == 0) {
        return 0xFFFF;
    }
    if (flags & 1) {
        if (tex != NULL) {
            s16 w, h;
            get_tex_size(idx, &w, &h);
            if (w == tex->width && h == tex->height && check_tex_flags(D_8010c034[idx].texture, tex->flags)) {
                return func_8001cab8(idx, tmpl, tex, reset, 1);
            }
        }
    } else if (tex == NULL) {
        return func_8001cab8(idx, tmpl, NULL, reset, 0);
    }
    if (!func_8001ca04(idx)) {
        return 0xFFFF;
    }
    return func_8001cab8(idx, tmpl, tex, reset, 0);
}
