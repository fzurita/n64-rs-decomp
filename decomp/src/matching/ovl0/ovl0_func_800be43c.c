/* @rodata_f32 0x3d4ccccd=ovl0_D_80097eb4 */
/* @rodata_f32 0x3d2cbfb1=ovl0_D_80097eb8 */
/* @rodata_f32 0x3ea5d639=ovl0_D_80097ebc */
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
    Vec3f pos;
    f32 m[9];
} Mat3x4;

typedef struct {
    s32 a;
    s32 b;
} Iter;

typedef struct {
    u8 pad0[0x18];
    s8 f18;
    u8 pad19[0x07];
} Msg68;

typedef struct {
    u8 pad0[0x30];
    s32 model;
    u8 pad34[0x54 - 0x34];
    f32 unk54;
    u8 pad58[0x6E - 0x58];
    u8 unk6E;
} ObjBE43C;

extern void func_80035cac(u16, s32, Msg68 *);
extern u16 func_800362c4(Iter *);
extern u16 func_80036ff8(u16, Iter *);
extern Vec3f *func_8003752c(u16);
extern void func_8004fbc4(s32, s8 *, s32, Mat3x4 *, s32, s32);
extern u16 D_8012a152;

void ovl0_func_800be43c(ObjBE43C *arg0) {
    Mat3x4 mat;
    Iter iter;
    Vec3f diff;
    s8 name[4];
    Msg68 msg;
    u16 id;
    Vec3f *pos;
    f32 r;

    name[0] = 's';
    name[1] = 'f';
    name[2] = arg0->unk6E + '1';
    name[3] = '\0';
    func_8004fbc4(arg0->model, name, 0, &mat, 0, 0);
    for (id = func_80036ff8(D_8012a152, &iter); id != 0xFFFF; id = func_800362c4(&iter)) {
        pos = func_8003752c(id);
        diff.y = pos->y - mat.pos.y;
        if (diff.y < 0.05f) {
            diff.x = pos->x - mat.pos.x;
            diff.z = pos->z - mat.pos.z;
            r = (arg0->unk54 / 0.042175f) * 0.3239f;
            if (diff.x * diff.x + diff.z * diff.z <= r * r) {
                msg.f18 = 9;
                func_80035cac(id, 9, &msg);
            }
        }
    }
    arg0->unk6E = (arg0->unk6E + 1) & 3;
}
