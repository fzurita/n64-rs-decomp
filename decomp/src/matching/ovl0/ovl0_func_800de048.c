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
    u8 pad0[0x110];
    s16 unk110;
    s8 unk112;
    u8 pad113[0x15];
    s32 unk128;
    s8 unk12C;
    s8 unk12D;
    u8 pad12E[2];
    s16 unk130;
    u8 pad132[2];
    s8 unk134;
    s8 unk135;
    u8 pad136[0x1A];
    s32 unk150;
    u8 pad154[0x28];
    s32 unk17C;
    u8 pad180[0x18];
    u16 unk198;
    s16 unk19A;
    s32 unk19C;
    s32 unk1A0;
    s8 unk1A4;
    s8 unk1A5;
    s8 unk1A6;
    s8 unk1A7;
    void *unk1A8;
    u8 unk1AC[4];
} Obj_800de048;

typedef struct {
    u8 pad0[0x10];
    void *unk10;
    u8 pad14[2];
    u16 unk16;
} Arg2_800de048;

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
    s32 unk14;
} Arg4_800de048;

extern Obj_800de048 *ovl0_func_800ddbd0(s32);
extern s16 func_800359c8(void *);

s32 ovl0_func_800de048(Obj_800de048 **arg0, s32 arg1, Arg2_800de048 *arg2, void (*arg3)(void *, void *, void *), Arg4_800de048 *arg4) {
    Obj_800de048 *obj = ovl0_func_800ddbd0(arg1 + 0x1AC);

    if (obj != NULL) {
        u16 id;
        *arg0 = obj;
        id = arg2->unk16;
        obj->unk1A4 = 0;
        obj->unk1A6 = 0;
        obj->unk1A5 = 0;
        obj->unk19A = 3;
        obj->unk198 = id;
        if (arg4 == NULL) {
            obj->unk1A7 = 0;
        } else {
            obj->unk1A7 = 1;
            obj->unk19C = arg4->unk14;
            obj->unk1A0 = arg4->unk10;
        }
        obj->unk112 = 0;
        obj->unk110 = 0;
        obj->unk134 = 0;
        obj->unk135 = 0;
        obj->unk128 = 0;
        obj->unk12C = 6;
        obj->unk12D = 6;
        obj->unk130 = func_800359c8(arg2);
        obj->unk150 = 0;
        obj->unk17C = 0;
        arg2->unk10 = obj;
        obj->unk1A8 = obj->unk1AC;
        if (arg3 != NULL) {
            arg3(arg2, obj->unk1AC, arg4);
        }
        return 1;
    }
    return 0;
}
