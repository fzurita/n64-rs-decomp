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

typedef struct { u32 f0, f4, f8, bufferSize, f10; } Lock_8004bfc0;
typedef struct { void *buf; s16 numFrames; u16 flags; u32 framePos; u32 speed; } Anim_8004bfc0;
typedef struct { s32 size; u32 hdr; u8 pad[0x1C]; s32 unk24; } Rec_8004bfc0;
extern void *func_800020c0(u32, s32);
extern void func_8000227c(void *);
extern s32 func_800051dc(s32, s32, s32, char *, s32);
extern u8 func_800053a0(s32, s32);
extern u32 func_8000548c(s32, char *);
extern u8 func_800055a0(s32, s32, s32, s32, u32, void *);
extern u32 func_80005864(s32, char *);
extern void c_memcpy(void *, void *, u32);
extern u16 func_8001cda4(char *);
extern u32 func_8001cf94(void *, void **, void *, s32);
extern u8 func_8001d474(u16, Lock_8004bfc0 *);
extern void func_8004cc88(void *, void *);
extern s32 D_80128850;
extern Anim_8004bfc0 *D_80128854;
extern s32 D_801288cc;
extern s32 D_801294f0;
u16 func_8004bfc0(char *matName, char *resName) {
    u16 mat = func_8001cda4(matName);
    Lock_8004bfc0 lock;
    u16 slot;
    Anim_8004bfc0 *ta;
    u32 len, size;
    Rec_8004bfc0 *data, *rec;
    u8 *end;
    s32 res, i;
    if (mat == 0xFFFF) return 0xFFFF;
    if (!func_8001d474(mat, &lock)) return 0xFFFF;
    slot = 0;
    while ((s32)slot < D_80128850 && (D_80128854[slot].flags & 0x8000)) {
        slot++;
    }
    if ((s32)slot >= D_80128850) return 0xFFFF;
    ta = &D_80128854[slot];
    ta->flags = 0x8000;
    ta->speed = 0;
    ta->framePos = 0;
    len = func_8000548c(D_801288cc, resName);
    data = func_800020c0(len, 0);
    size = func_80005864(D_801288cc, resName);
    res = func_800051dc(D_801294f0, 0, D_801288cc, resName, 0);
    func_800055a0(D_801294f0, 0, res, 0, size, data);
    func_800053a0(D_801294f0, res);
    rec = data;
    ta->numFrames = 0;
    end = (u8 *)data + size;
    while ((u32)(end - (u8 *)rec) > 0x10) {
        rec = (Rec_8004bfc0 *)(((u32)((u8 *)rec + rec->size) + 7) & ~3);
        ta->numFrames++;
    }
    ta->buf = func_800020c0(ta->numFrames * lock.bufferSize + 0x14, 0);
    c_memcpy(ta->buf, &lock, 0x14);
    rec = data;
    for (i = 0; i < ta->numFrames; i++) {
        void *dst;
        func_8004cc88(&rec->hdr, &rec->hdr);
        dst = (u8 *)ta->buf + (lock.bufferSize * i + 0x14);
        func_8001cf94(ta->buf, &dst, &rec->hdr, rec->unk24);
        rec = (Rec_8004bfc0 *)(((u32)((u8 *)rec + rec->size) + 7) & ~3);
    }
    func_8000227c(data);
    return slot;
}
