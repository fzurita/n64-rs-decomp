/* @rodata_f32 0x3e4ccccd=D_80031e48 0x3f800000=D_80031e4c */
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
    s16 unk0;
    s16 pad2;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    s8 unk10;
    u8 pad11[0x28 - 0x11];
} ObjDesc;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern s32 func_800051dc(s32, s32, s32, s32, s32);
extern u8 func_800053a0(s32, s32);
extern u32 func_8000548c(s32, s32);
extern u8 func_800055a0(s32, s32, s32, s32, s32, void *);
extern u16 func_8001d284(ObjDesc *, void *, s32);
extern s32 func_8004cc88(void *, void *);
extern u16 D_80128840;
extern s32 D_801288cc;
extern s32 D_801294f0;

u16 func_8004bbf8(s32 arg0) {
    ObjDesc sp;
    s32 sz;
    s32 handle;
    void *buf;
    void *p;

    sz = func_8000548c(D_801288cc, arg0);
    buf = func_800020c0(sz, 0);
    handle = func_800051dc(D_801294f0, 0, D_801288cc, arg0, 0);
    func_800055a0(D_801294f0, 0, handle, 0, sz, buf);
    func_800053a0(D_801294f0, handle);
    p = (u8 *)buf + 4;
    func_8004cc88(p, p);
    sp.unk0 = 1;
    sp.unkC = 0;
    sp.unk10 = 1;
    sp.unk4 = 0.2f;
    sp.unk8 = 1.0f;
    *(u16 *)((u8 *)buf + 0x32) |= 0x300;
    D_80128840 = func_8001d284(&sp, p, 1);
    func_8000227c(buf);
    return D_80128840;
}
