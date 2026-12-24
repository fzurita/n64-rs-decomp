/* @rodata_f32 0x3f000000=D_8003232c */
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
    s32 unk0;
    Vec3f pos;
    Vec3f vel;
    u8 pad1C[0xB6 - 0x1C];
    u16 selfId;
} Mover;

typedef struct {
    u8 pad0[0xC];
    void *unkC;
} Entity;

typedef struct {
    u8 pad0[0xC];
    Vec3f hitPos;
} HitInfo;

extern u16 func_800362c4(Iter *);
extern u16 func_80036ff8(u16, Iter *);
extern Entity *func_8003750c(u16);
extern s32 func_8005f388(void *, Vec3f *, Vec3f *, HitInfo *);
extern Vec3f D_8012a170;
extern HitInfo D_8012a180;

s32 func_80056578(Mover *arg0, s32 arg1, Vec3f *arg2, u16 arg3) {
    Iter iter;
    u16 cur;

    D_8012a170.x = arg0->vel.x * 0.5f;
    D_8012a170.y = arg0->vel.y * 0.5f;
    D_8012a170.z = arg0->vel.z * 0.5f;
    if (D_8012a170.x == 0.0f && D_8012a170.y == 0.0f && D_8012a170.z == 0.0f) {
        return 0;
    }
    for (cur = func_80036ff8(arg3, &iter); cur != 0xFFFF; cur = func_800362c4(&iter)) {
        if (arg0->selfId != cur) {
            void *col = func_8003750c(cur)->unkC;
            if (col != NULL && func_8005f388(col, &arg0->pos, &D_8012a170, &D_8012a180) != 0) {
                arg2->x = D_8012a180.hitPos.x;
                arg2->y = D_8012a180.hitPos.y;
                arg2->z = D_8012a180.hitPos.z;
                return 1;
            }
        }
    }
    return 0;
}
