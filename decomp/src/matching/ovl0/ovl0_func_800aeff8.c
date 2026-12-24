/* @rodata_f32 0x41480000=ovl0_D_800970f0 */
/* @rodata_f32 0x3f333333=ovl0_D_800970f4 */
/* @rodata_f32 0x3e4ccccd=ovl0_D_800970f8 */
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
    f32 m[12];
} Mat3x4;

typedef struct {
    s16 f0;
    u8 pad2[0x16];
    f32 f18;
    u8 pad1C[0x04];
} Msg58;

typedef struct {
    s32 model;
    u8 pad4[0x24];
    f32 vel[3];
    u8 pad34[0xB6 - 0x34];
    u16 obj_id;
    u8 padB8[0x16C - 0xB8];
    f32 speed;
    u8 pad170[0x2A0 - 0x170];
} CraftSlot;

extern void func_80035cac(u16, s32, Msg58 *);
extern void func_8004fbc4(s32, void *, s32, Mat3x4 *, s32, s32);
extern u16 func_80055c10(s32, u16, Mat3x4 *, void *, u16, f32, f32);
extern void func_800864bc(void *, void *, void *, f32, f32, s32, s32, s32, s32);
extern s32 ovl0_D_800970a4;
extern s32 ovl0_D_800fb638;
extern CraftSlot D_8012898c[];

void ovl0_func_800aeff8(s32 *arg0, s32 arg1) {
    Mat3x4 mat;
    Msg58 msg;
    CraftSlot *c = &D_8012898c[*arg0];
    u16 id;

    func_8004fbc4(c->model, &ovl0_D_800970a4, arg1 & 1, &mat, 0, 0);
    id = func_80055c10(0, c->obj_id, &mat, &ovl0_D_800fb638, 1, 12.5f, c->speed);
    msg.f0 = 1;
    msg.f18 = 0.7f;
    func_80035cac(id, 10, &msg);
    func_800864bc(NULL, &mat, c->vel, 20.0f, 0.2f, 0, 0x30, 0x64, 0x32);
}
