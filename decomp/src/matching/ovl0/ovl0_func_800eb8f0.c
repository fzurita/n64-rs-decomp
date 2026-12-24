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
    u8 pad0[0x24];
    f32 vx;
    f32 vy;
    f32 vz;
} Inst_800eb8f0;

typedef struct {
    u8 pad0[0x198];
    u16 unk198;
} Obj_800eb8f0;

typedef struct {
    u16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} Msg5_800eb8f0;

extern s32 func_80035cac(s32, s32, void *);
extern Inst_800eb8f0 *func_8003752c(u16);
extern s32 func_800562fc(void *, u16, f32, u16, s32, s32);
extern u16 D_8012a14c;

s32 ovl0_func_800eb8f0(Obj_800eb8f0 *arg0, f32 arg1, s32 arg2) {
    Msg5_800eb8f0 sp18;
    u16 sp28;
    Inst_800eb8f0 *inst;
    u16 id;
    s32 ret;

    inst = func_8003752c(arg0->unk198);
    if ((inst->vx * inst->vx) + (inst->vy * inst->vy) + (inst->vz * inst->vz) <= 0.0f) {
        return 0;
    }
    ret = 0;
    id = func_800562fc(inst, arg0->unk198, arg1, 0xFFFF, D_8012a14c, 0);
    if (id != 0xFFFF) {
        sp28 = arg0->unk198;
        func_80035cac(id, 6, &sp28);
        if (arg2 != 0) {
            sp18.unk0 = 0xFFFF;
            sp18.unk2 = 0xFFFF;
            sp18.unk4 = 7;
            sp18.unk6 = arg2;
            sp18.unk8 = 0;
            func_80035cac(id, 5, &sp18);
        }
        ret = 1;
    }
    return ret;
}
