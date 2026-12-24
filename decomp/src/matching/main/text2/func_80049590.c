/* @rodata_f32 0xbf800000=D_80031c78 0x3f400000=D_80031c7c 0x3e800000=D_80031c80 */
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
    f32 m[12];
} Mtx3x4;

typedef struct {
    u8 pad0[0x24];
    Vec3f pos;
} PosObj;

typedef struct {
    u16 flags;
    u8 pad2[0x6E];
    Mtx3x4 *mtx;
    PosObj *posObj;
    u8 pad78[0x3E0 - 0x78];
} Ship3E0;

typedef struct {
    Mtx3x4 mtx;
    u8 pad30[0x2A0 - 0x30];
} Struct2A0;

extern void func_80013e38(Mtx3x4 *, Vec3f *, Vec3f *);
extern void func_8009b62c(Vec3f *);
extern void func_8009b690(Vec3f *, f32, Vec3f *);
extern u8 D_80092c8c;
extern PosObj D_80128650;
extern Struct2A0 D_80128bdc[];
extern Ship3E0 D_801297e8[];

void func_80049590(s32 arg0) {
    if (D_80092c8c == 0) {
        Ship3E0 *ship = &D_801297e8[arg0];
        if (ship->flags & 1) {
            Vec3f v1;
            Vec3f v2;
            Vec3f v3;

            *ship->mtx = D_80128bdc[arg0].mtx;
            v1.x = 0.0f;
            v1.y = -1.0f;
            v1.z = 0.75f;
            func_80013e38(ship->mtx, &v1, &v1);
            v2.x = ship->posObj->pos.x;
            v2.y = ship->posObj->pos.y;
            v2.z = ship->posObj->pos.z;
            v1.x -= v2.x;
            v1.y -= v2.y;
            v1.z -= v2.z;
            v3 = v1;
            v3.y = 0.0f;
            func_8009b62c(&v3);
            func_8009b690(&v3, 2.0f, &v3);
            v3.x = v1.x + v3.x;
            v3.y = v1.y + v3.y;
            v3.z = v1.z + v3.z;
            v1.x = v2.x + v3.x;
            v1.y = v2.y + v3.y;
            v1.z = v2.z + v3.z;
            v1.y -= 0.25f;
            D_80128650.pos.x = v1.x;
            D_80128650.pos.y = v1.y;
            D_80128650.pos.z = v1.z;
        }
    }
}
