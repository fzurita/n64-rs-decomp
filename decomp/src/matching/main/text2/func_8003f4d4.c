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
    u16 prev;
    u16 next;
    u16 matId;
    u16 texId;
    u16 f8;
    u16 fA;
} TexSlot;

typedef struct {
    u8 *mips[8];
    u8 *pal;
    char *name;
    s16 w;
    s16 h;
    u8 f2C;
    u8 f2D;
    u16 flags;
    u8 pad30[4];
    s16 matF0;
    f32 matF4;
    f32 matF8;
    s32 matFC;
    s8 matF10;
    u8 pad45[3];
    char nameBuf[16];
    u8 pixels[0x1000];
    u8 palData[0x300];
    u8 pad1358[0x14];
} TempTexBuf;

typedef struct {
    u8 pad0[0x1C];
    u8 id;
    u8 pad1D[3];
} CacheReq;

extern void *func_800020c0(s32, s32);
extern void func_8000227c(void *);
extern s32 func_800051dc(s32, s32, s32, const char *, s32);
extern s32 func_80007358(s32, s32, s32, void *);
extern void func_800074cc(s32);
extern u16 func_8001d284(void *, void *, s32);
extern u16 func_8001d794(u16);
extern u32 func_8001d7e0(void);
extern s32 sprintf(char *, const char *, ...);
extern void func_800409cc(void);

extern TexSlot *D_801281e4;
extern CacheReq D_801281f0[32];
extern u8 D_801285f0[32];
extern s32 D_80128610;
extern s32 D_80128614;
extern u16 D_80128616;
extern s32 D_80128618;
extern s32 D_801288cc;
extern s32 D_801294f0;

void func_8003f4d4(u32 arg0) {
    s32 i;
    TempTexBuf *buf;

    D_80128614 = ((func_8001d7e0() - arg0) / 2112U) + 4;
    D_801281e4 = (TexSlot *)func_800020c0(D_80128614 * sizeof(TexSlot), 0);

    for (i = 5; i < D_80128614; i++) {
        D_801281e4[i].prev = i - 1;
        D_801281e4[i].next = i + 1;
    }

    D_801281e4[5].prev = 3;
    D_801281e4[D_80128614 - 1].next = 4;

    for (i = 0; i < 3; i++) {
        D_801281e4[i].next = 0xFFFF;
        D_801281e4[i].prev = 0xFFFF;
    }

    D_801281e4[3].prev = 0xFFFF;
    D_801281e4[3].next = 5;
    D_801281e4[4].prev = D_80128616 - 1;
    D_801281e4[4].next = 0xFFFF;

    buf = (TempTexBuf *)func_800020c0(sizeof(TempTexBuf), 0);
    {
        u8 *p = (u8 *)buf + 0xFFF;
        for (i = 0xFFF; i >= 0; i--, p--) {
            p[0x58] = i;
        }
    }
    for (i = 0; i < 0x100; i++) {
        buf->palData[i * 3 + 0] = buf->palData[i * 3 + 1] = buf->palData[i * 3 + 2] = i * 16;
    }

    buf->matF0 = 1;
    buf->matF10 = 1;
    buf->f2C = 1;
    buf->mips[0] = buf->pixels;
    buf->h = 64;
    buf->w = 64;
    buf->flags = 16;
    buf->pal = buf->palData;
    buf->matFC = 0;
    buf->name = buf->nameBuf;
    buf->matF4 = 0.2f;
    buf->matF8 = 1.0f;

    for (i = 5; i < D_80128614; i++) {
        sprintf(buf->nameBuf, "ltex_cache_%d", i);
        D_801281e4[i].matId = func_8001d284(&buf->matF0, buf, 0);
        D_801281e4[i].texId = func_8001d794(D_801281e4[i].matId);
        D_801281e4[i].f8 = 0xFFFF;
    }

    func_8000227c(buf);
    D_80128618 = func_800051dc(D_801294f0, 0, D_801288cc, "level/tex", 0);

    for (i = 0; i < 32; i++) {
        D_801285f0[i] = 0;
        D_801281f0[i].id = i;
    }

    D_80128610 = func_80007358(0x42, 0x800, 10, func_800409cc);
    func_800074cc(D_80128610);
    func_8001d7e0();
}
