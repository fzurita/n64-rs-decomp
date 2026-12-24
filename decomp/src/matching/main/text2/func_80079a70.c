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
    u8 pad0[8];
    u16 count;
    u16 padA;
    u16 *idx;
    u32 *verts;
    u32 flags;
} TextObj_80079a70;
typedef struct {
    u8 pad0[0x1F];
    u8 f1F;
    u8 pad20[0x10];
    u32 mask;
    TextObj_80079a70 *objs[20];
    u8 pad84[0x14];
    s16 pos[20][2];
    u16 maxChars;
    u16 padEA;
    u32 *vertBuf;
    u16 *idxBuf;
    void *layer;
} Font_80079a70;
extern void func_800590cc(void *, void *, s32);
extern void func_80077e78(u16, TextObj_80079a70 *, u16, char *, s16, s16);
extern Font_80079a70 *D_80094ff0[];
TextObj_80079a70 *func_80079a70(u16 arg0, char *arg1, u16 arg2, s16 arg3, s16 arg4) {
    Font_80079a70 *f = D_80094ff0[arg0];
    TextObj_80079a70 *o;
    f->mask |= 1 << arg2;
    f->pad84[arg2] = f->f1F;
    o = f->objs[arg2];
    o->verts = f->vertBuf + f->maxChars * arg2;
    o->idx = f->idxBuf + f->maxChars * arg2;
    func_80077e78(arg0, o, f->maxChars, arg1, arg3, arg4);
    if (f->layer != NULL) {
        func_800590cc(f->layer, f->objs[arg2], o->count != 0);
    }
    if (f->f1F == 0) {
        o->flags |= 1;
    }
    f->pos[arg2][0] = arg3;
    f->pos[arg2][1] = arg4;
    return f->objs[arg2];
}
