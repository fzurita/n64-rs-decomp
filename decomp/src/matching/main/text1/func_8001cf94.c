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
    s16 texture;
} MatSlot;

typedef struct {
    u16 f0;
    u8 mipCount;
    u8 alphaShift;
    u8 pad4[4];
    u16 w;
    u16 h;
    u16 size;
    u16 pal;
    u8 pad10[0x14];
} Elem24;

typedef struct {
    u16 matIdx;
    u8 ownsBuffer;
    u8 pad3;
    u16 texFlags;
    u8 colourKey[6];
    s32 bufferSize;
} HalTexLock;

extern void *func_800020c0(s32, s32);
extern void func_80018dbc(u16, void *, u16, u8 *);
extern void *func_8001933c(void *, u16, u16, u16, s32, void **, u8 *);
extern MatSlot *D_8010c034;
extern Elem24 *D_8011ab08;

s32 func_8001cf94(HalTexLock *lock, void **bufPtr, void **mip, void *palette) {
    void *buf;
    u16 flags;
    s16 tex;
    u8 alphaShift;
    u16 w;
    u16 h;
    void *next;

    if (*bufPtr == NULL) {
        *bufPtr = func_800020c0(lock->bufferSize, 0);
        if (*bufPtr == NULL) {
            return 0;
        }
        lock->ownsBuffer = 1;
    } else {
        lock->ownsBuffer = 0;
    }
    buf = *bufPtr;
    flags = lock->texFlags;
    tex = D_8010c034[lock->matIdx].texture;
    alphaShift = D_8011ab08[tex].alphaShift;
    w = D_8011ab08[tex].w;
    h = D_8011ab08[tex].h;
    next = func_8001933c(buf, flags, w, h, D_8011ab08[tex].mipCount, mip, lock->colourKey);
    if (flags & 0x800) {
        func_8001933c(next, 4, w >> alphaShift, h >> alphaShift, 1, mip + 1, NULL);
    } else if (flags & 0x400) {
        func_8001933c(next, 5, w >> alphaShift, h >> alphaShift, 1, mip + 1, NULL);
    }
    func_80018dbc(D_8011ab08[tex].pal, palette, lock->texFlags, lock->colourKey);
    return 1;
}
