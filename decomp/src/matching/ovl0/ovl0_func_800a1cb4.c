/* @rodata_f32 0x42652ee1=ovl0_D_80096608 0x42b40000=ovl0_D_8009660c 0x42700000=ovl0_D_80096610,ovl0_D_80096620 0x3c800000=ovl0_D_80096614 0x3f000000=ovl0_D_80096618 0xc2700000=ovl0_D_8009661c 0x40c00000=ovl0_D_80096624 0x40400000=ovl0_D_80096628 */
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
    s32 model;
    Vec3f pos;
    u8 pad10[0xB6 - 0x10];
    u16 obj_id;
    s32 player;
    u8 padBC[4];
    s32 unkC0;
    u8 padC4[0x140 - 0xC4];
    f32 unk140;
    u8 pad144[0x180 - 0x144];
    u16 status_flags;
    u8 pad182[0x18C - 0x182];
    f32 unk18C;
    u8 pad190[0x1C0 - 0x190];
    s32 pad_rec;
    s32 pad_rec_prio;
    u8 pad1C8[4];
    u16 unk1CC;
    u8 pad1CE[0x208 - 0x1CE];
    s32 snd_handle;
    u8 pad20C[0x24C - 0x20C];
    u8 snd_active;
    u8 pad24D[3];
    f32 orient[12];
    u8 pad280[0x29C - 0x280];
} CraftSlot;

typedef struct {
    u32 pad0;
    CraftSlot craft;
} PlayerEntry;

extern s32 pad_press_record_author(u8, void *);
extern void func_800032d8(s32);
extern u8 get_pad_record_active_flag(u8);
extern s32 func_80003b60(void);
extern f32 func_80016ce0(f32);
extern f32 func_80018960(Vec3f *, Vec3f *);
extern void func_80035a54(u16, void *);
extern void *func_8003750c(u16);
extern void func_80048cd0(CraftSlot *);
extern void func_8005b934(s32, u8, f32, u16);
extern u16 func_80063f90(u16, Vec3f *, f32, f32, f32);
extern void func_800868bc(s32 *);
extern void ovl0_func_8009b62c(Vec3f *);
extern void ovl0_func_8009e608(void);
extern void ovl0_func_800a1638(CraftSlot *, s32);
extern void ovl0_func_800e4590(void *);
extern void ovl0_func_800edcc8(void);

extern s32 ovl0_D_800fd7c0[];
extern s32 ovl0_D_800fe60c;
extern s32 ovl0_D_800fe610;
extern u8 D_80121710;
extern s32 D_80121720;
extern PlayerEntry D_80128988[];

void ovl0_func_800a1cb4(CraftSlot *arg0) {
    Vec3f horiz;
    Vec3f fwd;
    u16 flags = D_80128988[arg0->player].craft.status_flags;

    if ((flags & 8) != 0) {
        return;
    }
    if ((flags & 0x10) != 0) {
        return;
    }
    if ((flags & 0x20) == 0) {
        f32 *ob = D_80128988[0].craft.orient;
        u16 fire_id;
        horiz.x = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerEntry)))[2];
        horiz.y = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerEntry)))[5];
        horiz.z = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerEntry)))[8];
        horiz.y = 0.0f;
        ovl0_func_8009b62c(&horiz);
        fwd.x = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerEntry)))[2];
        fwd.y = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerEntry)))[5];
        fwd.z = ((f32 *)((u8 *)ob + arg0->player * sizeof(PlayerEntry)))[8];
        if (90.0f - func_80016ce0(func_80018960(&horiz, &fwd)) * 57.29578f > 60.0f &&
            D_80128988[arg0->player].craft.orient[5] < 0.0f) {
            s32 r;
            ovl0_func_800a1638(arg0, 0);
            r = func_80003b60() & 3;
            if (r >= 3) {
                r = 2;
            }
            func_8005b934(D_80121710 != 0xF ? r + 0x116 : r + 0x1FE, 0x73, 0.0f, 0x30);
            return;
        }
        ovl0_func_800edcc8();
        ovl0_func_8009e608();
        ovl0_D_800fe60c |= 0x100;
        arg0->status_flags = (arg0->status_flags & ~1) | 8;
        if ((f32)(func_80003b60() & 0x3F) / 64.0f < 0.5f) {
            arg0->unk140 = -60.0f;
        } else {
            arg0->unk140 = 60.0f;
        }
        arg0->unkC0 = 0;
        {
            s32 r = func_80003b60() & 3;
            if (r >= 3) {
                r = 2;
            }
            func_8005b934(D_80121710 != 0xF ? r + 0x116 : r + 0x1FE, 0x73, 0.0f, 0x30);
        }
        arg0->unk18C = 6.0f;
        func_80048cd0(arg0);
        fire_id = func_80063f90(arg0->obj_id, &arg0->pos, 1.0f, 20.0f, 3.0f);
        if (fire_id != 0xFFFF) {
            func_80035a54(arg0->unk1CC, func_8003750c(fire_id));
        }
        ovl0_func_800e4590(func_8003750c(arg0->obj_id));
        {
            s32 eff = 0xB;
            if ((D_80121720 & 0x60) == 0 && ovl0_D_800fe610 == 0 &&
                (arg0->pad_rec_prio <= eff || !get_pad_record_active_flag(arg0->player))) {
                if (arg0->pad_rec != -1) {
                    func_800032d8(arg0->pad_rec);
                }
                arg0->pad_rec = pad_press_record_author(arg0->player, (u8 *)ovl0_D_800fd7c0 + eff * 12);
                if (arg0->pad_rec != -1) {
                    arg0->pad_rec_prio = eff;
                }
            }
        }
        if (arg0->snd_active != 0) {
            arg0->snd_active = 0;
            func_800868bc(&arg0->snd_handle);
        }
    }
}
