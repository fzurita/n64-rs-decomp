/* @rodata_f32 0x3f800000=ovl0_D_80099950 0x41200000=ovl0_D_80099954 0x41700000=ovl0_D_80099958 */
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
    u8 pad0[0x6C];
    u8 unk6C[0x34];
    s32 unkA0;
    u8 padA4[0x10];
    s32 unkB4;
    s32 unkB8;
    f32 unkBC;
    s32 unkC0;
    f32 unkC4;
    s32 unkC8;
    s32 unkCC;
    s32 unkD0;
    f32 unkD4;
} Sub_800db580;

typedef struct {
    u8 pad0[0x34];
    Sub_800db580 *unk34;
    s32 unk38;
    u8 pad3C[0x1C];
    f32 unk58;
    f32 unk5C;
    s32 unk60;
    u8 pad64[8];
    s16 unk6C;
    s16 unk6E;
} Obj_800db580;

typedef struct {
    u8 pad0[4];
    Obj_800db580 *unk4;
} Wrapper_800db580;

extern f32 ovl0_func_800db814();
extern s32 ovl0_func_800e3b5c(s32, void *, void *);
extern void ovl0_func_800e431c(s32, s32);
extern s32 ovl0_func_800e4374(s32, s32, s32, s32, f32);
extern s32 ovl0_func_800e4674(s32, s32, s32, s32, f32, void *, s32, f32, f32, s32);
extern s32 D_801288b4;

void ovl0_func_800db580(Wrapper_800db580 *arg0) {
    Obj_800db580 *s1 = arg0->unk4;

    if (ovl0_func_800e3b5c(s1->unk38, s1->unk34->unk6C, s1->unk34) > 0) {
        s32 off;
        Sub_800db580 *sub;
        Sub_800db580 *p;
        void *tmp;

        s1->unk6C = 0;
        s1->unk60 = 0;
        s1->unk6E = 0;
        s1->unk5C = 1.0f;
        off = D_801288b4 * 4;
        s1->unk58 = ((Sub_800db580 *)((u32)off + (u32)s1->unk34))->unkBC * 10.0f;
        tmp = s1->unk34;
        p = (Sub_800db580 *)((u32)off + (u32)tmp);
        sub = (Sub_800db580 *)tmp;
        ovl0_func_800e4374(s1->unk38, p->unkB4, p->unkB8, p->unkC0, p->unkC4);
        tmp = (void *)&ovl0_func_800db814;
        ovl0_func_800e4674(s1->unk38, sub->unkC8, sub->unkCC, sub->unkD0, sub->unkD4, tmp, 0, 10.0f, 15.0f, 0);
        ovl0_func_800e431c(s1->unk38, s1->unk34->unkA0);
    } else {
        s1->unk6C = 3;
    }
}
