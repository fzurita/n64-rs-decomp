typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef struct DrawObj {
    u8 pad0[0xC];
    s32 flags;
    u8 pad10[0xC];
    f32 z;
} DrawObj;
extern u8 func_8000cab4(s32, s32, DrawObj *, s32, s32);
extern u8 func_8000d58c(s32, s32, DrawObj *, s32);
extern u8 func_8000eab0(s32, s32, DrawObj *, s32);
extern f32 D_80107fb0;
extern f32 D_8010c3cc;
extern f32 D_8010c4c4;
extern f32 D_8010ec80;

u8 func_8000fc04(s32 arg0, s32 arg1, DrawObj *arg2, s32 arg3) {
    if (arg2->flags & 0x80000) {
        f32 *p = &D_8010ec80;
        f32 z;
        if (arg2->z <= D_8010c4c4) {
            z = D_8010c4c4 * 256.0f;
        } else {
            z = arg2->z * 256.0f;
        }
        *p = (f32)(u16)(((((D_8010c3cc * z) + D_80107fb0) / z) * 511.0f + 511.0f) * 32.0f);
    }
    if (arg2->flags < 0) {
        return func_8000d58c(arg0, arg1, arg2, arg3);
    }
    if (arg2->flags & 0x40000000) {
        return func_8000eab0(arg0, arg1, arg2, arg3);
    }
    return func_8000cab4(arg0, arg1, arg2, arg3, 1);
}
