/* @rodata_f32 0x3faaaaab=D_800007b0 0x43c80000=D_800007b4 0x44340000=D_800007b8 */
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
    s32 width;        /* 0x00 */
    s32 height;       /* 0x04 */
    f32 aspect;       /* 0x08 */
    s32 modeHeight;   /* 0x0C */
    s16 bpp;          /* 0x10 */
    u16 pad12;        /* 0x12 */
    s32 f14;          /* 0x14 */
    s32 f18;          /* 0x18 */
    s32 f1C;          /* 0x1C */
    s32 f20;          /* 0x20 */
    s32 f24;          /* 0x24 */
    u8 f28;           /* 0x28 */
    u8 f29;           /* 0x29 */
    u8 f2A;           /* 0x2A */
    u8 f2B;           /* 0x2B */
    u8 f2C;           /* 0x2C */
    u8 f2D;           /* 0x2D */
    u8 f2E;           /* 0x2E */
    u8 f2F;           /* 0x2F */
    u8 f30;           /* 0x30 */
    u8 pad31[3];      /* 0x31 */
    u8 f34;           /* 0x34 */
    u8 f35;           /* 0x35 */
    u8 f36;           /* 0x36 */
    u8 pad37;         /* 0x37 */
    u8 f38;           /* 0x38 */
    u8 f39;           /* 0x39 */
    u8 f3A;           /* 0x3A */
    u8 f3B;           /* 0x3B */
    u8 f3C;           /* 0x3C */
    u8 f3D;           /* 0x3D */
    u8 pad3E[2];      /* 0x3E */
    f32 f40;          /* 0x40 */
    f32 f44;          /* 0x44 */
    u8 pad48[0xC];    /* 0x48 */
    u8 f54;           /* 0x54 */
    u8 pad55[3];      /* 0x55 */
    s32 f58;          /* 0x58 */
    u8 pad5C[4];      /* 0x5C */
    u8 f60;           /* 0x60 */
    u8 f61;           /* 0x61 */
    u8 f62;           /* 0x62 */
    volatile u8 f63;  /* 0x63 */
    volatile u8 f64;  /* 0x64 */
    volatile u8 f65;  /* 0x65 */
    volatile u8 f66;  /* 0x66 */
    volatile u8 f67;  /* 0x67 */
    u8 pad68[0x14];   /* 0x68 */
    u16 maxMat;       /* 0x7C */
    u16 pad7E;        /* 0x7E */
    u32 texBuckets;   /* 0x80 */
    s32 f84;          /* 0x84 */
    volatile s32 f88; /* 0x88 */
    s32 f8C;          /* 0x8C */
} HalCtx;

typedef struct {
    u8 pad00[0x28];
    s32 f28;
    s32 f2C;
} HalDriver;

typedef struct {
    void *heads;
    u8 *stamps;
} TexBuckets;

typedef struct {
    void *heads[0x400];
    u8 stamps[0x400];
} DepthBuckets;

typedef struct {
    u16 flags;
    u16 texIdx;
} MatSlot;

typedef struct {
    u16 idx;
    u16 stamp;
} VtxCacheSlot;

typedef struct DLChunk {
    struct DLChunk *next;
    struct DLChunk *prev;
    u8 data[0x100];
} DLChunk;

typedef struct {
    s16 flags;
    u8 pad02[0x12];
    char name[16];
} MatTmpl;

typedef struct {
    s32 f00;
    u8 pad04[0xC];
    s32 f10;
    s32 f14;
} HalTimer;

extern void *func_800020c0(s32, s32);
extern void func_80007ff0(void *, s32, s32);
extern void func_80018a80(u16, u16);
extern u16 func_8001d284(MatTmpl *, s32, s32);

extern HalDriver D_8002e758;
extern TexBuckets D_80100498;
extern DepthBuckets D_801004a0;
extern u16 D_80104e20;
extern VtxCacheSlot D_80104e30[32];
extern u8 D_80104eb0[0x1000];
extern u16 D_80105eb0;
extern u8 D_80105eb2;
extern s32 D_80105eb4;
extern s32 D_80105f70;
extern s32 D_80105f94;
extern void *D_80105f9c;
extern DLChunk *D_80107fa0;
extern void *D_80107fa4;
extern s32 D_80107fb8[2];
extern MatSlot *D_8010c034;
extern volatile u8 D_8010c044;
extern s32 D_8010c048[2];
extern s32 D_8010c058[2];
extern s32 D_8010c090[2];
extern s32 D_8010c0a0[2];
extern HalCtx D_8010c430;
extern s32 D_8010c48c;
extern u16 D_8010c4ac;
extern HalTimer D_8010c4e8;

s32 func_80011db8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s32 arg5, s32 arg6, DLChunk *arg7, u32 arg8, s32 *arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, u32 arg14, u8 arg15, u16 arg16, u16 arg17) {
    MatTmpl tmpl;
    s32 i;
    u32 u;
    DLChunk *chunk;
    DLChunk *prev;
    DLChunk *end;

    D_8010c430.width = arg0;
    D_8010c430.height = arg1;
    D_8010c430.modeHeight = arg1 + arg2 + arg3;
    D_8010c430.bpp = arg4;
    if (!(arg14 & 0x200)) {
        D_8010c430.f14 = arg6;
    } else {
        D_8010c430.f14 = 0;
    }

    D_8010c430.f28 = D_8010c430.f29 = (arg14 & 1) ? 1 : ((arg14 & 2) ? 2 : 0);

    D_8010c430.f2A = (arg14 >> 2) & 1;
    D_8010c430.f30 = (arg14 >> 5) & 1;
    D_8010c430.f2E = (arg14 >> 3) & 1;
    D_8010c430.f2F = (arg14 >> 4) & 1;
    D_8010c430.f2B = (arg14 >> 6) & 1;
    D_8010c430.f2C = (arg14 >> 7) & 1;
    D_8010c430.f2D = (arg14 >> 8) & 1;
    D_8010c430.f18 = arg10;
    D_8010c430.f1C = arg10 + arg11;
    D_8010c430.maxMat = arg16;
    D_8010c430.aspect = 1.3333334f;

    D_8010c034 = func_800020c0(D_8010c430.maxMat * 4, 0);
    if (!(arg14 & 0x1000)) {
        D_80107fa4 = func_800020c0(D_8010c430.maxMat * 0x10, 0);
    } else {
        D_80107fa4 = NULL;
    }
    if (!(arg14 & 0x800)) {
        D_80105f9c = func_800020c0(D_8010c4ac * 0x10, 0);
    } else {
        D_80105f9c = NULL;
    }

    for (i = 0; i < D_8010c430.maxMat; i++) {
        D_8010c034[i].flags = 0;
    }

    tmpl.flags = 2;
    {
        typedef struct { u32 a, b, c; } Str12;
        *(Str12 *)tmpl.name = *(const Str12 *)"mat_default";
    }
    if (func_8001d284(&tmpl, 0, 1) == 0xFFFF) {
        return 0;
    }

    {
        s32 n = D_8010c430.maxMat + 1;
        D_8010c430.texBuckets = n * 2;
        D_8010c430.f84 = ((u32)(n * 2) / 255U) + 2;
        D_80100498.heads = func_800020c0(n * 8, 0);
    }
    D_80100498.stamps = func_800020c0(D_8010c430.texBuckets, 0);

    D_8010c430.f61 = 0;
    D_8010c430.f88 = arg9[0];
    D_80105eb4 = 0;
    D_8010c044 = 1;
    D_8010c430.f8C = arg9[1];
    D_8010c430.f39 = ((arg14 >> 9) ^ 1) & 1;
    D_8010c430.f3B = 0xFF;
    D_8010c430.f3C = 0xFF;
    D_8010c430.f3D = 0xFF;
    D_8010c430.f20 = 0x40;
    D_8010c430.f65 = 0;
    D_8010c430.f34 = 0;
    D_8010c430.f35 = 0;
    D_8010c430.f36 = 0;
    D_8010c430.f38 = 1;
    D_8010c430.f3A = 1;
    D_8010c430.f40 = 400.0f;
    D_8010c430.f44 = 720.0f;
    D_8010c430.f60 = 0;
    D_8010c430.f54 = 0;
    D_8010c430.f24 = 0;
    D_8002e758.f28 = arg12;
    D_8010c430.f63 = D_8010c430.f65;
    D_8010c430.f66 = 0;
    { s32 endBase = arg12 - 0x10; D_8002e758.f2C = endBase + arg13; }
    D_8010c430.f64 = D_8010c430.f66;
    D_8010c430.f67 = 0;

    for (u = 0; u < D_8010c430.texBuckets; u++) {
        D_80100498.stamps[u] = 0;
    }
    D_80105f70 = 0;
    for (u = 0; u < 0x400; u++) {
        D_801004a0.stamps[u] = 0;
    }
    if ((u << 1) & 1U) { D_80105f94 = 1; }
    D_80105f94 = 0;
    func_80018a80(arg17, arg17);

    chunk = arg7;
    end = arg7 + (arg8 / sizeof(DLChunk));
    prev = NULL;
    while (chunk < end) {
        chunk->prev = prev;
        prev = chunk;
        chunk->next = chunk + 1;
        chunk++;
    }
    chunk[-1].next = NULL;
    D_80107fa0 = arg7;

    {
        u8 k;
        for (k = 0; k < 2; k++) {
            D_80107fb8[k] = 0;
            D_8010c0a0[k] = 0;
            D_8010c048[k] = 0;
            D_8010c090[k] = 0;
            D_8010c058[k] = 0;
        }
    }
    D_80104e20 = 0;
    D_8010c48c = 1;
    func_80007ff0(D_80104eb0, 0, 0x1000);
    for (i = 31; i >= 0; i--) {
        D_80104e30[i].stamp = 0;
    }
    D_80105eb0 = 1;
    D_80105eb2 = 0;
    D_8010c430.f58 = 0;
    D_8010c4e8.f00 = -1;
    D_8010c4e8.f10 = -1;
    D_8010c4e8.f14 = 0;
    D_8010c430.f62 = 0;
    return 1;
}
