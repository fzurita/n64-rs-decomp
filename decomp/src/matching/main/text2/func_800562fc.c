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
    f32 x, y, z;
} Vec3f;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Iter;

typedef struct {
    u8 pad0[0x24];
    Vec3f dir;
} RaySrc;

typedef struct {
    u8 pad0[0xC];
    void *unkC;
} Entity;

extern u16 func_800362c4(Iter *);
extern u16 func_80036ff8(u16, Iter *);
extern Entity *func_8003750c(u16);
extern s32 func_8005f388(void *, RaySrc *, Vec3f *, void *);

u16 func_800562fc(RaySrc *arg0, u16 arg1, f32 arg2, u16 arg3, u16 arg4, void *arg5) {
    Iter iter;
    Vec3f scaled;
    u16 cur;

    scaled.x = arg0->dir.x * arg2;
    scaled.y = arg0->dir.y * arg2;
    scaled.z = arg0->dir.z * arg2;
    for (cur = func_80036ff8(arg4, &iter); cur != 0xFFFF; cur = func_800362c4(&iter)) {
        if (cur != arg1 && (arg3 == 0xFFFF || arg3 != cur)) {
            void *col = func_8003750c(cur)->unkC;
            if (col != NULL && func_8005f388(col, arg0, &scaled, arg5) != 0) {
                return cur;
            }
        }
    }
    return 0xFFFF;
}
