/* @rodata_f32 0x3e000000=ovl0_D_8009659c,ovl0_D_800965a8 0x3f000000=ovl0_D_800965a0 0x3f400000=ovl0_D_800965a4 0x40000000=ovl0_D_800965ac 0x3f800000=ovl0_D_800965b0,ovl0_D_800965c4 0x40800000=ovl0_D_800965b4 0x3ff00000=ovl0_D_800965b8 0x3e4ccccd=ovl0_D_800965bc 0x3e400000=ovl0_D_800965c0 0x3f19999a=ovl0_D_800965c8 0x3ecccccd=ovl0_D_800965cc 0x42800000=ovl0_D_800965d0,ovl0_D_800965d8 0x41aaaaab=ovl0_D_800965d4 0x414ccccd=ovl0_D_800965dc 0x3c000000=ovl0_D_800965e8 0x43a00000=ovl0_D_800965f8 */
/* @rodata_f64 0x4028000000000000=ovl0_D_800965e0 0x3fe0000000000000=ovl0_D_800965f0 0x3fc99999a0000000=ovl0_D_80096600 */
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

extern f32 fabsf(f32);
extern f64 fabs(f64);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Color4;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[0x28 - 0xC];
} GroundInfo;

typedef struct {
    u16 flags;
    u16 unk2;
    u16 mode;
    u8 pad6[0x10 - 6];
    Vec3f pos;
    u8 pad1C[0xC0 - 0x1C];
    void *unkC0;
    u8 padC4[0x3E0 - 0xC4];
} CamState;

typedef struct {
    u32 pad0;
    CamState *cam;
    u8 pad8[0x144 - 8];
} PlayerView;

typedef struct {
    s32 model;
    Vec3f pos;
    u8 pad10[0x2C - 0x10];
    s32 vel_y;
    u8 pad30[0xB6 - 0x30];
    u16 obj_id;
    s32 player;
    u8 padBC[4];
    s32 unkC0;
    u8 padC4[0x140 - 0xC4];
    s32 roll_rate;
    u8 pad144[0x180 - 0x144];
    u16 status_flags;
    u16 pad182;
    f32 timer;
    u8 pad188[0x1C0 - 0x188];
    s32 pad_rec;
    s32 pad_rec_prio;
    u8 pad1C8[4];
    u16 attached_list;
    u8 pad1CE[0x208 - 0x1CE];
    s32 snd_handle;
    u8 pad20C[0x24C - 0x20C];
    u8 snd_active;
    u8 pad24D[0x29C - 0x24D];
} CraftSlot;

typedef struct {
    u32 pad0;
    CraftSlot craft;
} PlayerEntry;

extern s32 pad_press_record_author(u8, void *);
extern void func_800032d8(s32);
extern u8 get_pad_record_active_flag(u8);
extern s32 func_80003b60(void);
extern f32 func_800188a4(Vec3f *);
extern u16 func_800359c8(s32);
extern void func_80036144(u16);
extern void func_80036498(u16);
extern void *func_8003750c(u16);
extern u16 func_800375e8(u16);
extern void func_80048958(CraftSlot *);
extern void func_80058ba0(Vec3f *, f32);
extern f32 func_8005c7e0(f32, f32, s32 *, GroundInfo *);
extern s32 func_8005e338(f32, f32, s32 *);
extern void func_80066b2c(Vec3f *, Vec3f *, f32, s32, s32, s32);
extern void func_80066e00(Vec3f *, f32, f32);
extern void func_80066e84(Vec3f *, Vec3f *, f32, f32, f32);
extern void func_80067184(s32, Vec3f *, void *, void *, f32, f32, f32, f32);
extern void func_8006c17c(Vec3f *, u16, f32, f32, f32);
extern void func_8006c388(Vec3f *, f32, f32, f32, f32, f32);
extern void func_800868bc(s32 *);
extern void ovl0_func_8009e608(void);
extern void ovl0_func_800e4590(void *);
extern void ovl0_func_800edcc8(void);

extern Color4 ovl0_D_80096598;
extern s32 ovl0_D_800fd7c0[];
extern s32 ovl0_D_800fe60c;
extern s32 ovl0_D_800fe610;
extern s32 D_80121720[1];
extern PlayerEntry D_80128988[];
extern s32 D_80128c28;
extern CamState D_801295f8[];
extern PlayerView D_801298e8[];

static __inline__ void play_force(CraftSlot *arg0, s32 eff) {
    if ((D_80121720[0] & 0x60) == 0 && ovl0_D_800fe610 == 0 &&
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
void ovl0_func_800a1638(CraftSlot *arg0, u8 arg1) {
    Vec3f diff;
    Vec3f v;
    Vec3f p;
    Color4 color = ovl0_D_80096598;
    GroundInfo ground;
    u16 flags = D_80128988[arg0->player].craft.status_flags;

    if ((flags & 0x10) != 0) {
        return;
    }
    if ((flags & 0x20) == 0) {
        CamState *cam;
        f32 dist;
        s32 i;
        s32 count;

        ovl0_func_800edcc8();
        ovl0_func_8009e608();
        if (arg0->attached_list != 0xFFFF) {
            u16 id;
            while ((id = func_800375e8(arg0->attached_list)) != 0xFFFF) {
                func_80036144(id);
            }
            func_80036498(arg0->attached_list);
            arg0->attached_list = 0xFFFF;
        }
        if (arg0->snd_active != 0) {
            arg0->snd_active = 0;
            func_800868bc(&arg0->snd_handle);
        }
        arg0->attached_list = func_800359c8(0);
        func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, &ground);
        if (ground.y <= arg0->pos.y) {
            arg0->pos.y = ground.y - 0.125f;
        }
        arg0->vel_y = 0;
        ovl0_D_800fe60c |= 0x100;
        arg0->status_flags = (arg0->status_flags & 0xFFF6) | 0x190;
        arg0->timer = 0.5f;
        ovl0_func_800e4590(func_8003750c(arg0->obj_id));
        arg0->roll_rate = 0;
        cam = D_801298e8[arg0->player].cam;
        diff.x = arg0->pos.x - cam->pos.x;
        diff.y = arg0->pos.y - cam->pos.y;
        diff.z = arg0->pos.z - cam->pos.z;
        dist = func_800188a4(&diff);
        if (D_801298e8[arg0->player].cam->mode == 3 ||
            ((cam->flags & 0x10) == 0 && cam->mode == 2 && dist < 0.75f)) {
            func_80048958(arg0);
        } else if (cam != &D_801295f8[arg0->player]) {
            if ((cam->flags & 0x10) == 0) {
                func_80048958(arg0);
            } else if (cam->unk2 != 4 || cam->unkC0 != &D_801295f8[arg0->player]) {
                func_80048958(arg0);
            }
        }
        arg0->unkC0 = 0;
        play_force(arg0, 0xC);
        func_8005c7e0(arg0->pos.x, arg0->pos.z, &D_80128c28, &ground);
        if (ground.y <= arg0->pos.y) {
            arg0->pos.y = ground.y - 0.125f;
        }
        if (arg0->snd_active != 0) {
            arg0->snd_active = 0;
            func_800868bc(&arg0->snd_handle);
        }
        if (arg1 == 1 && func_8005e338(arg0->pos.x, arg0->pos.z, &D_80128c28) == 1) {
            func_8006c388(&arg0->pos, 0.2f, 2.0f, 2.0f, 4.0f, 1.0f);
        } else {
            func_8006c17c(&arg0->pos, arg0->obj_id, 1.875f, 5.625f, 0.2f);
            func_80067184(0x8002, &arg0->pos, NULL, NULL, 0.1875f, 1.875f, 1.0f, 0.6f);
            func_80067184(0x8001, &arg0->pos, NULL, &color, 0.1875f, 1.875f, 1.0f, 0.4f);
            count = ((s16)func_80003b60() % 3) + 2;
            for (i = 0; i < count; i++) {
                f32 r = fabsf(((f32)(func_80003b60() & 0x7F) - 64.0f) / 21.333334f + 1.0f);
                func_80058ba0(&arg0->pos, r);
            }
        }
        count = ((s16)func_80003b60() % 5) + 10;
        for (i = 0; i < count; i++) {
            f32 a;
            f32 b;
            f32 c;
            func_80066b2c(&p, &v, 2.0f, 0x3C, 0, 0);
            func_80066e00(&v, 3.0f, 4.0f);
            a = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 12.8f)) + 12.0);
            b = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 128.0f)) + 0.5);
            c = (f32)(fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) / 320.0f)) + (f64)0.2f);
            func_80066e84(&arg0->pos, &v, a, b, c);
        }
    }
}
