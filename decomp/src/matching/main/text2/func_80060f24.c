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
    u8 pad_0[0x10];
    s32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    u8 pad_1c[0x44];
    f32 f_0x60;
    f32 f_0x64;
    f32 f_0x68;
    u8 pad_6c[0xc];
    s32 f_0x78;
} Unk60798;

typedef struct {
    f32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    Unk60798 *f_0xc;
    f32 f_0x10;
} UnkState;

typedef struct {
    u8 pad_0[4];
    UnkState *state;
    u8 pad_8[0xe];
    u16 f_0x16;
} UnkObj;

typedef struct {
    f32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    f32 f_0xc;
    u16 f_0x10;
} UnkMsg;

typedef struct {
    f32 f_0x0;
    f32 f_0x4;
    f32 f_0x8;
    f32 f_0xc;
    f32 f_0x10;
    f32 f_0x14;
    f32 f_0x18;
    f32 f_0x1c;
    f32 f_0x20;
    f32 pad[3];
} UnkSp10;

typedef struct { u16 f_0x0; } UnkA144;
extern UnkA144 D_8012a144;
extern Unk60798 *func_80060798(f32, f32, u16);
extern void func_80036144(u16);
extern void func_80060948(s32, s32, void *, Unk60798 *);
extern void func_80035a54(u16, UnkObj *);
extern void func_8000227c(void *);

s32 func_80060f24(UnkObj *arg0, u16 arg1, UnkMsg *arg2) {
    UnkSp10 sp10;
    UnkState *state = arg0->state;
    Unk60798 *res;
    switch (arg1) {
    case 1:
        state->f_0x10 = 1.0f;
        res = func_80060798(arg2->f_0x8, arg2->f_0xc, arg2->f_0x10);
        state->f_0xc = res;
        if (res == NULL) {
            func_80036144(arg0->f_0x16);
            return 1;
        }
        res->f_0x18 = state->f_0x10;
        res->f_0x14 = 100.0f;
        res->f_0x10 = 0;
        sp10.f_0x0 = arg2->f_0x0;
        sp10.f_0x4 = 0.0f;
        sp10.f_0x8 = arg2->f_0x4;
        sp10.f_0xc = 0.0f;
        sp10.f_0x10 = 0.0f;
        sp10.f_0x14 = 1.0f;
        sp10.f_0x18 = 0.0f;
        sp10.f_0x1c = 1.0f;
        sp10.f_0x20 = 0.0f;
        func_80060948(0, 0, &sp10, res);
        res->f_0x78 = (res->f_0x78 & 0xF1FFFFFF) | 0x08000000;
        state->f_0x0 = res->f_0x60;
        state->f_0x4 = res->f_0x64;
        state->f_0x8 = res->f_0x68;
        func_80035a54(D_8012a144.f_0x0, arg0);
        return 1;
    case 2:
        func_8000227c(state->f_0xc);
        return 1;
    case 3:
        state->f_0x10 -= arg2->f_0x0 * 0.5f;
        if (state->f_0x10 <= 0.0f) {
            func_80036144(arg0->f_0x16);
            return 1;
        }
        state->f_0xc->f_0x18 = state->f_0x10;
        break;
    case 4:
        func_80060948(*(s32 *)&arg2->f_0x8, *(s32 *)&arg2->f_0x0, 0, state->f_0xc);
        break;
    }
    return 1;
}
