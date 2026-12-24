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

typedef struct { u8 pad0[0x6C]; s32 unk6C[8]; s32 unk8C; } Sub_8006dd4c;
typedef struct { u8 pad0[0x68]; Sub_8006dd4c *unk68; s32 unk6C; u8 pad70[0x64]; s32 unkD4[8]; u8 padF4[0x31]; s8 unk125; } Obj_8006dd4c;
typedef struct { u32 pad; Obj_8006dd4c *obj; } Arg_8006dd4c;
extern void func_800e3b5c(s32, s32 *, Sub_8006dd4c *);
extern void func_800e431c(s32, s32);
extern s32 D_801288b4;
void func_8006dd4c(Arg_8006dd4c *arg0) {
    Obj_8006dd4c *s0 = arg0->obj;
    s32 i;
    s0->unk125 = 0;
    for (i = 0; i < 8; i++) {
        s0->unkD4[i] = *(s32 *)((u32)(D_801288b4 * 4) + (u32)(s0->unk68) + 0x6C);
    }
    func_800e3b5c(s0->unk6C, s0->unk68->unk6C, s0->unk68);
    func_800e431c(s0->unk6C, s0->unk68->unk8C);
}
