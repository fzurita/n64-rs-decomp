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
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 pad0[0x10];
    f32 minX;
    f32 minY;
    f32 minZ;
    u8 pad1C[0xC];
    f32 sizeX;
    f32 sizeY;
    f32 sizeZ;
} Box;

s32 func_800518e8(Vec3f *arg0, Box *arg1, s32 arg2) {
    if (arg0->x < arg1->minX) {
        return 0;
    }
    if (arg0->x > arg1->minX + arg1->sizeX) {
        return 0;
    }
    if (arg0->z < arg1->minZ) {
        return 0;
    }
    if (arg0->z > arg1->minZ + arg1->sizeZ) {
        return 0;
    }
    if (arg2 == 0) {
        if (arg0->y < arg1->minY) {
            return 0;
        }
        if (arg0->y > arg1->minY + arg1->sizeY) {
            return 0;
        }
    }
    return 1;
}
