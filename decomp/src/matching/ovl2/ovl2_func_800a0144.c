/* @rodata_f32 0x3dcccccd=ovl2_D_80096d14 0x3f99999a=ovl2_D_80096d18 0x40800000=ovl2_D_80096d1c 0x3fc00000=ovl2_D_80096d20 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef struct {
    u8 pad0[0x28];
    f32 mtx[16];
} ModelInst;

extern void func_800180f0(f32 *, f32, f32, f32);
extern f32 func_8002b2e0(f32);
extern void func_80018014(f32 *, f32);
extern void func_80017edc(f32 *, f32);
extern void func_80017e4c(f32 *, f32, f32, f32);
extern void func_80018768(f32 *, void *);

extern ModelInst *ovl2_D_800a1af8;
extern f32 ovl2_D_800a1b0c;

void ovl2_func_800a0144(f32 *pos, void *rotMtx) {
    ModelInst *inst = ovl2_D_800a1af8;
    if (inst != 0) {
        f32 *m = inst->mtx;
        func_800180f0(m, 0.1f, 0.1f, 0.1f);
        func_80018014(m, func_8002b2e0(ovl2_D_800a1b0c * 1.2f) * 4.0f);
        func_80017edc(m, func_8002b2e0(ovl2_D_800a1b0c * 2.0f) * 1.5f);
        func_80017e4c(m, 0.0f, 0.089999996f, 0.49f);
        func_80018768(m, rotMtx);
        func_80017e4c(m, pos[0], pos[1], pos[2]);
    }
}
